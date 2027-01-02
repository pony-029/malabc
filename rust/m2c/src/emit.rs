//! MIR → C 发射器（R434 … R437）。
//!
//! 四条纪律：
//! 1. **不猜**：未实现的算子、未知形状、作用域外的名字 → `TODO` + `return MLC_UNIMPLEMENTED`；
//! 2. **确定性**：同样的 MIR 必须产出逐字节相同的 C；
//! 3. **只调 `mlc.h` / `mlc_ops.h` 已有契约**；
//! 4. **谁分配谁释放**：局部临时由本函数 `mlc_array_free`；返回值由调用方释放。

use crate::mir::{walk_stmts, Cond, Func, Op, Stmt};
use std::cell::RefCell;
use std::collections::HashMap;

thread_local! {
    // 形状求解记忆化：key=(函数名, 变量名, 剩余深度)。
    // 没有它时二元算子会沿两条链重复递归，链长 16 就退化成 2^16 次整函数扫描
    // （jsonlab 的 parse_array 实测让 m2c emit 卡死超时）。
    static SHAPE_MEMO: RefCell<HashMap<(String, String, u32), Option<Vec<i64>>>> =
        RefCell::new(HashMap::new());
}

/// 已经有 C 落点的算子（与 `translate/operators.py` 的 `C_IMPLEMENTED` 对齐）。
pub const C_IMPLEMENTED: &[&str] = &[
    "OP-ADD", "OP-SUB", "OP-MUL", "OP-DIV", "OP-POW", "OP-DIFF", "OP-SUM2", "OP-MEAN2", "OP-RESHAPE", "OP-HILBERTENV", "OP-SCALAR", "OP-GT", "OP-GE",
    "OP-LT", "OP-LE", "OP-EQ", "OP-NE", "OP-AND", "OP-OR", "OP-SUM", "OP-MEAN", "OP-MAX",
    "OP-MIN", "OP-INDEX", "OP-IDX2", "OP-FILLA", "OP-SETDIFF", "OP-SETIDX2", "OP-COPY",
    "OP-VCAT",
    "OP-MATMUL", "OP-TRANSPOSE", "OP-SLICE", "OP-HCAT",
    "OP-ISINF", "OP-ISNAN", "OP-PROD", "OP-MOD",
    "OP-FLATTEN", "OP-MASK", "OP-FIND", "OP-SETIDX", "OP-ROW", "OP-ISEMPTY", "OP-NUMEL", "OP-LENGTH", "OP-SIZE", "OP-COL", "OP-COLRANGE", "OP-RANGE", "OP-SQRT", "OP-ABS", "OP-EXP", "OP-LOG",
    "OP-SIN", "OP-COS", "OP-TAN", "OP-FLOOR", "OP-CEIL",
    "OP-ROUND", "OP-LOG2", "OP-LOG10",
    "OP-ANY", "OP-ALL", "OP-NNZ", "OP-ISREAL", "OP-ISNUMERIC",
    "OP-ISEQUAL", "OP-ISEQUALK",
    "OP-FIND2", "OP-FIND3",
];

/// 已知但 C 落点仍未实现的算子（诚实边界）。
//: 目前没有"已知但未实现"的算子了；保留这个清单是为了让"诚实边界"仍然可表达。
pub const C_UNIMPLEMENTED: &[&str] = &[];

/// 全归约算子：输出形状固定 `[1]`。
const REDUCTIONS: &[&str] = &["OP-SUM", "OP-MEAN", "OP-MAX", "OP-MIN"];

pub fn is_implemented(id: &str) -> bool {
    C_IMPLEMENTED.contains(&id)
}

/// C89/C99 关键字：MATLAB 里 `auto`、`int`、`register` 都是合法变量名。
const C_KEYWORDS: &[&str] = &[
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if", "inline",
    "int", "long", "register", "restrict", "return", "short", "signed",
    "sizeof", "static", "struct", "switch", "typedef", "union", "unsigned",
    "void", "volatile", "while", "bool", "true", "false",
];

/// 返回值的 C 名字：与任一参数重名时加 `_out` 后缀。
/// MATLAB 允许 `function x = f(x)`（原地变换），C 里参数不能同名。
pub fn ret_cname(f: &Func, name: &str) -> String {
    let base = ident(name);
    let mut cand = base.clone();
    let mut n = 0;
    loop {
        let clash_arg = f.args.iter().any(|a| ident(&a.name) == cand);
        let clash_ret = f
            .rets
            .iter()
            .any(|r| r.name != name && ident(&r.name) == cand);
        if !clash_arg && !clash_ret {
            return cand;
        }
        n += 1;
        cand = if n == 1 {
            format!("{}_out", base)
        } else {
            format!("{}_out{}", base, n)
        };
    }
}

/// C 标识符清洗。
pub fn ident(name: &str) -> String {
    let mut out = String::new();
    for (i, c) in name.chars().enumerate() {
        let ok = c.is_ascii_alphanumeric() || c == '_';
        let c2 = if ok { c } else { '_' };
        if i == 0 && c2.is_ascii_digit() {
            out.push('_');
        }
        out.push(c2);
    }
    if out.is_empty() {
        return "_".to_string();
    }
    if C_KEYWORDS.contains(&out.as_str()) {
        out.push('_');            /* `auto` -> `auto_` */
    }
    out
}

/// 输出长度**数据相关**的算子：不能由调用方预先 init，
/// 必须由算子自己分配（`*_alloc` 变体），调用方负责 free。
pub const DYNAMIC_OPS: &[&str] = &["OP-MASK", "OP-FIND", "OP-FILLA", "OP-SETDIFF", "OP-VCAT"];

pub fn op_is_dynamic(id: &str) -> bool {
    DYNAMIC_OPS.contains(&id)
}

/// 这个返回值是不是由动态长度算子产生的。
pub fn ret_is_dynamic(f: &Func, name: &str, known: &[Func]) -> bool {
    let mut dyn_out = false;
    // 没有声明形状的返回值：由算子按结果形状运行时分配
    let unshaped = f.var_shape(name).is_none();
    walk_stmts(&f.body, &mut |s| match s {
        Stmt::Op(op) => {
            if op.lhs == name {
                if op_is_dynamic(&op.id) {
                    dyn_out = true;
                }
                // R1587：边界含 `end` 哨兵/变量时切片长度运行期才知（out_shape=None）——
                // 与 OP-MASK/FIND 同类：由算子就地分配返回值，而不是整函数 skipped。
                if op.id == "OP-SLICE" && out_shape(f, op).is_none() {
                    dyn_out = true;
                }
                // R1590：`A(:,end)` 无形状注解时列数运行期才知道（OP-COL 输出自分配）
                if op.id == "OP-COL" && out_shape(f, op).is_none() {
                    dyn_out = true;
                }
                // 四则/归约/转置族：输出为空时按结果形状就地分配
                if unshaped
                    && matches!(
                        op.id.as_str(),
                        "OP-ADD"
                            | "OP-SUB"
                            | "OP-MUL"
                            | "OP-DIV"
                            | "OP-POW"
                            | "OP-GT" | "OP-GE" | "OP-LT" | "OP-LE" | "OP-EQ" | "OP-NE" | "OP-AND" | "OP-OR"
                            | "OP-SUM"
                            | "OP-SUM2"
                            | "OP-MEAN2"
                            | "OP-HILBERTENV"
                            | "OP-MAX"
                            | "OP-MIN"
                            | "OP-MEAN"
                            | "OP-TRANSPOSE"
                            | "OP-COLRANGE"
                    )
                {
                    dyn_out = true;
                }
            }
        }
        Stmt::Call2 { lhs, func, .. } => {
            // 传递性：我是第 i 个左值，若被调方第 i 个返回也没形状 -> 它会分配
            if let Some(i) = lhs.iter().position(|x| x == name) {
                if let Some(callee) = known.iter().find(|k| k.name == *func) {
                    if callee
                        .rets
                        .get(i)
                        .map(|r| r.shape.is_empty())
                        .unwrap_or(false)
                    {
                        dyn_out = true;
                    }
                }
            }
        }
        _ => {}
    });
    dyn_out
}

fn c_dtype(dt: &str) -> Option<&'static str> {
    match dt {
        "f64" => Some("MLC_F64"),
        "f32" => Some("MLC_F32"),
        "i64" => Some("MLC_I64"),
        "i32" => Some("MLC_I32"),
        "u8" => Some("MLC_U8"),
        "bool" => Some("MLC_BOOL"),
        _ => None,
    }
}

fn is_scalar_dt(dt: &str) -> bool {
    dt == "i64" || dt == "i32"
}

/// 实参是不是**数字字面量**（`2` / `-1` / `3.5`）。
///
/// 字面量在 MIR 里没有 dtype（`var_dtype` 返回 None），所以调用点必须
/// 单独判一次：只有它配对的是**标量形参**时才允许直接写出来（R768）。
fn is_num_literal(s: &str) -> bool {
    !s.is_empty() && s.parse::<f64>().is_ok()
}

/// 单/双引号字符字面量 -> ASCII/Unicode 标量码序列（C legacy 切片 f64-only 的物化表示）。
fn char_literal_codes(tok: &str) -> Option<Vec<f64>> {
    let b = tok.as_bytes();
    if b.len() < 2 || !((b[0] == b'\'' && b[b.len()-1] == b'\'') || (b[0] == b'"' && b[b.len()-1] == b'"')) {
        return None;
    }
    let q = b[0] as char;
    let inner = &tok[1..tok.len()-1];
    let mut out = Vec::new();
    let mut it = inner.chars().peekable();
    while let Some(c) = it.next() {
        if c == q && it.peek() == Some(&q) { out.push(c as u32 as f64); it.next(); }
        else if c == '\\' { // 常见转义 n/t/0
            match it.next() {
                Some('n') => out.push(10.0),
                Some('t') => out.push(9.0),
                Some('0') => out.push(0.0),
                Some(x) => out.push(x as u32 as f64),
                None => out.push('\\' as u32 as f64),
            }
        } else { out.push(c as u32 as f64); }
    }
    Some(out)
}

fn sanitize_comment(s: &str) -> String {
    s.replace("*/", "* /").replace('\n', " ")
}

/// 定点开关：由 `m2c build --fixed-point q15` 在构建开始时置位。
///
/// 为什么用进程级开关而不是逐个函数传参：`op_c_name` 是唯一的映射点，
/// 传参要穿透 `emit_function -> emit_block -> ...` 整条链，改动面远大于收益。
/// 生成器是一次性批处理，进程内不会并发切换。
pub static FIXED_POINT_Q15: std::sync::atomic::AtomicBool =
    std::sync::atomic::AtomicBool::new(false);

/// 当前是否处于 Q15 定点模式（供函数边界转换使用）。
pub fn is_fixed_point() -> bool {
    FIXED_POINT_Q15.load(std::sync::atomic::Ordering::Relaxed)
}

pub fn set_fixed_point(name: Option<&str>) {
    let on = matches!(name.map(|s| s.to_lowercase()).as_deref(), Some("q15"));
    FIXED_POINT_Q15.store(on, std::sync::atomic::Ordering::Relaxed);
}

pub fn op_c_name(id: &str) -> String {
    if FIXED_POINT_Q15.load(std::sync::atomic::Ordering::Relaxed) {
        // 只有这三种在定点下有对应实现；其余保持原样（不猜）
        match id {
            "OP-ADD" => return "q15_add".to_string(),
            "OP-SUB" => return "q15_sub".to_string(),
            "OP-MUL" => return "q15_mul".to_string(),
            "OP-DIV" => return "q15_div".to_string(),
            // 归约也走定点：累加在 int64 里做，写回前饱和
            "OP-SUM" => return "q15_sum".to_string(),
            "OP-MEAN" => return "q15_mean".to_string(),
            "OP-MAX" => return "q15_max".to_string(),
            "OP-MIN" => return "q15_min".to_string(),
            _ => {}
        }
    }
    id.trim_start_matches("OP-").to_lowercase().replace('-', "_")
}

fn is_int_literal(s: &str) -> bool {
    // 允许前导负号：`-1` 是 `end` 的哨兵（见 OP-COLRANGE）
    let body = s.strip_prefix('-').unwrap_or(s);
    !body.is_empty() && body.chars().all(|c| c.is_ascii_digit())
}

/// 按尾维对齐的广播；不可广播返回 None。与 `mlc_ops.c` / `fidelity.py` 同规则。
pub fn bcast_shape(a: &[i64], b: &[i64]) -> Option<Vec<i64>> {
    let n = a.len().max(b.len());
    let mut out = Vec::with_capacity(n);
    for i in 0..n {
        let da = if i + a.len() >= n { a[i + a.len() - n] } else { 1 };
        let db = if i + b.len() >= n { b[i + b.len() - n] } else { 1 };
        if da != db && da != 1 && db != 1 {
            return None;
        }
        out.push(da.max(db));
    }
    Some(out)
}

/// 函数原型。
pub fn proto(f: &Func) -> String {
    let mut params: Vec<String> = Vec::new();
    for a in &f.args {
        if is_scalar_dt(&a.dtype) {
            params.push(format!("int64_t {}", ident(&a.name)));
        } else {
            params.push(format!("mlc_array {}", ident(&a.name)));
        }
    }
    for r in &f.rets {
        let rn = ret_cname(f, &r.name);
        if is_scalar_dt(&r.dtype) {
            params.push(format!("int64_t *{}", rn));
        } else {
            params.push(format!("mlc_array *{}", rn));
        }
    }
    if params.is_empty() {
        params.push("void".to_string());
    }
    format!("mlc_status m2c_{}({});", ident(&f.name), params.join(", "))
}

fn shape_literal(shape: &[i64]) -> String {
    let dims: Vec<String> = shape.iter().map(|d| d.to_string()).collect();
    format!("(int64_t[]){{{}}}", dims.join(", "))
}

/// 若名字其实是**返回值**或**入参**，返回 (实际 C 标识符, 是否指针)。
///
/// 指针 = 返回值（`mlc_array *y`）；非指针 = 入参（`mlc_array x`，按值）。
/// 返回值是否已在**函数入口**初始化过（有声明形状的 ret 会被预先 init）。
///
/// 是的话，`y = 0` / `y = zeros(...)` 只需**填值**，不能再 init ——
/// 否则第一次分配的内存没人释放（值是对的，所有权是错的）。
fn pre_inited(f: &Func, name: &str) -> bool {
    f.rets.iter().any(|r| ident(&r.name) == name && !r.shape.is_empty())
}

fn bind_target(f: &Func, name: &str) -> Option<(String, bool)> {
    if let Some(r) = f.rets.iter().find(|r| ident(&r.name) == name) {
        return Some((ret_cname(f, &r.name), true));
    }
    if let Some(a) = f.args.iter().find(|a| ident(&a.name) == name) {
        return Some((ident(&a.name), false));
    }
    None
}

fn init_call(var: &str, dtype: &str, shape: &[i64], is_ptr: bool) -> Option<String> {
    let dt = c_dtype(dtype)?;
    let target = if is_ptr { var.to_string() } else { format!("&{}", var) };
    Some(format!(
        "    if (mlc_array_init({}, {}, {}, {}) != MLC_OK) {{ return MLC_ERR; }}",
        target,
        dt,
        shape.len(),
        shape_literal(shape)
    ))
}

/// 解析名字的形状：先看声明，再看"写它的那条算子"（可链式，带深度上限）。
///
/// 为什么需要：`sum(A(:,2))` 会被降成 FLATTEN → SLICE → SUM 三条语句，
/// 中间量（`__f1` / `__c2`）没有声明形状。用 `var_shape` 只能拿到 None，
/// 于是 `__c2` 被 init 成 `{1}`，而 slice 要写 3 个元素 —— 运行期 MLC_ERR。
fn resolved_shape(f: &Func, name: &str) -> Option<Vec<i64>> {
    // 每次顶层查询清空记忆表：不同 Func 可能同名（测试里常见 f/f2），
    // 不能让上一函数的形状结果串到下一函数。
    SHAPE_MEMO.with(|m| m.borrow_mut().clear());
    resolved_shape_d(f, name, 0)
}

fn resolved_shape_d(f: &Func, name: &str, depth: u32) -> Option<Vec<i64>> {
    let key = (f.name.clone(), name.to_string(), depth);
    if let Some(hit) = SHAPE_MEMO.with(|m| m.borrow().get(&key).cloned()) {
        return hit;
    }
    let res = resolved_shape_d_uncached(f, name, depth);
    SHAPE_MEMO.with(|m| {
        m.borrow_mut().insert(key, res.clone());
    });
    res
}

fn resolved_shape_d_uncached(f: &Func, name: &str, depth: u32) -> Option<Vec<i64>> {
    if name == "nargin" || name == "nargout" || name == "pi" {
        return Some(vec![1]);
    }
    if let Some(s) = f.var_shape(name) {
        return Some(s);
    }
    // **标量名字**：`const:x:3` / `set:x:1` / `setb:x:...` / `for:x:...` 都是 1×1。
    //
    // 不认它们会怎样：`op:OP-DIV:t:o:z`（两边都是 `const:`）推不出 `t` 的形状，
    // 于是按纪律拒绝生成整条函数（`TODO(shape)` + `MLC_UNIMPLEMENTED`）。
    // 实测这就是 `ninf`（-Inf）那条欠账的真因 —— 它躺了一个多月，理由还写成"数值分岔"。
    let mut scalar_name = false;
    walk_stmts(&f.body, &mut |st| {
        let hit = match st {
            Stmt::Const { name: n, .. } => n == name,
            Stmt::Set { lhs: n, .. } => n == name,
            Stmt::Mov { dst: n, .. } => n == name,
            Stmt::SetBin { lhs: n, .. } => n == name,
            Stmt::For { var: n, .. } => n == name,
            _ => false,
        };
        if hit {
            scalar_name = true;
        }
    });
    if scalar_name {
        return Some(vec![1]);
    }
    // 形状求解的深度上限。原先是 3 —— 那不是环检测，只是"再深就不管了"：
    // `y = 10*log10(mean(sig.*sig)/mean(noise.*noise))` 的链长就是 4，会被误判为"推不出"。
    // 16 足够覆盖真实表达式的链长，同时对 `x = f(x)` 这类自引用仍然终止。
    if depth >= 16 {
        return None;            // 防自引用/环
    }
    let mut found: Option<Vec<i64>> = None;
    walk_stmts(&f.body, &mut |st| {
        if found.is_some() {
            return;
        }
        // `z = zeros(1,3)` 这类局部量的形状来自 fill:
        if let Stmt::Fill { name: n, dims, .. } = st {
            if n == name {
                found = Some(dims.clone());
            }
            return;
        }
        if let Stmt::Op(op) = st {
            if op.lhs != name {
                return;
            }
            match op.id.as_str() {
                // 逐元素标量函数：形状同输入，顺着链拿（depth + 1 防环）
                "OP-SQRT" | "OP-ABS" | "OP-EXP" | "OP-LOG" | "OP-SIN" | "OP-COS"
                | "OP-TAN" | "OP-FLOOR" | "OP-CEIL" | "OP-ROUND" | "OP-LOG2"
                | "OP-LOG10" | "OP-ISINF" | "OP-ISNAN"
                    if op.args.len() == 1 =>
                {
                    if let Some(src) = resolved_shape_d(f, &op.args[0], depth + 1) {
                        found = Some(src);
                    }
                }
                "OP-FLATTEN" if op.args.len() == 1 => {
                    if let Some(src) = resolved_shape_d(f, &op.args[0], depth + 1) {
                        let n: i64 = src.iter().product();
                        found = Some(vec![n]);
                    }
                }
                // 一阶差分（R1585）：沿首个非单维。1-D → [n-1]；2-D r>1 → [r-1,c]；
                // 1×c → [1,c-1]；1×1 拒绝（不造 0 维数组）—— 与 C/VM 同规则。
                "OP-DIFF" if op.args.len() == 1 => {
                    if let Some(src) = resolved_shape_d(f, &op.args[0], depth + 1) {
                        if src.len() == 1 && src[0] >= 1 {
                            found = Some(vec![src[0] - 1]);
                        } else if src.len() == 2 && src[0] > 1 {
                            found = Some(vec![src[0] - 1, src[1]]);
                        } else if src.len() == 2 && src[1] > 1 {
                            found = Some(vec![1, src[1] - 1]);
                        }
                    }
                }
                // 水平拼接：输出长度 = 两侧长度之和（**不是**广播）
                "OP-HCAT" if op.args.len() == 2 => {
                    let sa = resolved_shape_d(f, &op.args[0], depth + 1);
                    let sb = resolved_shape_d(f, &op.args[1], depth + 1);
                    if let (Some(x), Some(y)) = (sa, sb) {
                        if x.len() == 1 && y.len() == 1 {
                            found = Some(vec![x[0] + y[0]]);
                        } else if x.len() == 2 && y.len() == 2 && x[0] == y[0] {
                            found = Some(vec![x[0], x[1] + y[1]]);
                        }
                    }
                }
                // 竖直拼接：与 out_shape 的 OP-VCAT 同一规则（1-D 当 1 行；2-D 行相加列不变）
                "OP-VCAT" if op.args.len() == 2 => {
                    let sa = resolved_shape_d(f, &op.args[0], depth + 1);
                    let sb = resolved_shape_d(f, &op.args[1], depth + 1);
                    if let (Some(x), Some(y)) = (sa, sb) {
                        let fa = if x.len() == 1 { Some((1i64, x[0])) }
                                 else if x.len() == 2 { Some((x[0], x[1])) } else { None };
                        let fb = if y.len() == 1 { Some((1i64, y[0])) }
                                 else if y.len() == 2 { Some((y[0], y[1])) } else { None };
                        if let (Some((ra, ca)), Some((rb, cb))) = (fa, fb) {
                            if ca == cb {
                                found = Some(vec![ra + rb, ca]);
                            }
                        }
                    }
                }
                "OP-SLICE" if op.args.len() == 3 => {
                    let from: Option<i64> = op.args[1].parse().ok();
                    let to: Option<i64> = op.args[2].parse().ok();
                    if let (Some(a), Some(b)) = (from, to) {
                        if b >= a && a >= 1 {
                            found = Some(vec![b - a + 1]);
                        }
                    }
                }
                // 二元逐元素：输出形状 = 两侧广播（与 `out_shape` 用**同一个** `bcast_shape`）
                "OP-ADD" | "OP-SUB" | "OP-MUL" | "OP-DIV" | "OP-POW"
                            | "OP-GT" | "OP-GE" | "OP-LT" | "OP-LE" | "OP-EQ" | "OP-NE" | "OP-AND" | "OP-OR" if op.args.len() == 2 => {
                    let sa = resolved_shape_d(f, &op.args[0], depth + 1);
                    let sb = resolved_shape_d(f, &op.args[1], depth + 1);
                    if let (Some(a), Some(b)) = (sa, sb) {
                        found = bcast_shape(&a, &b);
                    }
                }
                "OP-SCALAR" if op.args.len() == 1 => {
                    found = Some(vec![1]);
                }
                "OP-IDX2" if op.args.len() == 3 => {
                    found = Some(vec![1]);
                }
                "OP-SUM2" if op.args.len() == 1 => {
                    if let Some(sh) = resolved_shape_d(f, &op.args[0], depth + 1) {
                        if sh.len() == 2 && sh[0] > 1 {
                            found = Some(vec![sh[0], 1]);
                        } else if sh.len() == 1 || sh.len() == 2 {
                            found = Some(vec![1]);
                        }
                    }
                }
                "OP-MEAN2" if op.args.len() == 1 => {
                    if let Some(sh) = resolved_shape_d(f, &op.args[0], depth + 1) {
                        if sh.len() == 2 && sh[0] > 1 {
                            found = Some(vec![sh[0], 1]);
                        } else if sh.len() == 1 || sh.len() == 2 {
                            found = Some(vec![1]);
                        }
                    }
                }
                "OP-HILBERTENV" if op.args.len() == 1 => {
                    if let Some(sh) = resolved_shape_d(f, &op.args[0], depth + 1) {
                        found = Some(sh);
                    }
                }
                "OP-SUM" | "OP-MEAN" | "OP-MAX" | "OP-MIN" | "OP-INDEX"
                // 标量结果算子（R1574）：`resolved_shape_d` 原先缺这族 →
                // `isempty(a) || a > 1` 的中间结果 `m2c_c3` 推不出形状 → TODO(shape) 桩
                | "OP-ISEMPTY" | "OP-NUMEL" | "OP-LENGTH" | "OP-SIZE"
                | "OP-ANY" | "OP-ALL" | "OP-NNZ" | "OP-ISREAL" | "OP-ISNUMERIC"
                | "OP-ISEQUAL" | "OP-ISEQUALK" => {
                    found = Some(vec![1]);
                }
                _ => {}
            }
        }
    });
    found
}

fn out_shape(f: &Func, op: &Op) -> Option<Vec<i64>> {
    if matches!(op.id.as_str(), "OP-SUM" | "OP-MEAN" | "OP-MAX" | "OP-MIN")
        && op.args.len() == 1
    {
        // MATLAB 的 sum 默认沿**第一个非单例维**；2-D 的 2x3 -> 1x3。
        let s = resolved_shape(f, &op.args[0])?;
        if s.len() == 1 {
            return Some(vec![1]);
        }
        if s.len() == 2 {
            if s[0] > 1 {
                return Some(vec![1, s[1]]);
            }
            return Some(vec![1]);
        }
        return None; // 3-D+ 暂不推断，避免猜错
    }
    // 逐元素标量函数：输出形状 = 输入形状
    if matches!(
        op.id.as_str(),
        "OP-SQRT" | "OP-ABS" | "OP-EXP" | "OP-LOG"
            | "OP-SIN" | "OP-COS" | "OP-TAN"
            | "OP-FLOOR" | "OP-CEIL" | "OP-ROUND"
            | "OP-LOG2" | "OP-LOG10"
    ) {
        return resolved_shape(f, &op.args[0]);
    }
    // 取列区间：hi == -1（end）时长度只有运行期知道
    if op.id == "OP-COLRANGE" {
        if let (Some(sh), Some(lo), Some(hi)) = (
            resolved_shape(f, &op.args[0]),
            op.args.get(1).and_then(|x| x.parse::<i64>().ok()),
            op.args.get(2).and_then(|x| x.parse::<i64>().ok()),
        ) {
            if sh.len() >= 2 && hi >= lo {
                return Some(vec![sh[0], hi - lo + 1]);
            }
        }
        return None;
    }
    // 取列：输出一维，长度 = 入参的行数
    if op.id == "OP-COL" {
        if let Some(sh) = resolved_shape(f, &op.args[0]) {
            if !sh.is_empty() {
                return Some(vec![sh[0]]);
            }
        }
        return None;
    }
    // 标量结果算子（含 1x1 谓词）
    if op.id == "OP-ISEQUAL" || op.id == "OP-ISEQUALK" {
        return Some(vec![1]);
    }
    if op.id == "OP-ANY" || op.id == "OP-ALL" || op.id == "OP-NNZ"
        || op.id == "OP-ISREAL" || op.id == "OP-ISNUMERIC"
    {
        return Some(vec![1]);
    }
    if op.id == "OP-ISEMPTY"
        || op.id == "OP-NUMEL"
        || op.id == "OP-LENGTH"
        || op.id == "OP-SIZE"
    {
        return Some(vec![1]);
    }

    // A(i,:)：行切片，长度 = 列数
    if op.id == "OP-ROW" && op.args.len() == 2 {
        let sa = resolved_shape(f, &op.args[0])?;
        if sa.len() != 2 {
            return None;
        }
        return Some(vec![sa[1]]);
    }

    // y(i)=v 是**就地写**：形状沿用目标数组，不产生新对象
    if op.id == "OP-SETIDX" {
        return f.var_shape(&op.lhs);
    }

    // i64 标量 → 1×1 数组（R1593）
    if op.id == "OP-SCALAR" && op.args.len() == 1 {
        return Some(vec![1]);
    }
    // 二维下标读取 A(i,j) → 1×1（R1594/B1：早先缺这条，known shape 下
    // out_shape 落到 s0=shape(A)，把返回数组错初始化成 2×3 → mlc_op_idx2 报错）
    if op.id == "OP-IDX2" && op.args.len() == 3 {
        return Some(vec![1]);
    }
    // 按行求和 sum(A,2)（R1588）：2-D rows>1 → [rows,1]；1-D / 1×c → [1]
    if op.id == "OP-SUM2" && op.args.len() == 1 {
        let sa = resolved_shape(f, &op.args[0])?;
        if sa.len() == 1 {
            return Some(vec![1]);
        }
        if sa.len() == 2 {
            if sa[0] > 1 {
                return Some(vec![sa[0], 1]);
            }
            return Some(vec![1]);
        }
        return None;
    }
    if op.id == "OP-MEAN2" && op.args.len() == 1 {
        let sa = resolved_shape(f, &op.args[0])?;
        if sa.len() == 1 {
            return Some(vec![1]);
        }
        if sa.len() == 2 {
            if sa[0] > 1 {
                return Some(vec![sa[0], 1]);
            }
            return Some(vec![1]);
        }
        return None;
    }
    if REDUCTIONS.contains(&op.id.as_str()) || op.id == "OP-INDEX" {
        return Some(vec![1]);
    }
    // 一阶差分（R1585）：形状规则与 resolved_shape_d 同
    if op.id == "OP-DIFF" && op.args.len() == 1 {
        let sa = resolved_shape(f, &op.args[0])?;
        if sa.len() == 1 && sa[0] >= 1 {
            return Some(vec![sa[0] - 1]);
        }
        if sa.len() == 2 && sa[0] > 1 {
            return Some(vec![sa[0] - 1, sa[1]]);
        }
        if sa.len() == 2 && sa[1] > 1 {
            return Some(vec![1, sa[1] - 1]);
        }
        return None;
    }
    // A(:)：展平成 numel，确定
    if op.id == "OP-FLATTEN" && op.args.len() == 1 {
        let sa = resolved_shape(f, &op.args[0])?;
        let n: i64 = sa.iter().product();
        return Some(vec![n]);
    }
    // x(x>k)：命中数是**数据相关**的，生成期算不出来 —— 用声明形状，
    // 由 C 侧在运行时校验"命中数 == out 长度"，不符就 MLC_ERR。
    if op.id == "OP-MASK" || op.id == "OP-FIND" {
        return None;   /* 长度数据相关：由算子分配，运行时才知道 */
    }
    // 竖直拼接 `[a; b]`：**1-D 先当 1 行**（`[n]` → `[1, n]`，`[x; x]` → `[2, n]`），
    // 2-D 行数相加、列数不变 —— 与 VM `_op_vcat` 和 C `mlc_op_vcat_alloc` 同一规则。
    // 原先这里没有分支，掉进 bcast 兜底：`[4] ; [4]` → `[4]`，而运行期是 `[2, 4]`，
    // 于是形状推不出 → 整函数落进 `TODO(shape)` 桩（mat4x4 用例 501 个全卡这里）。
    if op.id == "OP-VCAT" && op.args.len() == 2 {
        let sa = resolved_shape(f, &op.args[0])?;
        let sb = resolved_shape(f, &op.args[1])?;
        let (ra, ca) = match sa.len() {
            1 => (1i64, sa[0]),
            2 => (sa[0], sa[1]),
            _ => return None,
        };
        let (rb, cb) = match sb.len() {
            1 => (1i64, sb[0]),
            2 => (sb[0], sb[1]),
            _ => return None,
        };
        if ca != cb {
            return None;
        }
        return Some(vec![ra + rb, ca]);
    }
    // 水平拼接 `[a b]`：长度 = 两侧之和 —— **不是广播**。
    //
    // 这里原先没有分支，于是掉进函数末尾的广播兜底：`bcast([3],[3]) = [3]`，
    // 而 `mlc_op_hcat` 需要 6，运行时 `numel(out) != sh` → MLC_ERR。
    // 更糟的是它会**覆盖显式注解**（`% @m2c shape y 6` 被改成 3 并只留一句 WARN）——
    // R894 的三个 `op_hcat_*` C 侧 error 就是这么来的。
    if op.id == "OP-HCAT" && op.args.len() == 2 {
        let sa = resolved_shape(f, &op.args[0])?;
        let sb = resolved_shape(f, &op.args[1])?;
        if sa.len() == 1 && sb.len() == 1 {
            return Some(vec![sa[0] + sb[0]]);
        }
        // **2-D `[a b]`**（R1561）：行数必须相同、列数相加（与 VM/C 的 hcat 同规则）。
        if sa.len() == 2 && sb.len() == 2 {
            if sa[0] != sb[0] {
                return None;
            }
            return Some(vec![sa[0], sa[1] + sb[1]]);
        }
        return None;          // 维度混合：不猜
    }
    // 切片：1-D，长度 = to - from + 1（边界是字面量才算得出）
    if op.id == "OP-SLICE" && op.args.len() == 3 {
        let sa = resolved_shape(f, &op.args[0])?;
        if sa.len() != 1 {
            return None;
        }
        let from: i64 = op.args[1].parse().ok()?;
        let to: i64 = op.args[2].parse().ok()?;
        if from < 1 || to < from || to > sa[0] {
            return None;
        }
        return Some(vec![to - from + 1]);
    }
    // 转置：形状是 [n, m]
    if op.id == "OP-TRANSPOSE" && op.args.len() == 1 {
        let s = resolved_shape(f, &op.args[0])?;
        if s.len() != 2 {
            return None;
        }
        return Some(vec![s[1], s[0]]);
    }
    // 矩阵乘：形状是 [a.m, b.n]，不是广播结果（广播会把 2x3 与 3x2 判成不可广播）
    if op.id == "OP-MATMUL" && op.args.len() == 2 {
        let sa = resolved_shape(f, &op.args[0])?;
        let sb = resolved_shape(f, &op.args[1])?;
        if sa.len() != 2 || sb.len() != 2 || sa[1] != sb[0] {
            return None;
        }
        return Some(vec![sa[0], sb[1]]);
    }
    if op.id == "OP-HILBERTENV" && op.args.len() == 1 {
        return resolved_shape(f, &op.args[0]);
    }
    if op.id == "OP-RESHAPE" {
        return None;   /* 输出形状由运行期 rows/cols 决定，算子自分配 */
    }
    let s0 = resolved_shape(f, &op.args[0]);
    if op.args.len() == 2 {
        let s1 = resolved_shape(f, &op.args[1]);
        if let (Some(a), Some(b)) = (s0.clone(), s1.clone()) {
            return bcast_shape(&a, &b);
        }
    }
    s0
}

/// 某个名字的形状：取**最后一条写它**的算子的输出形状（含嵌套块）。
#[cfg(test)]
mod tests {
    use super::*;
    use crate::mir::parse;

    #[test]
    fn vcat_shape_2d_rules() {
        // `[a; b]`：1-D 先当 1 行（[4];[4] → [2,4]），2-D 行相加列不变（[2,4];[4] → [3,4]）。
        // 以前没有这个分支，掉进 bcast 兜底 → 形状推不出 → 整函数落成 TODO(shape) 桩
        // （mat4x4 的 501 个用例全卡在这里）。
        let f = &parse(concat!(
            "version 3\nfunc:f\narg:a:f64:4\narg:b:f64:4\n",
            "ret:y:f64:2,4\nop:OP-VCAT:y:a:b\nend\n"))
            .unwrap()[0];
        match &f.body[0] {
            Stmt::Op(op) => assert_eq!(out_shape(f, op), Some(vec![2, 4])),
            _ => panic!("expected op"),
        }
        let f2 = &parse(concat!(
            "version 3\nfunc:f\narg:a:f64:2,4\narg:b:f64:4\n",
            "ret:y:f64:3,4\nop:OP-VCAT:y:a:b\nend\n"))
            .unwrap()[0];
        match &f2.body[0] {
            Stmt::Op(op) => assert_eq!(out_shape(f2, op), Some(vec![3, 4])),
            _ => panic!("expected op"),
        }
    }

    #[test]
    fn pow_shape_is_broadcast() {
        // `.^` 与四则同属逐元素广播：形状取 bcast（R1568）
        let f = &parse(concat!(
            "version 3\nfunc:f\narg:a:f64:2,3\narg:b:f64:2,3\n",
            "ret:y:f64:2,3\nop:OP-POW:y:a:b\nend\n"))
            .unwrap()[0];
        match &f.body[0] {
            Stmt::Op(op) => assert_eq!(out_shape(f, op), Some(vec![2, 3])),
            _ => panic!("expected op"),
        }
    }

    #[test]
    fn sum_2d_shape_is_row_vector() {
        let f = &parse(concat!(
            "version 3\nfunc:f\narg:x:f64:2,3\n",
            "ret:s:f64:1,3\nop:OP-SUM:s:x\nend\n"))
            .unwrap()[0];
        match &f.body[0] {
            Stmt::Op(op) => assert_eq!(out_shape(f, op), Some(vec![1, 3])),
            _ => panic!("expected op"),
        }
    }

    #[test]
    fn op_keeps_source_line() {
        let f = &parse(concat!(
            "version 3\nfunc:f\narg:a:f64:2\n",
            "# src:42\nop:OP-ADD:a:a:a\n# src:55\nop:OP-SUM:a:a\nend\n"))
            .unwrap()[0];
        match &f.body[0] {
            Stmt::Op(op) => assert_eq!(op.src, 42),
            _ => panic!("expected op"),
        }
        match &f.body[1] {
            Stmt::Op(op) => assert_eq!(op.src, 55),
            _ => panic!("expected op"),
        }
    }

    #[test]
    fn non_op_stmt_keeps_source_line() {
        let f = &parse(concat!(
            "version 3\nfunc:f\narg:a:f64:2\n",
            "# src:7\nset:i:1\n# src:9\ncall:a:a\nend\n"))
            .unwrap()[0];
        match &f.body[0] {
            Stmt::Set { src, .. } => assert_eq!(*src, 7),
            _ => panic!("expected set"),
        }
        match &f.body[1] {
            Stmt::Call { src, .. } => assert_eq!(*src, 9),
            _ => panic!("expected call"),
        }
    }

    #[test]
    fn dynamic_mask_shape_is_unknown() {
        let f = &parse(concat!(
            "version 3\nfunc:f\narg:v:f64:3\nret:z:f64:2\n",
            "op:OP-MASK:z:v:0:1\nend\n"))
            .unwrap()[0];
        match &f.body[0] {
            Stmt::Op(op) => assert_eq!(out_shape(f, op), None),
            _ => panic!("expected op"),
        }
    }

}


pub(crate) fn out_shape_for(f: &Func, name: &str, known: &[Func]) -> Option<Vec<i64>> {
    let mut shape = None;
    walk_stmts(&f.body, &mut |s| match s {
        Stmt::Op(op) => {
            if op.lhs == name {
                shape = out_shape(f, op).or_else(|| shape.clone());
            }
        }
        // `A = zeros(m,n)` —— 维度写死在 MIR 里，形状**确定**
        Stmt::Fill { name: n2, dims, .. } if n2 == name => {
            shape = Some(dims.clone()).or_else(|| shape.clone());
        }
        // `A = 3` / `A = <数字字面量>` —— 标量，形状 1x1
        Stmt::Set { lhs, .. } | Stmt::SetBin { lhs, .. } if lhs == name => {
            shape = Some(vec![1]).or_else(|| shape.clone());
        }
        Stmt::Const { name: n2, .. } if n2 == name => {
            shape = Some(vec![1]).or_else(|| shape.clone());
        }
        // `mov:X:<数字>` 也是"X 是 1 元素"的证据（与 const 同口径）
        Stmt::Mov { dst: n3, value, .. } if n3 == name && is_int_literal(value) => {
            shape = Some(vec![1]).or_else(|| shape.clone());
        }
        // `A = f(x)` —— 取被调函数第一个返回值的**已标注**形状；没标注就是 None
        Stmt::Call { lhs, func, .. } if lhs == name => {
            let sh = known
                .iter()
                .find(|k| k.name == *func)
                .and_then(|k| k.rets.first())
                .map(|r| r.shape.clone())
                .filter(|v| !v.is_empty());
            if sh.is_some() {
                shape = sh;
            }
        }
        _ => {}
    });
    shape
}

/// 作为**输入**使用一个名字时的 C 写法：
/// * `i64` 标量 → 名字本身
/// * 返回值（`mlc_array *` 形参）→ 名字本身（已经是指针）
/// * 局部临时（`mlc_array` 值）→ `&名字`
fn arg_ref(f: &Func, name: &str) -> String {
    if f.var_dtype(name).map(|d| is_scalar_dt(&d)).unwrap_or(false) {
        return ident(name);
    }
    if f.rets.iter().any(|r| r.name == name) {
        return ret_cname(f, name);
    }
    format!("&{}", ident(name))
}

/// 名字是否是"标量值"，从而需要桥接成 1×1 `mlc_array` 才能当算子实参。
///
/// 两类：**声明过标量 dtype 的量**，以及**循环变量**（`for i = 1:n` ——
/// 它是 `int64_t`，不在 `var_dtype` 里，但同样是标量）。
/// 两者漏任一类，生成物都会把一个裸标量指针当数组传，gcc 报
/// `incompatible pointer type`，而错误点离原因很远。
fn is_scalar_name(f: &Func, name: &str) -> bool {
    if name == "nargin" || name == "nargout" || name == "pi" {
        return true;
    }
    if f.var_dtype(name).map(|d| is_scalar_dt(&d)).unwrap_or(false) {
        return true;
    }
    let mut hit = false;
    walk_stmts(&f.body, &mut |st| {
        if hit {
            return;
        }
        if let Stmt::For { var, .. } = st {
            if var == name {
                hit = true;
            }
        }
    });
    hit
}


fn emit_op(f: &Func, op: &Op, out_is_ptr: bool, indent: &str) -> Vec<String> {
    let mut out = Vec::new();
    let pad = indent.to_string();
    // 给扩展/调试器留可读的源码行号；没有行号就不写，绝不伪造。
    if op.src > 0 {
        out.push(format!("{}/* @m2c src:{} */", pad, op.src));
    }
    let lhs = ident(&op.lhs);
    // **目标侧桥接**（R958）：返回值声明成 i64 时，C 原型是 `int64_t *y`，
    // 而算子要 `mlc_array*`。R886/R924 只桥接了**实参**侧（`is_scalar_name`），
    // 目标侧一直直接把裸标量指针传进去 —— 实测 `edge_scalar` 生成物
    // `st = mlc_op_add(&__s0_6, &__s1_6, y);` 直接 gcc 报
    // `passing argument 3 of 'mlc_op_add' from incompatible pointer type`，
    // 整个 ② 段（编译+跑数）失败。
    // 做法：先算到一个 1×1 临时数组，再写回标量。
    let lhs_is_scalar_out = out_is_ptr && is_scalar_name(f, &op.lhs);
    let out_tmp = if lhs_is_scalar_out {
        Some(format!("__so_{}", op.src))
    } else {
        None
    };
    if let Some(t) = &out_tmp {
        out.push(format!("{}mlc_array {};", pad, t));
        out.push(format!(
            "{}if (mlc_array_init(&{}, MLC_F64, 1, (int64_t[]){{1}}) != MLC_OK) {{ return MLC_ERR; }}",
            pad, t
        ));
    }
    let dst = match (&out_tmp, out_is_ptr) {
        (Some(t), _) => format!("&{}", t),
        (None, true) => ret_cname(f, &op.lhs),
        (None, false) => format!("&{}", lhs),
    };

    // 矩阵乘的约束在**生成时**就校验：留给运行时报错等于把问题推迟到用户那边，
    // 而这里形状是已知的 —— 已知就该拒绝。
    if op.id == "OP-MATMUL" {
        let sa = f.var_shape(&op.args[0]);
        let sb = f.var_shape(&op.args[1]);
        let bad = match (&sa, &sb) {
            (Some(a), Some(b)) => {
                a.len() != 2 || b.len() != 2 || a[1] != b[0]
            }
            _ => false, // 形状未知：交给运行时（out_shape 会发 TODO）
        };
        if bad {
            out.push(format!(
                "    /* TODO(OP-MATMUL): 形状 {:?} x {:?} 不是可乘的 2-D */",
                sa.unwrap_or_default(),
                sb.unwrap_or_default()
            ));
            out.push("    return MLC_UNIMPLEMENTED;".to_string());
            return out;
        }
    }

    // 切片的约束在生成时校验：越界不截断（截断会让错误静默通过）
    if op.id == "OP-SLICE" && op.args.len() == 3 {
        let shape = f.var_shape(&op.args[0]);
        let from: Option<i64> = op.args[1].parse().ok();
        let to: Option<i64> = op.args[2].parse().ok();
        let bad = match (shape, from, to) {
            (Some(sh), Some(a), Some(b)) => {
                sh.len() != 1 || a < 1 || b < a || b > sh[0]
            }
            _ => false, // 形状/边界不全是字面量：交给 out_shape 发 TODO
        };
        if bad {
            // R1594/B1：越界切片是**错误**（fail-fast），不是"未实现桩"。
            // 早先返回 MLC_UNIMPLEMENTED，输出只写 f: unimplemented、link2 还当 OK；
            // 改为 MLC_ERR 使主程序打印 f: error 且分析器按失败记录（越界不截断）。
            out.push(format!(
                "    /* OP-SLICE: 边界 {}:{} 与形状 {:?} 不匹配 -> MLC_ERR（R1594/B1） */",
                op.args[1], op.args[2],
                f.var_shape(&op.args[0]).unwrap_or_default()
            ));
            out.push("    return MLC_ERR;".to_string());
            return out;
        }
    }

    if !is_implemented(&op.id) {
        let why = if C_UNIMPLEMENTED.contains(&op.id.as_str()) {
            "C 落点未实现（诚实边界）"
        } else {
            "未知算子"
        };
        out.push(format!("{}/* {}: {} */", pad, op.id, why));
        out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
        return out;
    }

    for (ai, a) in op.args.iter().enumerate() {
        let declared = f.declared().iter().any(|d| d == a);
        let lit = is_int_literal(a);
        // R1587：OP-SLICE 的边界位（args[1]/args[2]）允许 `end` / `end±k` 哨兵
        // —— 它们不是变量名，由下方 bound() 按 `mlc_array_numel(arg0)` 求值。
        let end_tok = (matches!(op.id.as_str(),
                                 "OP-SLICE" | "OP-INDEX" | "OP-COL" | "OP-IDX2")
                       && ai >= 1) && {
            let t = a.trim();
            t == "end" || t.strip_prefix("end-").map(|d| d.trim().parse::<i64>().is_ok()).unwrap_or(false)
                || t.strip_prefix("end+").map(|d| d.trim().parse::<i64>().is_ok()).unwrap_or(false)
        };
        // 作用域检查针对的是**名字**：数值字面量没有作用域可言，
        // 任何算子位置都放行。早先按算子白名单（先 OP-INDEX、后补 OP-SLICE），
        // 每加一个带常量的算子就要再补一次 —— 那是把原则写成了特例。
        let builtin_const = a == "pi" || a == "nargin" || a == "nargout";
        if !declared && !lit && !end_tok && !builtin_const {
            out.push(format!(
                "{}/* TODO(arg): {} 不在作用域内（参数/返回值/已映射输出里都没有）*/",
                pad,
                sanitize_comment(a)
            ));
            out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
            return out;
        }
    }

    let arg0 = arg_ref(f, &op.args[0]);
    // 运行期维度填充（`ones(m,n)` 且 m/n 是变量）：由算子自己分配
    // 竖直拼接 `[a;b]`：列数相同、行数相加（运行期才知道行数）
    if op.id == "OP-VCAT" && op.args.len() == 2 {
        out.push(format!("{}st = mlc_op_vcat_alloc(&{}, &{}, {});",
                         pad, ident(&op.args[0]), ident(&op.args[1]), dst));
        return out;
    }
    // `y = size(x)`（无维度参数）：返回维度向量
    if op.id == "OP-SIZE" && op.args.len() == 1 {
        out.push(format!("{}st = mlc_op_size_all(&{}, {});",
                         pad, ident(&op.args[0]), dst));
        return out;
    }
    // 二维元素赋值 `A(i,j) = v`：args = [i, j, v]（左值就是被写的数组）
    if op.id == "OP-SETIDX2" && op.args.len() == 3 {
        match (idx_operand(f, &op.args[0]), idx_operand(f, &op.args[1])) {
            (Some(ri), Some(ci)) => out.push(format!(
                "{}st = mlc_op_setidx2({}, {}, {}, &{});",
                pad, dst, ri, ci, ident(&op.args[2]))),
            _ => {
                out.push(format!(
                    "{}/* TODO(OP-SETIDX2): 下标 {}/{} 不是 i64 标量，args=[{}] */",
                    pad, op.args[0], op.args[1], op.args.join(", ")));
                out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
            }
        }
        return out;
    }
    // 集合差：`setdiff(a,b)`（1-D 标量集合，输出长度运行期才知道）
    if op.id == "OP-SETDIFF" && op.args.len() == 2 {
        let plain = |x: &String| {
            !x.is_empty()
                && x.chars().next().map_or(false, |c| c.is_alphabetic() || c == '_')
                && x.chars().all(|c| c.is_alphanumeric() || c == '_')
        };
        if plain(&op.args[0]) && plain(&op.args[1]) {
            out.push(format!("{}st = mlc_op_setdiff_alloc(&{}, &{}, {});",
                             pad, ident(&op.args[0]), ident(&op.args[1]), dst));
        } else {
            out.push(format!(
                "{}/* TODO(OP-SETDIFF): 参数必须是数组名，实际 args=[{}] */",
                pad, op.args.join(", ")));
            out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
        }
        return out;
    }
    // 注意：`op.args` **不含左值**（`op:OP-FILLA:y:__n1:__n2:1` -> args = [__n1, __n2, 1]）
    if op.id == "OP-FILLA" && op.args.len() == 3 {
        match (idx_operand(f, &op.args[0]), idx_operand(f, &op.args[1])) {
            (Some(r), Some(c)) => out.push(format!(
                "{}st = mlc_op_fill_alloc({}, {}, {}, {});",
                pad, r, c, op.args[2], dst)),
            _ => {
                out.push(format!(
                    "{}/* TODO(OP-FILLA): 维度 {}/{} 不是 i64 标量 */",
                    pad, op.args[0], op.args[1]));
                out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
            }
        }
        return out;
    }
    // 二维下标（形状未知）：两个下标都交给运行时，由 C 用 a->shape[0] 自己算
    if op.id == "OP-IDX2" && op.args.len() == 3 {
        // R1594：未知形状的 `A(end, 2)` / `A(2, end-1)` —— `end` 按维度取
        // `shape[0]`（行）或 `shape[1]`（列）；变量/字面量走 idx_operand。
        let _bnd_i = |tok: &str, dim: usize| -> Option<String> {
            if let Some(v) = idx_operand(f, tok) {
                return Some(v);
            }
            let t = tok.trim();
            let rest = t.strip_prefix("end")?;
            let base = format!(
                "(int64_t)(({})->ndim >= {} ? ({})->shape[{}] : 0)",
                arg0, dim + 1, arg0, dim
            );
            let r = rest.trim();
            if r.is_empty() {
                return Some(base);
            }
            if let Some(d) = r.strip_prefix('-') {
                return d.trim().parse::<i64>().ok()
                    .map(|n| format!("({} - {})", base, n));
            }
            if let Some(d) = r.strip_prefix('+') {
                return d.trim().parse::<i64>().ok()
                    .map(|n| format!("({} + {})", base, n));
            }
            None
        };
        match (_bnd_i(&op.args[1], 0), _bnd_i(&op.args[2], 1)) {
            (Some(ri), Some(ci)) => out.push(format!(
                "{}st = mlc_op_idx2({}, {}, {}, {});",
                pad, arg0, ri, ci, dst)),
            _ => {
                out.push(format!(
                    "{}/* TODO(OP-IDX2): 下标 {}/{} 不是 i64 标量 */",
                    pad, op.args[1], op.args[2]));
                out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
            }
        }
        return out;
    }
    if op.id == "OP-SCALAR" && op.args.len() == 1 {
        // R1593：arg 是 i64 标量名（或字面量）→ mlc_op_scalar(int64_t v, mlc_array *out)
        let v = match idx_operand(f, &op.args[0]) {
            Some(x) => x,
            None => {
                out.push(format!(
                    "{}/* TODO(OP-SCALAR): 实参 {} 不是 i64 标量 */",
                    pad, sanitize_comment(&op.args[0])));
                out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
                return out;
            }
        };
        out.push(format!("{}st = mlc_op_scalar({}, {});", pad, v, dst));
    } else if op.id == "OP-INDEX" {
        if op.args.len() != 2 {
            out.push(format!("{}/* TODO(OP-INDEX): 需要 2 个参数，实际 {} */",
                             pad, op.args.len()));
            out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
            return out;
        }
        let idx = &op.args[1];
        // 索引可以是：字面量 / i64 标量 / 循环变量 / **`set:` 出来的 mlc_array 局部量**
        // （R1320：`k = lo` 之后 `x(k)` —— moving_avg 的 while 体就是这个形态，
        //  早先直接退化成 TODO(OP-INDEX)，整函数变桩）。
        let dt = f.var_dtype(idx).unwrap_or_default();
        let _end_idx: Option<String> = idx.trim().strip_prefix("end").and_then(|rest| {
            let base = format!("(int64_t)mlc_array_numel({})", arg0);
            let r = rest.trim();
            if r.is_empty() {
                return Some(base);
            }
            if let Some(d) = r.strip_prefix('-') {
                return d.trim().parse::<i64>().ok().map(|n| format!("({} - {})", base, n));
            }
            if let Some(d) = r.strip_prefix('+') {
                return d.trim().parse::<i64>().ok().map(|n| format!("({} + {})", base, n));
            }
            None
        });
        let idx_c = if let Some(ec) = _end_idx {
            ec
        } else if is_int_literal(idx) {
            format!("(int64_t){}", idx)
        } else if is_scalar_dt(&dt) || f.is_loop_var(idx) {
            ident(idx)
        } else if f.declared().iter().any(|d| d == idx) {
            // 同名入参+返回值（`function v = f(v)`）：体内读 v 必须读返回槽 `v_out`，
            // 否则读到的是调用前的旧入参（yaml_remove_comment_end 的 trim 循环实测）。
            let is_ret = f.rets.iter().any(|r| &r.name == idx);
            let base = if is_ret {
                format!("{}->data", ret_cname(f, idx))
            } else {
                format!("{}.data", ident(idx))
            };
            format!("(int64_t)((const double *){})[0]", base)
        } else {
            out.push(format!(
                "{}/* TODO(OP-INDEX): 索引 {} 不是 i64 标量（mlc_op_index 要 int64_t）*/",
                pad,
                sanitize_comment(idx)
            ));
            out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
            return out;
        };
        out.push(format!("{}st = mlc_op_index({}, {}, {});", pad, arg0, idx_c, dst));
    } else if op.id == "OP-RESHAPE" && op.args.len() == 3 {
        match (idx_operand(f, &op.args[1]), idx_operand(f, &op.args[2])) {
            (Some(r), Some(c)) => out.push(format!(
                "{}st = mlc_op_reshape({}, {}, {}, {});", pad, arg0, r, c, dst)),
            _ => {
                out.push(format!(
                    "{}/* TODO(OP-RESHAPE): 维度 {}/{} 不是 i64 标量 */",
                    pad, op.args[1], op.args[2]));
                out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
            }
        }
    } else if op.id == "OP-MEAN2" && op.args.len() == 1 {
        out.push(format!("{}st = mlc_op_mean2({}, {});", pad, arg0, dst));
    } else if op.args.len() == 1 {
        out.push(format!("{}st = mlc_op_{}({}, {});", pad, op_c_name(&op.id), arg0, dst));
    } else if op.id == "OP-COLRANGE" && op.args.len() == 3 {
        out.push(format!(
            "{}st = mlc_op_colrange({}, (int64_t){}, (int64_t){}, {});",
            pad, arg0, op.args[1], op.args[2], dst
        ));
    } else if op.id == "OP-COL" && op.args.len() == 2 {
        let j = &op.args[1];
        let _end_col: Option<String> = j.trim().strip_prefix("end").and_then(|rest| {
            let base = format!(
                "(int64_t)(({0})->ndim == 2 ? ({0})->shape[1] : (({0})->ndim == 1 ? ({0})->shape[0] : 0))",
                arg0);
            let r = rest.trim();
            if r.is_empty() {
                return Some(base);
            }
            if let Some(d) = r.strip_prefix('-') {
                return d.trim().parse::<i64>().ok().map(|n| format!("({} - {})", base, n));
            }
            if let Some(d) = r.strip_prefix('+') {
                return d.trim().parse::<i64>().ok().map(|n| format!("({} + {})", base, n));
            }
            None
        });
        let jc = if let Some(ec) = _end_col {
            ec
        } else if is_int_literal(j) {
            format!("(int64_t){}", j)
        } else {
            ident(j)
        };
        out.push(format!(
            "{}st = mlc_op_col({}, {}, {});",
            pad, arg0, jc, dst
        ));
    } else if op.id == "OP-SIZE" && op.args.len() == 2 {
        // 第二个参数是**维度字面量**（与 OP-INDEX 的索引同一种处理）
        let dim = &op.args[1];
        if dim.parse::<i64>().is_err() {
            out.push(format!("{}/* TODO(OP-SIZE): 维度必须是整数字面量 */", pad));
            out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
            return out;
        }
        out.push(format!(
            "{}st = mlc_op_size_dim({}, (int64_t){}, {});",
            pad, arg0, dim, dst
        ));
    } else if op.id == "OP-MASK" && op.args.len() == 3 {
        let cmp = &op.args[1];
        let k = &op.args[2];
        let ok = cmp.parse::<i64>().is_ok() && k.parse::<f64>().is_ok();
        if !ok {
            out.push(format!("{}/* TODO(OP-MASK): 比较码/阈值必须是字面量 */", pad));
            out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
            return out;
        }
        // 动态长度：调用 _alloc 变体，dst 直接是 out（由算子分配）
        out.push(format!("{}st = mlc_op_mask_alloc({}, {}, {}, {});",
                         pad, arg0, cmp, k, dst));
    } else if op.id == "OP-ISEQUAL" && op.args.len() == 2 {
        let arg1 = arg_ref(f, &op.args[1]);
        out.push(format!(
            "{}if (mlc_op_isequal({}, {}, {}) != MLC_OK) {{ return MLC_ERR; }}",
            pad, arg0, arg1, dst
        ));
    } else if op.id == "OP-ISEQUALK" && op.args.len() == 2 {
        let k = &op.args[1];
        if k.parse::<f64>().is_err() {
            out.push(format!("{}/* TODO(OP-ISEQUALK): 阈值必须是数字字面量 */", pad));
            out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
            return out;
        }
        out.push(format!(
            "{}if (mlc_op_isequal_k({}, {}, {}) != MLC_OK) {{ return MLC_ERR; }}",
            pad, arg0, k, dst
        ));
    } else if op.id == "OP-FIND3" && op.args.len() == 4 {
        let cmp = &op.args[1];
        let k = &op.args[2];
        let n = &op.args[3];
        let ok = cmp.parse::<i64>().is_ok() && k.parse::<f64>().is_ok()
            && n.parse::<i64>().is_ok();
        if !ok {
            out.push(format!("{}/* TODO(OP-FIND3): 比较码/阈值/个数必须是字面量 */", pad));
            out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
            return out;
        }
        out.push(format!(
            "{}if (mlc_op_find_n({}, {}, {}, (int64_t){}, {}) != MLC_OK) {{ return MLC_ERR; }}",
            pad, arg0, cmp, k, n, dst
        ));
    } else if op.id == "OP-FIND2" && op.args.len() == 3 {
        let cmp = &op.args[2];
        if cmp.parse::<i64>().is_err() {
            out.push(format!("{}/* TODO(OP-FIND2): 比较码必须是字面量 */", pad));
            out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
            return out;
        }
        let arg1 = arg_ref(f, &op.args[1]);
        out.push(format!(
            "{}if (mlc_op_find_masked({}, {}, {}, {}) != MLC_OK) {{ return MLC_ERR; }}",
            pad, arg0, arg1, cmp, dst
        ));
    } else if op.id == "OP-FIND" && op.args.len() == 3 {
        let cmp = &op.args[1];
        let k = &op.args[2];
        let ok = cmp.parse::<i64>().is_ok() && k.parse::<f64>().is_ok();
        if !ok {
            out.push(format!("{}/* TODO(OP-FIND): 比较码/阈值必须是字面量 */", pad));
            out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
            return out;
        }
        out.push(format!("{}st = mlc_op_find_alloc({}, {}, {}, {});",
                         pad, arg0, cmp, k, dst));
    } else if op.id == "OP-SLICE" && op.args.len() == 3 {
        let from = &op.args[1];
        let to = &op.args[2];
        // 边界可以是字面量 / i64 已知标量 / `end`、`end±k` 哨兵（R1587，未知形状时
        // 由 mir.py 直接写哨兵；这里用 `mlc_array_numel(arg0)` 求基址数组长度）。
        let _bound = |tok: &str| -> Option<String> {
            if let Some(v) = idx_operand(f, tok) {
                return Some(v);
            }
            let t = tok.trim();
            let rest = t.strip_prefix("end")?;
            let base = format!("(int64_t)mlc_array_numel({})", arg0);
            let rest = rest.trim();
            if rest.is_empty() {
                return Some(base);
            }
            if let Some(d) = rest.strip_prefix('-') {
                let n: i64 = d.trim().parse().ok()?;
                return Some(format!("({} - {})", base, n));
            }
            if let Some(d) = rest.strip_prefix('+') {
                let n: i64 = d.trim().parse().ok()?;
                return Some(format!("({} + {})", base, n));
            }
            None
        };
        let (fc, tc) = match (_bound(from), _bound(to)) {
            (Some(a), Some(b)) => (a, b),
            _ => {
                out.push(format!(
                    "{}/* TODO(OP-SLICE): 边界 {}/{} 既不是字面量也不是已知标量 */",
                    pad, from, to));
                out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
                return out;
            }
        };
        out.push(format!(
            "{}st = mlc_op_slice({}, {}, {}, {});",
            pad, arg0, fc, tc, dst));
    } else if op.id == "OP-ROW" && op.args.len() == 2 {
        let idx = &op.args[1];
        let idx_c = if is_int_literal(idx) {
            format!("(int64_t){}", idx)
        } else {
            ident(idx)
        };
        out.push(format!("{}st = mlc_op_row({}, {}, {});", pad, arg0, idx_c, dst));
    } else if op.id == "OP-SETIDX" && op.args.len() == 2 {
        // args = (右值, 下标)；目标数组就是 dst（就地写，不分配）
        //
        // **右值也要桥接**（R924）：`y(i) = lo` 里 `lo` 是 i64 标量，
        // 而 C 原型要 `const mlc_array*`。R886 只修了**下标**那一侧，
        // 于是 `clip_m.c` 报 `passing argument 2 of 'mlc_op_setidx'
        // makes pointer from integer`（真实工程实测）。
        let mut bridge: Vec<String> = Vec::new();
        let val = if is_scalar_name(f, &op.args[0]) {
            let t = format!("__sv_{}", op.src);
            bridge.push(format!("{}mlc_array {};", pad, t));
            bridge.push(format!(
                "{}if (mlc_array_init(&{}, MLC_F64, 1, (int64_t[]){{1}}) != MLC_OK) {{ return MLC_ERR; }}",
                pad, t));
            bridge.push(format!("{}((double *){}.data)[0] = (double){};",
                                pad, t, ident(&op.args[0])));
            format!("&{}", t)
        } else {
            arg_ref(f, &op.args[0])
        };
        let idx = &op.args[1];
        // 下标一律走 `idx_operand`（它认得字面量 / i64 标量 / **f64 数组的 [0]**）。
        // 原来这里只写 `ident(idx)`，而下标常常是前端降级出来的 `__h1`
        // —— 那是个 `mlc_array` 临时量，于是生成
        // `mlc_op_setidx(y, &v, __h1)`，gcc: incompatible type for argument 3
        //（R886 规模实测：3 个 `op_setidx_*` 编不过）。
        let idx_c = match idx_operand(f, idx) {
            Some(e) => e,
            None => {
                out.push(format!(
                    "{}/* TODO(OP-SETIDX): 下标 {}/{} 不是 i64 标量 */",
                    pad,
                    sanitize_comment(&op.args[0]),
                    sanitize_comment(idx)
                ));
                out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
                return out;
            }
        };
        out.extend(bridge);          // 桥接必须在调用之前
        out.push(format!(
            "{}st = mlc_op_setidx({}, {}, {});", pad, dst, val, idx_c));
    } else if op.args.len() == 2 {
        // 标量变量 -> 1x1 数组的桥（字面量走 const:，变量没有对应 MIR 语句）
        let mut bridge: Vec<String> = Vec::new();
        let mut wraps: Vec<Option<String>> = vec![None, None];
        for (i, a) in op.args.iter().enumerate() {
            // 标量判定的**唯一入口**（见 `is_scalar_name`）：`var_dtype` 只看
            // 声明过的量，而**循环变量**（`for i = 1:n`）是 `int64_t` 局部量、
            // 不在其中。漏掉它就会生成 `mlc_op_add(y, &i, y)` —— `&i` 是
            // `int64_t*`，与 `const mlc_array*` 不兼容（R875 规模实测：
            // 169 个生成文件里 4 个编译失败，`for_loop_m.c` 是其中之一）。
            let is_pi = a == "pi";
            let is_scalar_var = is_scalar_name(f, a);
            // **数字字面量也要有真实对象**（R992）：`op:OP-RANGE:y:1:n` 里的
            // `1` 会被 `arg_ref` 变成 `&_1`，而 `_1` 从未被声明 —— gcc 直接
            // 报 `'_1' undeclared`。`is_scalar_name` 只认"名字"，字面量漏在
            // 这条通道外。判据用 `parse::<f64>()`，不自己写正则。
            let is_number = a.parse::<f64>().is_ok();
            if is_scalar_var || is_number || is_pi {
                let t = format!("__s{}_{}", i, op.src);
                let val = if is_pi { "3.141592653589793".to_string() } else if is_number { a.clone() } else { ident(a) };
                bridge.push(format!(
                    "{}mlc_array {};",
                    pad, t
                ));
                bridge.push(format!(
                    "{}if (mlc_array_init(&{}, MLC_F64, 1, (int64_t[]){{1}}) != MLC_OK) {{ return MLC_ERR; }}",
                    pad, t
                ));
                bridge.push(format!(
                    "{}((double *){}.data)[0] = (double){};",
                    pad, t, val
                ));
                wraps[i] = Some(t);
            }
        }
        out.extend(bridge);
        let a0 = match &wraps[0] {
            Some(t) => format!("&{}", t),
            None => arg0.clone(),
        };
        let arg1 = match &wraps[1] {
            Some(t) => format!("&{}", t),
            None => arg_ref(f, &op.args[1]),
        };
        out.push(format!(
            "{}st = mlc_op_{}({}, {}, {});",
            pad,
            op_c_name(&op.id),
            a0,
            arg1,
            dst
        ));
    } else {
        // **必须带实参列表**：曾经因为只报"参数个数 3"，我猜了一整轮"白名单没生效"，
        // 真正的原因是 `op.args` 不含左值 —— 打印出来一眼可见。
        out.push(format!("{}/* TODO({}): 参数个数 {} 超出本版能力：args=[{}] */",
                         pad, op.id, op.args.len(), op.args.join(", ")));
        out.push(format!("{}return MLC_UNIMPLEMENTED;", pad));
        return out;
    }
    out.push(format!("{}if (st != MLC_OK) {{ return st; }}", pad));
    // 目标侧桥接的收尾：把临时数组的第 0 个元素写回 i64 标量。
    // 返回变量是**指针形参**（`int64_t *y`）时必须解引用 —— 否则 gcc 报
    // `assignment to 'int64_t *' from 'int64_t'`（R958 实测第二跳）。
    if let Some(t) = &out_tmp {
        let target = if out_is_ptr {
            format!("*{}", ret_cname(f, &op.lhs))
        } else {
            lhs.clone()
        };
        out.push(format!(
            "{}{} = (int64_t)((double *){}.data)[0];",
            pad, target, t
        ));
    }
    out
}

fn cmp_c(op: &str) -> &'static str {
    match op {
        "eq" => "==",
        "ne" => "!=",
        "lt" => "<",
        "le" => "<=",
        "gt" => ">",
        _ => ">=",
    }
}

/// 条件 → C 表达式；不合法返回 None（调用方发 TODO）。
/// 条件里的一侧 → C 表达式。
///
/// 允许三种：字面量、i64 标量（含循环变量）、**f64 的 1×1 数组**。
/// 第三种是 `if A(i,2) > y` 这类写法的支撑 —— 数组元素参与比较时
/// 取 `data[0]`（MIR 里没有"标量视图"，在发射层取值是唯一的确定做法）。
fn value_expr(f: &Func, tok: &str) -> Option<String> {
    if is_int_literal(tok) {
        return Some(tok.to_string());
    }
    if f.is_loop_var(tok) {
        return Some(ident(tok));
    }
    match f.var_dtype(tok) {
        Some(dt) if is_scalar_dt(&dt) => Some(ident(tok)),
        Some(_) => {
            // f64 → 可能是 1×1 数组；返回值是指针，入参/局部是值
            let is_ret = f.rets.iter().any(|r| r.name == tok);
            let base = if is_ret {
                format!("{}->data", ret_cname(f, tok))
            } else {
                format!("{}.data", ident(tok))
            };
            Some(format!("((const double *){})[0]", base))
        }
        None => {
            // 临时量（OP-INDEX 的输出等）没有 dtype 记录，但一定是 mlc_array；
            // 未声明的名字则如实放弃，不猜。
            if f.declared().iter().any(|d| d == tok) {
                let is_ret = f.rets.iter().any(|r| r.name == tok);
                let base = if is_ret {
                    format!("{}->data", ret_cname(f, tok))
                } else {
                    format!("{}.data", ident(tok))
                };
                Some(format!("((const double *){})[0]", base))
            } else {
                None
            }
        }
    }
}

/// 热度阈值：≥ 它才加 `__attribute__((hot))`。
///
/// **30 = 语料 heat 分布的 p90**（`tools/heat_analyzer.py --stats` 实测：
/// n=118，p50=1 / p75=4 / **p90=30** / max=501）。也就是说这个属性只给
/// 最热的 10% 函数 —— 不是拍的，是可复算的分位点。
const HOT_THRESHOLD: i64 = 30;

fn cmp_code(op: &str) -> i32 {
    match op {
        "eq" => 0, "ne" => 1, "lt" => 2, "le" => 3, "gt" => 4, _ => 5,
    }
}

fn cmp_inv(op: &str) -> &'static str {
    match op {
        "eq" => "eq", "ne" => "ne", "lt" => "gt", "le" => "ge", "gt" => "lt", _ => "le",
    }
}

/// 条件操作数若是**数组变量**（非标量），返回其 `mlc_array*` C 表达式。
/// R1594/B2：`if (a < 10)` 必须按 MATLAB 语义检查**所有元素**，不能只看 data[0]。
fn cond_array_ref(f: &Func, tok: &str) -> Option<String> {
    if is_int_literal(tok) || tok.parse::<f64>().is_ok() {
        return None;
    }
    if f.is_loop_var(tok) {
        return None;
    }
    if f.var_dtype(tok).map(|d| is_scalar_dt(&d)).unwrap_or(false) {
        return None;
    }
    let known = f.args.iter().any(|a| a.name == tok)
        || f.rets.iter().any(|r| r.name == tok)
        || f.declared().iter().any(|d| d == tok);
    if !known {
        return None;
    }
    // 标量临时量（setb/for 变量）不是 mlc_array：排除 var_dtype 里的 i64
    if f.var_dtype(tok).is_some()
        && !f.var_dtype(tok).map(|d| is_scalar_dt(&d)).unwrap_or(false)
    {
        return Some(arg_ref(f, tok));
    }
    // 无 dtype 记录：const/fill/op 产物是 mlc_array；`set:` 的 i64 标量不在此列
    if f.var_dtype(tok).is_none() {
        return Some(arg_ref(f, tok));
    }
    None
}

fn cond_scalar_double(f: &Func, tok: &str) -> Option<String> {
    if tok.parse::<f64>().is_ok() {
        return Some(format!("((double)({}))", tok));
    }
    value_expr(f, tok).map(|e| format!("((double)({}))", e))
}

fn cond_expr(f: &Func, c: &Cond) -> Option<String> {
    // R1594/B2：数组 vs 标量比较 → mlc_cond_cmp 全元素判定（空数组假）
    let la = cond_array_ref(f, &c.var);
    let ra = cond_array_ref(f, &c.rhs);
    if let (Some(pa), Some(pb)) = (&la, &ra) {
        return Some(format!("mlc_cond_cmp_arr({}, {}, {})", pa, pb,
                            cmp_code(&c.cmp)));
    }
    if let (Some(pa), None) = (&la, &ra) {
        if let Some(k) = cond_scalar_double(f, &c.rhs) {
            return Some(format!("mlc_cond_cmp({}, {}, {})", pa, cmp_code(&c.cmp), k));
        }
    }
    if let (None, Some(pb)) = (&la, &ra) {
        if let Some(k) = cond_scalar_double(f, &c.var) {
            return Some(format!("mlc_cond_cmp({}, {}, {})", pb,
                                cmp_code(cmp_inv(&c.cmp)), k));
        }
    }
    let lhs = value_expr(f, &c.var)?;
    let rhs = value_expr(f, &c.rhs)?;
    Some(format!("{} {} {}", lhs, cmp_c(&c.cmp), rhs))
}

/// 标量右值 → C 表达式。只接受整数字面量与已声明的 i64 标量。
fn scalar_expr(f: &Func, tok: &str) -> Option<String> {
    if tok == "pi" {
        return Some("3.141592653589793".to_string());
    }
    if tok == "nargin" || tok == "nargout" {
        return Some(tok.to_string());
    }
    if tok == "true" {
        return Some("1".to_string());
    }
    if tok == "false" {
        return Some("0".to_string());
    }
    if is_int_literal(tok) {
        return Some(tok.to_string());
    }
    // 循环变量在 C 里就是 int64_t（`for (int64_t i = ...)`）
    if f.is_loop_var(tok) {
        return Some(ident(tok));
    }
    match f.var_dtype(tok) {
        Some(dt) if is_scalar_dt(&dt) => Some(ident(tok)),
        _ => None,
    }
}

/// `setb` 的操作数：优先 i64 标量；否则把 **f64 数组的第 0 个元素**转成 int64。
///
/// 为什么需要：下标几乎总是 f64 参数（`k` / `i` / `j`），而 `setb` 原先只认 i64 变量，
/// 于是 `y = x(k)` 和 `A(i,j)` 都会被判成"操作数不是 i64 标量"而退化成桩。
fn idx_operand(f: &Func, tok: &str) -> Option<String> {
    if let Some(e) = scalar_expr(f, tok) {
        return Some(e);
    }
    let name = ident(tok);
    if f.rets.iter().any(|r| r.name == tok) {
        return Some(format!("(int64_t)((double *){}->data)[0]", ret_cname(f, tok)));
    }
    // `__` 前缀是发射器自己生成的**临时量**（`__s1`/`__n1`/`__v3`…），
    // 它们一定是 `mlc_array` 局部量；`var_dtype` 里查不到，所以要单独认。
    // 少了这条，`ones(length(x),1)` 这种"维度来自尺寸查询"的形态会退化成桩。
    let is_temp = tok.starts_with("__");
    let known = f.args.iter().any(|a| a.name == tok)
        || f.var_dtype(tok).is_some()
        || is_temp
        // R1320：`set:` 出来的局部量（`k = lo`）也是 mlc_array，取 [0] 当索引。
        || f.declared().iter().any(|d| d == tok);
    if known {
        return Some(format!("(int64_t)((double *){}.data)[0]", name));
    }
    None
}

fn c_bin(op: &str) -> &'static str {
    match op {
        "add" => "+",
        "sub" => "-",
        "mul" => "*",
        _ => "/",
    }
}

fn src_comment(src: i64, indent: &str) -> Option<String> {
    if src > 0 {
        Some(format!("{}/* @m2c src:{} */", indent, src))
    } else {
        None
    }
}

/// 递归发射一段语句。返回 (行列表, 是否已终止)。
fn emit_block(f: &Func, stmts: &[Stmt], indent: &str,
              known: &[Func]) -> (Vec<String>, bool) {
    let mut out: Vec<String> = Vec::new();
    let mut terminated = false;
    // 同名 `const:` 出现多次 = 条件性重新赋值，语句位置必须发射（见下）
    let mut const_counts: Vec<(String, usize)> = Vec::new();
    walk_stmts(&f.body, &mut |s| {
        if let Stmt::Const { name, .. } = s {
            if let Some(e) = const_counts.iter_mut().find(|(n, _)| n == name) {
                e.1 += 1;
            } else {
                const_counts.push((name.clone(), 1));
            }
        }
    });
    // R1594/B3：同名 const 多次出现时，顶层**第一条**由函数头初始化（跳过），
    // 之后的顶层重复（如 `y=1; if...return; end; y=2;`）必须在语句位置发射；
    // 早先 top_level 一律跳过，导致 `y=2` 丢失。
    let mut top_const_seen: Vec<String> = Vec::new();
    for s in stmts {
        if terminated {
            break;
        }
        match s {
            Stmt::Mov { dst, value, src } => {
                if let Some(c) = src_comment(*src, indent) { out.push(c); }
                // **块内赋值**：原地发射，绝不提到函数头（F084）。
                // **自赋值是空操作**（`mov:y:y`）：直接不发射。
                // 发射成 `mlc_op_copy(&y,&y)` 会依赖拷贝实现是否处理别名，
                // 那是把正确性押在别人的实现细节上（R1324）。
                if *dst == *value {
                    return (out, terminated);
                }
                let is_ret = f.rets.iter().any(|r| r.name == *dst);
                let access = if is_ret {
                    format!("{}->data", ret_cname(f, dst))
                } else {
                    format!("{}.data", ident(dst))
                };
                if is_int_literal(value) || value.parse::<f64>().is_ok() {
                    out.push(format!("{}((double *){})[0] = {};", indent, access, value));
                } else {
                    let src_access = if f.rets.iter().any(|r| r.name == *value) {
                        format!("{}->data", ret_cname(f, value))
                    } else {
                        format!("{}.data", ident(value))
                    };
                    let _ = src_access;
                    out.push(format!(
                        "{}if (mlc_op_copy(&{}, &{}) != MLC_OK) {{ return MLC_ERR; }}",
                        indent, ident(value), ident(dst)));
                }
            }
            Stmt::Op(op) => {
                let is_ret = f.rets.iter().any(|r| r.name == op.lhs);
                let block = emit_op(f, op, is_ret, indent);
                terminated = block.iter().any(|l| l.trim().starts_with("return "));
                out.extend(block);
            }
            Stmt::For { var, from, to, body, src } => {
                if let Some(c) = src_comment(*src, indent) { out.push(c); }
                let bound = |x: &str| -> Option<String> {
                    if is_int_literal(x) {
                        return Some(x.to_string());
                    }
                    if is_scalar_name(f, x) {
                        return Some(ident(x));
                    }
                    match f.var_dtype(x) {
                        Some(dt) if is_scalar_dt(&dt) => Some(ident(x)),
                        _ => {
                            // 已声明的名字 -> 1x1 数组（`length(F)` 降级后的临时量）
                            // 取值转 int64_t：循环上界只可能是整数语义
                            if f.declared().iter().any(|d| d == x) {
                                let is_ret = f.rets.iter().any(|r| &r.name == x);
                                let base = if is_ret {
                                    format!("{}->data", ret_cname(f, x))
                                } else {
                                    format!("{}.data", ident(x))
                                };
                                Some(format!(
                                    "(int64_t)(((const double *){})[0])",
                                    base
                                ))
                            } else {
                                None
                            }
                        }
                    }
                };
                match (bound(from), bound(to)) {
                    (Some(a), Some(b)) => {
                        let v = ident(var);
                        out.push(format!("{}for (int64_t {} = {}; {} <= {}; ++{}) {{",
                                         indent, v, a, v, b, v));
                        let (inner, t) = emit_block(f, body, &format!("{}    ", indent), known);
                        out.extend(inner);
                        out.push(format!("{}}}", indent));
                        terminated = t;
                    }
                    _ => {
                        out.push(format!("{}/* TODO(for): 循环边界必须是整数字面量或 i64 标量 */",
                                         indent));
                        out.push(format!("{}return MLC_UNIMPLEMENTED;", indent));
                        terminated = true;
                    }
                }
            }
            // const / fill 的值在函数开头就填好了；但**同名多次 const** 是
            // 条件性重新赋值（`if ... y = 1; end`），语句位置必须真的发射，
            // 否则那一支等于没执行（R547 用手写 MIR 隔离证明过）。
            Stmt::Const { name, value, src } => {
                let top_level = std::ptr::eq(stmts, &f.body[..]);
                let total = const_counts.iter()
                    .find(|(n, _)| n == name).map(|(_, c)| *c).unwrap_or(1);
                let emit_it = if top_level && total > 1 {
                    if top_const_seen.iter().any(|n| n == name) {
                        true
                    } else {
                        top_const_seen.push(name.clone());
                        false
                    }
                } else {
                    !top_level && total > 1
                };
                if emit_it {
                    if let Some(c) = src_comment(*src, indent) { out.push(c); }
                    let bound = bind_target(f, name);
                    let ptr = bound.as_ref().map(|(_, p)| *p).unwrap_or(false);
                    let nm = bound
                        .as_ref()
                        .map(|(t, _)| t.clone())
                        .unwrap_or_else(|| ident(name));
                    if ptr {
                        out.push(format!("{}((double *){}->data)[0] = {};",
                                         indent, nm, value));
                    } else {
                        out.push(format!("{}((double *){}.data)[0] = {};",
                                         indent, nm, value));
                    }
                }
            }
            Stmt::Fill { .. } => {}
            Stmt::Set { lhs, value, src } => {
                if let Some(c) = src_comment(*src, indent) { out.push(c); }
                // 形参/返回值都是 mlc_array（或指针），永远不是 i64 标量 ——
                // 否则会生成 `df = latest_df;`（int64_t -> mlc_array*）
                let is_param = f.args.iter().any(|a| &a.name == lhs)
                    || f.rets.iter().any(|r| &r.name == lhs);
                let ok_lhs = !is_param
                    && (f
                        .var_dtype(lhs)
                        .map(|d| is_scalar_dt(&d))
                        .unwrap_or(false)
                        || f.locals.iter().any(|v| &v.name == lhs));
                match (ok_lhs, scalar_expr(f, value)) {
                    (true, Some(v)) => {
                        out.push(format!("{}{} = {};", indent, ident(lhs), v))
                    }
                    // R1593：数组左值 = i64 标量（`y = i` / `b = i`）——
                    // 早先落到 OP-COPY(&i, dst)，gcc 报 int64_t* 与 mlc_array* 不兼容。
                    // 用 OP-SCALAR 同款 mlc_op_scalar 包成 1×1 f64 数组再写。
                    (false, Some(v))
                        if f.rets.iter().any(|r| &r.name == lhs)
                            || f.args.iter().any(|a| &a.name == lhs)
                            || f.declared().iter().any(|d| d == lhs) =>
                    {
                        let dst = if f.rets.iter().any(|r| &r.name == lhs) {
                            ident(lhs)
                        } else {
                            format!("&{}", ident(lhs))
                        };
                        out.push(format!(
                            "{}st = mlc_op_scalar((int64_t)({}), {});",
                            indent, v, dst
                        ));
                        out.push(format!(
                            "{}if (st != MLC_OK) {{ return st; }}", indent
                        ));
                    }
                    _ => {
                        // `y = A`（A 是**数组**）：整体拷贝。
                        // 此前一律落进下面的 TODO —— 而这属于最基础的操作之一。
                        let rhs_is_array = f.args.iter().any(|a| &a.name == value)
                            || f.rets.iter().any(|r| &r.name == value)
                            || f.var_shape(value).is_some()
                            // **上一跳的产出**（R913）：`p = clip(x, 0, 3); y = p;`
                            // 里 `p` 由前一条 `call` 产出，既不是形参也不是返回值，
                            // 而 `var_shape` 对 `call` 的 lhs 返回 None —— 三条都不认，
                            // 于是整条 `y = p` 落 TODO(set)（kern 实测：
                            // `saturate` 因此残缺）。`declared()` 收的正是这类名字。
                            || f.declared().iter().any(|d| d == value);
                        if rhs_is_array {
                            let dst = if f.rets.iter().any(|r| &r.name == lhs) {
                                ident(lhs)
                            } else {
                                format!("&{}", ident(lhs))
                            };
                            // 返回值形参在 C 里是 mlc_array*，拷贝源应直接传指针；
                            // 再取地址会成 mlc_array**（using_hg2 的 tf_cached=tf 实测）。
                            let src = if f.rets.iter().any(|r| &r.name == value) {
                                ident(value)
                            } else {
                                format!("&{}", ident(value))
                            };
                            out.push(format!("{}st = mlc_op_copy({}, {});",
                                             indent, src, dst));
                            out.push(format!("{}if (st != MLC_OK) {{ return st; }}",
                                             indent));
                        } else {
                            out.push(format!(
                                "{}/* TODO(set): {} = {} 不是合法的标量赋值 */",
                                indent,
                                sanitize_comment(lhs),
                                sanitize_comment(value)
                            ));
                            out.push(format!("{}return MLC_UNIMPLEMENTED;", indent));
                            terminated = true;
                        }
                    }
                }
            }
            Stmt::Fail { src } => {
                if let Some(c) = src_comment(*src, indent) { out.push(c); }
                // `error(...)`：置错误码后跳到清理段 —— 与 return 共用落点
                out.push(format!("{}st = MLC_ERR;", indent));
                out.push(format!("{}goto m2c_cleanup;", indent));
                terminated = true;
            }
            Stmt::Return { src } => {
                if let Some(c) = src_comment(*src, indent) { out.push(c); }
                // 提前退出：跳到函数尾的清理段（那里释放临时量并 return st）
                out.push(format!("{}goto m2c_cleanup;", indent));
                terminated = true;
            }
            Stmt::Break { src } => {
                if let Some(c) = src_comment(*src, indent) { out.push(c); }
                out.push(format!("{}break;", indent));
            }
            Stmt::Continue { src } => {
                if let Some(c) = src_comment(*src, indent) { out.push(c); }
                out.push(format!("{}continue;", indent));
            }
            Stmt::SetBin { lhs, op, a, b, src } => {
                if let Some(c) = src_comment(*src, indent) { out.push(c); }
                // 左值可能是 **i64 标量**（`var:x:i64`），也可能是 `set:` 出来的
                // **mlc_array 局部量**（moving_avg 的 `k`）。后者要写到第 0 个元素上，
                // 否则 `k = (int64_t)... + 1` 会撞 C 的类型检查（R1320 实测）。
                let lhs_c = if is_scalar_dt(&f.var_dtype(lhs).unwrap_or_default()) {
                    ident(lhs)
                } else if f.declared().iter().any(|d| d == lhs) {
                    format!("((double *){}.data)[0]", ident(lhs))
                } else {
                    ident(lhs)
                };
                match (idx_operand(f, a), idx_operand(f, b)) {
                    (Some(x), Some(y)) => out.push(format!(
                        "{}{} = {} {} {};",
                        indent,
                        lhs_c,
                        x,
                        c_bin(op),
                        y
                    )),
                    _ => {
                        out.push(format!(
                            "{}/* TODO(setb): {} 的操作数不是 i64 标量 */",
                            indent,
                            sanitize_comment(lhs)
                        ));
                        out.push(format!("{}return MLC_UNIMPLEMENTED;", indent));
                        terminated = true;
                    }
                }
            }
            Stmt::Call { lhs, func, args, src } => {
                if let Some(c) = src_comment(*src, indent) { out.push(c); }
                // 只调用**同文件内**的生成函数，并且要**签名对得上**：
                // 名字存在但参数个数/类型不符，是比"名字不存在"更隐蔽的错 ——
                // C 编译器会替你挡一部分，但 mlc_array 与 int64_t 的混用它也可能只是警告。
                let callee = known.iter().find(|k| k.name == *func);
                let mut sig_err: Option<String> = None;
                if let Some(c) = callee {
                    if c.args.len() != args.len() {
                        sig_err = Some(format!(
                            "参数个数不符：{} 要 {} 个，实际 {} 个",
                            func, c.args.len(), args.len()));
                    } else if c.rets.len() != 1 {
                        sig_err = Some(format!(
                            "{} 有 {} 个返回值（本版只支持单返回）",
                            func, c.rets.len()));
                    } else {
                        for (actual, formal) in args.iter().zip(c.args.iter()) {
                            // **字面量实参**没有 dtype：只有当形参是标量时才算"对得上"。
                            // 不加这一条，`scale(x, 2)` 会在签名检查处就被判不符，
                            // 再往下走永远发 `TODO(call)`（R767 实测）。
                            let a_scalar = match f.var_dtype(actual) {
                                Some(d) => is_scalar_dt(&d),
                                None => is_num_literal(actual) && is_scalar_dt(&formal.dtype),
                            };
                            if a_scalar != is_scalar_dt(&formal.dtype) {
                                sig_err = Some(format!(
                                    "参数类型不符：{} 形参 {} 是 {}，实参 {} 是 {}",
                                    func, formal.name, formal.dtype, actual,
                                    f.var_dtype(actual).unwrap_or_default()));
                                break;
                            }
                        }
                    }
                }
                let known_names = callee.is_some() && sig_err.is_none();
                let mut call_args: Vec<String> = Vec::new();
                let mut ok = known_names;
                // **拒绝的具体理由**（R912）。此前字面量配数组形参时只把
                // `ok` 置 false、不留原因，于是外层一律报
                // 「X 不是本文件里已生成的函数」—— 而 X 明明就在同一份 MIR 里。
                // 实测（kern 工程）：`moving_avg(x, 2)` 的 2 配的是**数组形参**，
                // 消息却把人引去查"函数为什么找不到"。
                let mut skip_why: Option<String> = None;
                // 实参落临时量的前置语句 / 调用后的清理（R913）
                let mut prelude: Vec<String> = Vec::new();
                let mut cleanup: Vec<String> = Vec::new();
                // 形参一律**按值**（`mlc_array x` / `int64_t i`），
                // 所以实参直接写名字；只有"输出参数"才取地址。
                for (argi, a) in args.iter().enumerate() {
                    match f.var_dtype(a) {
                        // 形参按值传：返回值是指针，要解引用；其余直接写名字
                        Some(dt) if !is_scalar_dt(&dt)
                            && f.rets.iter().any(|r| &r.name == a) =>
                        {
                            call_args.push(format!("*{}", ret_cname(f, a)))
                        }
                        Some(_) => call_args.push(ident(a)),
                        None => {
                            // **字面量实参**：形参是标量就直接写出来（`scale(x, 2)`）。
                            // 形参是数组时仍需先落临时量 —— 那是另一种形态，暂不支持，
                            // 保持 `TODO(call)`，不猜。
                            let formal_scalar = callee
                                .and_then(|c| c.args.get(argi))
                                .map(|p| is_scalar_dt(&p.dtype))
                                .unwrap_or(false);
                            if formal_scalar && is_num_literal(a) {
                                call_args.push(a.clone());
                            } else if is_num_literal(a) {
                                // 字面量配数组形参：**落一个 1×1 临时量**再传（R913）。
                                //
                                // 这是 kern 工程里最常见的一种写法：`moving_avg(x, 2)`、
                                // `clip(a, 0, 4)` —— 窗口长度/上下界在 MATLAB 里就是标量，
                                // 而转换后形参是 `mlc_array`（按值传），必须有个真实对象。
                                // 此前直接 `ok=false` 报 TODO，于是 `pipeline`/`saturate`
                                // 两个函数整段残缺（实测 6/10 里的 2 个）。
                                let tn = format!("__c{}_{}", ident(lhs), argi + 1);
                                prelude.push(format!("{}mlc_array {} = {{0}};", indent, tn));
                                prelude.push(format!(
                                    "{}if (mlc_array_init(&{}, MLC_F64, 1, (int64_t[]){{1}}) != MLC_OK) {{ return MLC_ERR; }}",
                                    indent, tn));
                                prelude.push(format!(
                                    "{}((double *){}.data)[0] = (double)({});",
                                    indent, tn, a));
                                call_args.push(tn.clone());
                                cleanup.push(format!("{}mlc_array_free(&{});", indent, tn));
                            } else if let Some(codes) = char_literal_codes(a) {
                                // 字符字面量：f64-only C 切片物化为 1×n ASCII 码 mlc_array。
                                if formal_scalar {
                                    call_args.push(codes.first().copied().unwrap_or(0.0).to_string());
                                } else {
                                    let tn = format!("__ch{}_{}_{}_{}", ident(func), ident(lhs), argi + 1, src);
                                    prelude.push(format!("{}mlc_array {} = {{0}};", indent, tn));
                                    if codes.is_empty() {
                                        prelude.push(format!("{}if (mlc_array_init(&{}, MLC_F64, 1, (int64_t[]){{0}}) != MLC_OK) {{ return MLC_ERR; }}", indent, tn));
                                    } else {
                                        prelude.push(format!("{}if (mlc_array_init(&{}, MLC_F64, 2, (int64_t[]){{1,{}}}) != MLC_OK) {{ return MLC_ERR; }}", indent, tn, codes.len()));
                                        for (k, code) in codes.iter().enumerate() {
                                            prelude.push(format!("{}((double *){}.data)[{}] = {:.1};", indent, tn, k, code));
                                        }
                                    }
                                    call_args.push(tn.clone());
                                    cleanup.push(format!("{}mlc_array_free(&{});", indent, tn));
                                }
                            } else if is_scalar_name(f, a) {
                                // i64 标量（含循环变量）传给数组形参：桥接成 1×1 mlc_array。
                                let tn = format!("__c{}_{}", ident(lhs), argi + 1);
                                prelude.push(format!("{}mlc_array {} = {{0}};", indent, tn));
                                prelude.push(format!(
                                    "{}if (mlc_array_init(&{}, MLC_F64, 1, (int64_t[]){{1}}) != MLC_OK) {{ return MLC_ERR; }}",
                                    indent, tn));
                                prelude.push(format!(
                                    "{}((double *){}.data)[0] = (double)({});",
                                    indent, tn, ident(a)));
                                call_args.push(tn.clone());
                                cleanup.push(format!("{}mlc_array_free(&{});", indent, tn));
                            } else if f.declared().iter().any(|d| d == a) {
                                // **上一跳的产出**（`t = scale(a,2); y = addc(t,1);`）：
                                // `t` 不是形参也没有 `var:` 声明，但它由前一条 `call`/`op`
                                // 产出，是数组。不认它，跨目录链路会在第二个调用点断掉
                                // （R805 实测：`scale` 通了、`addc` 却 TODO(call)）。
                                call_args.push(ident(a));
                            } else {
                                ok = false;
                                call_args.push(ident(a));
                            }
                        }
                    }
                }
                let is_ret = f.rets.iter().any(|r| &r.name == lhs);
                call_args.push(if is_ret {
                    ident(lhs)
                } else {
                    format!("&{}", ident(lhs))
                });
                if !ok {
                    ok = false;
                }
                if ok {
                    out.extend(prelude);          // 实参临时量先建好
                    out.push(format!(
                        "{}st = m2c_{}({});",
                        indent,
                        ident(func),
                        call_args.join(", ")
                    ));
                    out.extend(cleanup);          // 调用完立刻释放（早于出错返回）
                    out.push(format!("{}if (st != MLC_OK) {{ return st; }}", indent));
                } else {
                    let why = match sig_err {
                        Some(e) => format!("TODO(call): {}", e),
                        // 有具体理由就用它 —— 否则「不是本文件里已生成的函数」
                        // 会把"实参形态不对"误报成"函数不存在"（R912）
                        None => match skip_why {
                            Some(w) => format!("TODO(call): {}", w),
                            None => format!("TODO(call): {} 不是本文件里已生成的函数",
                                            func),
                        },
                    };
                    out.push(format!("{}{}*/", indent, format!("/* {} ", why)));
                    out.push(format!("{}return MLC_UNIMPLEMENTED;", indent));
                    terminated = true;
                }
            }
            Stmt::Call2 { lhs, func, args, src } => {
                if let Some(c) = src_comment(*src, indent) { out.push(c); }
                let callee = known.iter().find(|k| k.name == *func);
                let sig_ok = match callee {
                    Some(c) => c.rets.len() == lhs.len() && c.args.len() == args.len(),
                    None => false,
                };
                if sig_ok {
                    let mut call_args: Vec<String> = Vec::new();
                    let mut prelude: Vec<String> = Vec::new();
                    let mut cleanup: Vec<String> = Vec::new();
                    let mut args_ok = true;
                    let mut bad_arg: Option<String> = None;
                    for (ai, a) in args.iter().enumerate() {
                        let formal_scalar = callee.and_then(|c| c.args.get(ai))
                            .map(|p| is_scalar_dt(&p.dtype)).unwrap_or(false);
                        let lit = is_num_literal(a);
                        let bool_lit = a == "true" || a == "false";
                        let scalar_var = is_scalar_name(f, a);
                        if lit || bool_lit {
                            let val = if a == "true" { "1.0" } else if a == "false" { "0.0" } else { a.as_str() };
                            if formal_scalar {
                                call_args.push(if a == "true" { "1".to_string() } else if a == "false" { "0".to_string() } else { a.clone() });
                            } else {
                                let tn = format!("__c2{}_{}_{}", ident(func), ident(lhs.get(0).map(|x| x.as_str()).unwrap_or("x")), ai);
                                prelude.push(format!("{}mlc_array {} = {{0}};", indent, tn));
                                prelude.push(format!("{}if (mlc_array_init(&{}, MLC_F64, 1, (int64_t[]){{1}}) != MLC_OK) {{ return MLC_ERR; }}", indent, tn));
                                prelude.push(format!("{}((double *){}.data)[0] = (double)({});", indent, tn, val));
                                call_args.push(tn.clone());
                                cleanup.push(format!("{}mlc_array_free(&{});", indent, tn));
                            }
                        } else if let Some(codes) = char_literal_codes(a) {
                            if formal_scalar {
                                call_args.push(codes.first().copied().unwrap_or(0.0).to_string());
                            } else {
                                let tn = format!("__ch{}_{}_{}_{}", ident(func), ident(lhs.get(0).map(|x| x.as_str()).unwrap_or("x")), ai + 1, src);
                                prelude.push(format!("{}mlc_array {} = {{0}};", indent, tn));
                                if codes.is_empty() {
                                    prelude.push(format!("{}if (mlc_array_init(&{}, MLC_F64, 1, (int64_t[]){{0}}) != MLC_OK) {{ return MLC_ERR; }}", indent, tn));
                                } else {
                                    prelude.push(format!("{}if (mlc_array_init(&{}, MLC_F64, 2, (int64_t[]){{1,{}}}) != MLC_OK) {{ return MLC_ERR; }}", indent, tn, codes.len()));
                                    for (k, code) in codes.iter().enumerate() {
                                        prelude.push(format!("{}((double *){}.data)[{}] = {:.1};", indent, tn, k, code));
                                    }
                                }
                                call_args.push(tn.clone());
                                cleanup.push(format!("{}mlc_array_free(&{});", indent, tn));
                            }
                        } else if scalar_var {
                            if formal_scalar {
                                call_args.push(ident(a));
                            } else {
                                let tn = format!("__c2{}_{}_{}", ident(func), ident(lhs.get(0).map(|x| x.as_str()).unwrap_or("x")), ai);
                                prelude.push(format!("{}mlc_array {} = {{0}};", indent, tn));
                                prelude.push(format!("{}if (mlc_array_init(&{}, MLC_F64, 1, (int64_t[]){{1}}) != MLC_OK) {{ return MLC_ERR; }}", indent, tn));
                                prelude.push(format!("{}((double *){}.data)[0] = (double)({});", indent, tn, ident(a)));
                                call_args.push(tn.clone());
                                cleanup.push(format!("{}mlc_array_free(&{});", indent, tn));
                            }
                        } else if !a.is_empty() && a.chars().all(|c| c.is_ascii_alphanumeric() || c == '_')
                            && !a.as_bytes()[0].is_ascii_digit() {
                            match f.var_dtype(a) {
                                Some(dt) if !is_scalar_dt(&dt)
                                    && f.rets.iter().any(|r| &r.name == a) =>
                                {
                                    call_args.push(format!("*{}", ret_cname(f, a)))
                                }
                                _ => call_args.push(ident(a)),
                            }
                        } else {
                            args_ok = false;
                            bad_arg = Some(a.clone());
                            break;
                        }
                    }
                    if args_ok {
                        for name in lhs {
                            let is_ret = f.rets.iter().any(|r| &r.name == name);
                            call_args.push(if is_ret {
                                ident(name)
                            } else {
                                format!("&{}", ident(name))
                            });
                        }
                        out.extend(prelude);
                        out.push(format!(
                            "{}st = m2c_{}({});",
                            indent,
                            ident(func),
                            call_args.join(", ")
                        ));
                        out.extend(cleanup);
                        out.push(format!("{}if (st != MLC_OK) {{ return st; }}", indent));
                    } else {
                        out.push(format!(
                            "{}/* TODO(call2): 实参的不支持形态 {}（字符/字符串/复杂表达式需真实对象） */",
                            indent, sanitize_comment(bad_arg.as_deref().unwrap_or(""))
                        ));
                        out.push(format!("{}return MLC_UNIMPLEMENTED;", indent));
                        terminated = true;
                    }
                } else {
                    out.push(format!(
                        "{}/* TODO(call2): {} 的返回值个数与本处左值个数不符，或不是本文件里的函数 */",
                        indent, func
                    ));
                    out.push(format!("{}return MLC_UNIMPLEMENTED;", indent));
                    terminated = true;
                }
            }
            Stmt::While { cond, body, src } => {
                if let Some(c) = src_comment(*src, indent) { out.push(c); }
                match cond_expr(f, cond) {
                Some(expr) => {
                    // 迭代上限：条件永不改变时（本版 while 支持很薄）不会把机器拖死
                    out.push(format!("{}{{", indent));
                    out.push(format!("{}    int64_t __m2c_iter = 0;", indent));
                    out.push(format!("{}    while ({}) {{", indent, expr));
                    out.push(format!(
                        "{}        if (++__m2c_iter > 1000000LL) {{ return MLC_ERR; }}",
                        indent));
                    let (inner, t) = emit_block(f, body, &format!("{}        ", indent), known);
                    out.extend(inner);
                    out.push(format!("{}    }}", indent));
                    out.push(format!("{}}}", indent));
                    terminated = t;
                }
                None => {
                    out.push(format!("{}/* TODO(while): 条件只支持标量与整数/标量比较 */",
                                     indent));
                    out.push(format!("{}return MLC_UNIMPLEMENTED;", indent));
                    terminated = true;
                }
                }
            },
            Stmt::If { cond, then_body, else_body, src } => {
                if let Some(c) = src_comment(*src, indent) { out.push(c); }
                match cond_expr(f, cond) {
                Some(expr) => {
                    out.push(format!("{}if ({}) {{", indent, expr));
                    let (a, t1) = emit_block(f, then_body, &format!("{}    ", indent), known);
                    out.extend(a);
                    if !else_body.is_empty() {
                        out.push(format!("{}}} else {{", indent));
                        let (b, t2) = emit_block(f, else_body, &format!("{}    ", indent), known);
                        out.extend(b);
                        terminated = t1 && t2;
                    } else {
                        // R1594/B3：无 else 的 if 里 `return` 只在条件为真时发生；
                        // 条件为假时 if 之后的语句仍可达，不能把外层标记 terminated
                        //（早先 `y=1; if(a>0) return; end; y=2;` 的 y=2 被整块丢弃）。
                        terminated = false;
                    }
                    out.push(format!("{}}}", indent));
                }
                None => {
                    out.push(format!("{}/* TODO(if): 条件只支持标量与整数/标量比较 */",
                                     indent));
                    out.push(format!("{}return MLC_UNIMPLEMENTED;", indent));
                    terminated = true;
                }
                }
            },
        }
    }
    (out, terminated)
}

/// 一个函数的 C 定义（支持多返回值与嵌套块）。
pub fn emit_func(f: &Func, known: &[Func]) -> Result<String, String> {
    SHAPE_MEMO.with(|m| m.borrow_mut().clear());
    if let Some(reason) = &f.reject {
        // 签名本身无法用 C 表达（varargin/varargout 是 cell、个数可变）。
        // 按 f64 硬套是**静默变义** —— 宁可只给桩，并写清原因。
        let mut out: Vec<String> = Vec::new();
        out.push(format!("/* 由 m2c 从 MIR 生成 —— 来源函数：{} */", f.name));
        out.push(proto(f).replace(';', " {"));
        out.push(format!("    /* TODO(reject): {} 无法用固定签名表达 */", reason));
        // R1594/P1-4：拒收桩也必须在 -Werror=unused-parameter 下零警告
        for r in &f.rets {
            out.push(format!("    (void){};", ret_cname(f, &r.name)));
        }
        for a in &f.args {
            out.push(format!("    (void){};", ident(&a.name)));
        }
        out.push("    return MLC_UNIMPLEMENTED;".to_string());
        out.push("}".to_string());
        return Ok(out.join("\n"));
    }
    // 无返回值（"过程"）走正常路径：没有 ret 就没有输出参数，
    // 末尾统一 `return MLC_OK;`。此前一律给桩，等于放弃 10 个只差这一条的函数。

    let mut out: Vec<String> = Vec::new();
    out.push(format!("/* 由 m2c 从 MIR 生成 —— 勿手改；来源函数：{} */", f.name));
    // 透传注释（热点标签等）：MIR 里写了什么，C 里就能看到什么。
    for n in &f.notes {
        out.push(format!("/* @m2c {} */", n));
    }
    // 未映射语句**始终**列在函数头：否则返回值一旦走 dynshape，
    // 这些注释就会消失，桩函数看起来像"只差一条形状"，掩盖真实原因。
    for u in &f.unmapped {
        out.push(format!("/* unmapped: {} */", sanitize_comment(u)));
    }
    if !f.source_hash.is_empty() {
        out.push(format!("/* @m2c source_sha256:{} */", f.source_hash));
    }
    // **形状元数据**：C 的语言签名表达不了 `arg:A:f64:3,2` 里的 `3,2`，
    // 而这正是反推（`translate/cmir.py`）唯一缺的那条信息 —— 缺了它，
    // 反推产物在 VM 里会用默认值填充形参，数值静默变形（R793 实测：
    // `colmean` 从 `1 3 5` 变成 `1 2 3`）。写成注释：不改 ABI，编译器无感。
    for a in &f.args {
        if is_scalar_dt(&a.dtype) || a.shape.is_empty() {
            continue;
        }
        let dims: Vec<String> = a.shape.iter().map(|d| d.to_string()).collect();
        out.push(format!("/* @m2c arg-shape {} {} */", ident(&a.name),
                         dims.join(",")));
    }
    for r in &f.rets {
        if is_scalar_dt(&r.dtype) || r.shape.is_empty() {
            continue;
        }
        let dims: Vec<String> = r.shape.iter().map(|d| d.to_string()).collect();
        out.push(format!("/* @m2c ret-shape {} {} */", ret_cname(f, &r.name),
                         dims.join(",")));
    }
    // **热度 → 调度提示**（R1324）：`# @m2c hotspot: true, heat_score: N`
    // 里的 N ≥ 30 时，给函数加 `__attribute__((hot))`，让 gcc 把它当热路径
    // （更激进的优化 + 放到 .text.hot 段）。标签只是注释时，热度就白算了。
    // 阈值也来自标签（`hot_threshold: N`，由 heat_analyzer 按语料 p90 注入）——
    // 没有就退回常量。这样"阈值随语料漂移"不需要改编译器（R1332）。
    let thr = f.notes
        .iter()
        .find_map(|n| {
            n.split("hot_threshold:").nth(1)
                .and_then(|t| t.trim_start().split(|c: char| !c.is_ascii_digit()).next())
                .and_then(|t| t.trim().parse::<i64>().ok())
        })
        .unwrap_or(HOT_THRESHOLD);
    let hot = f.notes.iter().find_map(|n| {
        n.split("heat_score:").nth(1)
            // ⚠ 先 `trim_start`：` 95, kind: ...` 直接 split 会先得到空串
            .and_then(|t| t.trim_start().split(|c: char| !c.is_ascii_digit()).next())
            .and_then(|t| t.trim().parse::<i64>().ok())
    });
    let attr = match hot {
        Some(h) if h >= thr => "__attribute__((hot)) ",
        _ => "",
    };
    out.push(format!("{}{}", attr, proto(f).replace(';', " {")));
    out.push("    mlc_status st = MLC_OK;".to_string());
    out.push("    (void)st;".to_string());
    out.push(format!("    int64_t nargin = {};", f.args.len()));
    out.push(format!("    int64_t nargout = {};", f.rets.len()));

    for ret in &f.rets {
        if is_scalar_dt(&ret.dtype) {
            continue;
        }
        let name = ret_cname(f, &ret.name);
        if ret_is_dynamic(f, &ret.name, known) {
            // A) alloc 型（OP-MASK/OP-FIND）：算子里 malloc，**不要**预初始化
            let alloc_style = {
                let mut hit = false;
                walk_stmts(&f.body, &mut |st| {
                    if let Stmt::Op(op) = st {
                        if op.lhs == ret.name && op_is_dynamic(&op.id) {
                            hit = true;
                        }
                    }
                });
                hit
            };
            if alloc_style {
                continue;
            }
            // B) 四则运算型：先置成**空数组**，算子再按广播结论就地分配
            out.push(format!(
                "    if (mlc_array_init({}, MLC_F64, 1, (int64_t[]){{0}}) != MLC_OK) {{ return MLC_ERR; }}",
                name
            ));
            continue;
        }
        // 形状来源：先看"哪条语句写了它"，否则用 ret 上声明的形状。
        // （`call:` 写出的返回值没有单条算子可查，但它有声明。）
        // 形状谎言检测：声明与推断都在时，必须一致。
        // 不一致说明"人写的注解"和"代码真实行为"已经分叉 —— 那是最难查的一类错。
        if let (Some(inferred), Some(declared)) =
            (out_shape_for(f, &ret.name, known), f.var_shape(&ret.name))
        {
            if inferred != declared {
                out.push(format!(
                    "    /* WARN(shape): {} 声明 {:?} 与推断 {:?} 不一致，按推断执行 */",
                    ret.name, declared, inferred));
                eprintln!(
                    "warn: {} 的 {} 声明形状 {:?} 与推断 {:?} 不一致",
                    f.name, ret.name, declared, inferred);
            }
        }
        // **推断优先，声明兜底** —— 这个顺序不要轻易反过来。
        //
        // R895 试过「声明优先」（理由：注解是用户契约，不该被一个得出 3 的推断
        // 覆盖掉 `% @m2c shape y 6`）。实测代价：C 侧 error 从 **4 涨到 47** ——
        // 因为绝大多数算子的声明本来就是按 n 写的近似值（ANY/ALL/COL/FLATTEN
        // 的结果其实是标量或另一形状），推断才是对的那个。
        //
        // 所以真正该修的是 **HCAT 的推断本身**（它会给出 3 而不是 6），
        // 而不是把两者的优先级整体调换。
        let shape = match out_shape_for(f, &ret.name, known)
            .or_else(|| f.var_shape(&ret.name))
        {
            Some(sh) => sh,
            None => {
                // 只有**四则运算**实现了"空输出 -> 按广播结论就地分配"，
                // 所以只对它们启用运行时定形状；其余仍如实放弃（不放大风险）。
                let dyn_ok = {
                    let mut ok = false;
                    walk_stmts(&f.body, &mut |st| {
                        if let Stmt::Op(op) = st {
                            if op.lhs == ret.name
                                && matches!(
                                    op.id.as_str(),
                                    "OP-ADD"
                                        | "OP-SUB"
                                        | "OP-MUL"
                                        | "OP-DIV"
                                        | "OP-POW"
                            | "OP-GT" | "OP-GE" | "OP-LT" | "OP-LE" | "OP-EQ" | "OP-NE" | "OP-AND" | "OP-OR"
                                        | "OP-SUM"
                                        | "OP-MAX"
                                        | "OP-MIN"
                                        | "OP-MEAN"
                                        | "OP-TRANSPOSE"
                                        | "OP-COLRANGE"
                                )
                            {
                                ok = true;
                            }
                        }
                    });
                    ok
                };
                if dyn_ok {
                    out.push(format!(
                        "    /* @m2c dynshape: {} 形状未标注，置空后由算子分配 */",
                        ret.name
                    ));
                    vec![0]
                } else {
                    for u in &f.unmapped {
                        out.push(format!(
                            "    /* TODO(unmapped): {} */",
                            sanitize_comment(u)
                        ));
                    }
                    out.push(format!(
                        "    /* TODO(ret): 推断不出 {} 的形状（需要形状标注）*/",
                        ret.name
                    ));
                    out.push("    return MLC_UNIMPLEMENTED;".to_string());
                    out.push("}".to_string());
                    return Ok(out.join("\n"));
                }
            }
        };
        match init_call(&name, &ret.dtype, &shape, true) {
            Some(l) => out.push(l),
            None => {
                out.push(format!("    /* TODO(ret): 不支持的 dtype {} */", ret.dtype));
                out.push("    return MLC_UNIMPLEMENTED;".to_string());
                out.push("}".to_string());
                return Ok(out.join("\n"));
            }
        }
    }

    // 同名入参+返回值（`function [out,idx]=f(idx)`）：返回值 C 名是 `idx_out`。
    // 先把入参拷进返回值形参，后续对名字的读写都落在 `idx_out` 上，语义等价
    // 于“以入参初值开始更新并返回”，否则读到的会是未初始化的空数组。
    for ret in &f.rets {
        if is_scalar_dt(&ret.dtype) {
            continue;
        }
        if f.args.iter().any(|a| a.name == ret.name && !is_scalar_dt(&a.dtype)) {
            out.push(format!(
                "    if (mlc_op_copy(&{}, {}) != MLC_OK) {{ return MLC_ERR; }}",
                ident(&ret.name),
                ret_cname(f, &ret.name)
            ));
        }
    }

    // 局部临时：所有"既不是参数也不是返回值"的算子输出
    let mut need_free: Vec<String> = Vec::new();
    let mut temps: Vec<(String, Option<Vec<i64>>, bool)> = Vec::new();
    // 立即数也要有实体：算子签名只认 mlc_array
    let mut consts: Vec<(String, String, i64)> = Vec::new();
    // 多维常量：(名字, 形状, 值, 源行)
    let mut fills: Vec<(String, Vec<i64>, String, i64)> = Vec::new();
    // `set:` 目标里"需要声明但不需要初始化"的数组名（R925，见下方 Set 分支）
    let mut set_arrays: Vec<String> = Vec::new();
    walk_stmts(&f.body, &mut |s| match s {
        Stmt::Const { name, value, src } => {
            let n = ident(name);
            if !consts.iter().any(|(x, _, _)| x == &n) {
                consts.push((n, value.clone(), *src));
            }
        }
        Stmt::Fill { name, dims, value, src } => {
            let n = ident(name);
            if !fills.iter().any(|(x, _, _, _)| x == &n) {
                fills.push((n, dims.clone(), value.clone(), *src));
            }
        }
        // **`k = lo` 这类"整份拷贝"的目标要声明**（R925）。
        //
        // `lo` 由前一条 `op:` 产出（既不是形参、不是返回值、也没 `var:` 行），
        // 于是 `set:k:lo` 的 lhs `k` **三处判定都不认** —— 既不当标量（没有 dtype），
        // 也没被声明成数组，而 R913 又让它可以走整体拷贝，结果生成
        // `mlc_op_copy(&lo, &k)` 而 `k` 从未声明：
        // `moving_avg_m.c:45: 'k' undeclared`（kern 工程实测，8/10 里的那 1 个）。
        //
        // 这里只**声明不初始化**：拷贝算子自己会按源数组的尺寸分配。
        // （把它放进 `temps` 不行 —— 那条路无条件 init 成 1 元素，尺寸会不对。）
        Stmt::Set { lhs, value, .. } => {
            let n = ident(lhs);
            let v = ident(value);
            let rhs_is_array = f.args.iter().any(|a| ident(&a.name) == v)
                || f.rets.iter().any(|r| ident(&r.name) == v)
                || consts.iter().any(|(x, _, _)| x == &v)
                || fills.iter().any(|(x, _, _, _)| x == &v)
                || temps.iter().any(|(x, _, _)| x == &v);
            let known = f.args.iter().any(|a| ident(&a.name) == n)
                || f.rets.iter().any(|r| ident(&r.name) == n)
                || f.locals.iter().any(|l| ident(&l.name) == n)
                || consts.iter().any(|(x, _, _)| x == &n)
                || fills.iter().any(|(x, _, _, _)| x == &n)
                || temps.iter().any(|(x, _, _)| x == &n);
            if rhs_is_array && !known && !set_arrays.contains(&n) {
                set_arrays.push(n);
            }
        }
        _ => {}
    });
    walk_stmts(&f.body, &mut |s| {
        // **算子的输出**和**函数调用的输出**都可能是局部数组 ——
        // 只收集前者会让后者的名字从未声明，生成的 C 直接编不过
        // （真实工程里 "B = getbase(Y)" 这种中间变量到处都是）。
        let (lhs, shape, unknown) = match s {
            Stmt::Op(op) => {
                let sh = out_shape(f, op);
                // 动态分配型算子由 *_alloc 负责 init；先 init 会泄漏旧 buffer。
                // `OP-SLICE` 也在此列：变量边界（`x(i:i+2)`）时长度只能在运行期知道，
                // 由算子里就地分配 —— 静态推形状是不可能的，硬猜会写越界。
                let alloc_when_unknown = matches!(op.id.as_str(),
                    "OP-ADD" | "OP-SUB" | "OP-MUL" | "OP-DIV" | "OP-POW"
                    | "OP-GT" | "OP-GE" | "OP-LT" | "OP-LE" | "OP-EQ" | "OP-NE"
                    | "OP-AND" | "OP-OR" | "OP-RANGE" | "OP-TRANSPOSE"
                    | "OP-FLATTEN" | "OP-VCAT" | "OP-HCAT" | "OP-FILLA"
                    | "OP-SUM2" | "OP-MEAN2" | "OP-RESHAPE" | "OP-HILBERTENV");
                let dynamic = op.id == "OP-MASK" || op.id == "OP-FIND"
            || op.id == "OP-FIND2" || op.id == "OP-SLICE"
            || op.id == "OP-COL" || op.id == "OP-MEAN2"
            || op.id == "OP-RESHAPE"
            || (sh.is_none() && alloc_when_unknown);
                let sh = if sh.is_none() && dynamic {
                    None
                } else {
                    Some(sh.unwrap_or_else(|| vec![1]))
                };
                // 第三态：**既不是动态、又推不出形状** —— 不猜，如实拒绝
                let unknown = sh.is_some() && out_shape(f, op).is_none();
                (op.lhs.clone(), sh, unknown)
            }
            Stmt::Set { lhs, value, .. } => {
                // `set:k:lo`（数组拷贝）的左值也要有声明，否则 `mlc_op_copy(&lo,&k)`
                // 里的 k 从未声明（gcc: 'k' undeclared）。
                // ⚠ 只处理**非 i64 标量**：`set:i:1` 是标量赋值，走 var: 那条路。
                if is_scalar_dt(&f.var_dtype(lhs).unwrap_or_default()) {
                    return;
                }
                let sh = f.var_shape(value).or(Some(vec![1]));
                (lhs.clone(), sh, false)
            }
            Stmt::Call { lhs, func, .. } => {
                // 暂存量必须按**被调函数的返回形状**分配：
                // 原来硬编码 [1]，被调方返回 3 元素时会写越界（静默内存破坏）。
                let sh = known
                    .iter()
                    .find(|k| k.name == *func)
                    .and_then(|k| k.rets.first())
                    .map(|r| r.shape.clone())
                    .filter(|v| !v.is_empty());
                (lhs.clone(), Some(sh.unwrap_or_else(|| vec![1])), false)
            }
            _ => return,
        };
        let is_arg = f.args.iter().any(|x| x.name == lhs);
        let is_ret = f.rets.iter().any(|x| x.name == lhs);
        if is_arg || is_ret {
            return;
        }
        // 已被 `fill:` 声明的名字：再声明一次会 gcc 报
        // `redeclaration of '...' with no linkage`
        if fills.iter().any(|(x, _, _, _)| x == &ident(&lhs)) {
            return;
        }
        let t = ident(&lhs);
        if need_free.contains(&t) {
            return;
        }
        need_free.push(t.clone());
        temps.push((t, shape, unknown));
    });
    // 多返回调用：每个左值各一个暂存量，形状取被调函数对应的 ret 形状
    walk_stmts(&f.body, &mut |s| {
        let (lhs, func) = match s {
            Stmt::Call2 { lhs, func, .. } => (lhs, func),
            _ => return,
        };
        let callee = match known.iter().find(|k| k.name == *func) {
            Some(c) => c,
            None => return,
        };
        for (i, name) in lhs.iter().enumerate() {
            let is_arg = f.args.iter().any(|x| x.name == *name);
            let is_ret = f.rets.iter().any(|x| x.name == *name);
            if is_arg || is_ret {
                continue;
            }
            let t = ident(name);
            if need_free.contains(&t) {
                continue;
            }
            let sh = callee
                .rets
                .get(i)
                .map(|r| r.shape.clone())
                .filter(|v| !v.is_empty())
                .unwrap_or_else(|| vec![1]);
            need_free.push(t.clone());
            temps.push((t, Some(sh), false));
        }
    });
    // 序言去重：三个声明循环（temps/consts/fills）共享这一份
    let mut declared: std::collections::HashSet<String> =
        std::collections::HashSet::new();
    for (t, shape, unknown) in &temps {
        if *unknown {
            // 形状推不出来就不猜：猜出来的 {1} 会在运行期变成"写越界"或错值
            out.push(format!(
                "    /* TODO(shape): {} 的形状推不出来（不按 1 元素猜） */", t));
            out.push("    return MLC_UNIMPLEMENTED;".to_string());
            out.push("}".to_string());        // 早退也要收函数体
            return Ok(out.join("\n"));
        }
        // 去重：同名只声明一次（三个循环共享 declared）
        if declared.insert(t.clone()) {
            // **必须零初始化**：动态型算子（MASK/FIND/SLICE）靠 `numel(out)==0`
            // 判断"由我定形"，而未初始化的 `mlc_array` 里 ndim/dtype 是栈上垃圾，
            // 那个判断会静默失效（R631 实测：编译通过、运行返回错误）。
            out.push(format!("    mlc_array {} = {{0}};", t));
            if let Some(sh) = shape {
                if let Some(l) = init_call(t, "f64", sh, false) {
                    out.push(l);
                }
            }
        }
    }
    // `y = zeros(...)` 里 y 可能是**返回值**或**入参**（它们已经是形参）。
    // 再 `mlc_array y;` 是与形参重定义 —— gcc 直接报 redeclared。
    // 对这两种：不声明、直接往既有对象里 init + 填值。
    for (n, v, src) in &consts {
        if let Some(c) = src_comment(*src, "    ") { out.push(c); }
        let bound = bind_target(f, n);
        let ptr = bound.as_ref().map(|(_, p)| *p).unwrap_or(false);
        let nm = bound.as_ref().map(|(t, _)| t.clone())
            .unwrap_or_else(|| n.clone());
        let fresh = !declared.contains(n);
        if bound.is_none() && fresh {
            out.push(format!("    mlc_array {};", n));
        }
        if fresh && !(ptr && pre_inited(f, n)) {
            if let Some(l) = init_call(&nm, "f64", &[1], ptr) {
                out.push(l);
            }
        }
        declared.insert(n.clone());
        if ptr {
            out.push(format!("    ((double *){}->data)[0] = {};", nm, v));
        } else {
            out.push(format!("    ((double *){}.data)[0] = {};", nm, v));
        }
        if bound.is_none() && fresh { need_free.push(n.clone()); }
    }
    for (n, dims, v, src) in &fills {
        // 已在前面某个循环里声明过（或已被 temps 覆盖）：不再声明/初始化
        if declared.contains(n) || temps.iter().any(|(t, _, _)| t == n) {
            continue;
        }
        if let Some(c) = src_comment(*src, "    ") { out.push(c); }
        let bound = bind_target(f, n);
        let ptr = bound.as_ref().map(|(_, p)| *p).unwrap_or(false);
        let nm = bound.as_ref().map(|(t, _)| t.clone())
            .unwrap_or_else(|| n.clone());
        if bound.is_none() {
            out.push(format!("    mlc_array {};", n));
        }
        declared.insert(n.clone());
        if !(ptr && pre_inited(f, n)) {
            if let Some(l) = init_call(&nm, "f64", dims, ptr) {
                out.push(l);
            }
        }
        let access = if ptr { format!("{}->data", nm) }
                     else { format!("{}.data", nm) };
        let numel = if ptr { format!("mlc_array_numel({})", nm) }
                    else { format!("mlc_array_numel(&{})", nm) };
        out.push(format!(
            "    for (int64_t i = 0; i < {}; ++i) {{ ((double *){})[i] = {}; }}",
            numel, access, v));
        if bound.is_none() { need_free.push(n.clone()); }
    }
    // `set:` 的整份拷贝目标：**只声明**（尺寸由拷贝算子按源分配），声明后计入待释放
    for n in &set_arrays {
        if declared.contains(n) {
            continue;
        }
        out.push(format!("    mlc_array {} = {{0}};", n));
        declared.insert(n.clone());
        need_free.push(n.clone());
    }

    for l in &f.locals {
        let n = ident(&l.name);
        // 已经是形参 / 返回值 / 暂存量 / fill 目标的，不再声明
        // （否则 gcc: conflicting types / redeclared as different kind of symbol）
        let dup = f.args.iter().any(|a| a.name == l.name)
            || f.rets.iter().any(|r| r.name == l.name)
            || temps.iter().any(|(t, _, _)| t == &n)
            || fills.iter().any(|(x, _, _, _)| x == &n);
        if dup {
            continue;
        }
        out.push(format!("    int64_t {} = 0;", n));
    }
    // 定点入口：外部 f64 -> 内部 Q15（就地转换，结构体副本共享 data 指针）
    if is_fixed_point() {
        for a in &f.args {
            if is_scalar_dt(&a.dtype) {
                continue;
            }
            let nm = ident(&a.name);
            out.push(format!(
                "    if (mlc_op_q15_from_f64(&{n}, &{n}) != MLC_OK) {{ return MLC_ERR; }}",
                n = nm));
        }
    }

    let (body, terminated) = emit_block(f, &f.body, "    ", known);
    out.extend(body);

    // 提前退出的**落点**：只要函数里出现过 `return`，这一节必须存在，
    // 否则 `goto m2c_cleanup;` 是悬空跳转（R578 就是这么坏的）。
    let mut has_return = false;
    crate::mir::walk_stmts(&f.body, &mut |s| {
        if matches!(s, Stmt::Return { .. } | Stmt::Fail { .. }) {
            has_return = true;
        }
    });
    if has_return {
        // 只放落点；释放与返回仍在下面那段（否则"部分实现"的尾巴会被吞掉，
        // 半实现的函数就会**报告成功** —— YALMIP `findrows` 实测踩到）
        out.push("m2c_cleanup:".to_string());
    }
    if !terminated || has_return {
        if !f.unmapped.is_empty() {
            out.push("    /* 以下语句未能确定性映射（不是猜测的翻译）： */".to_string());
            for u in &f.unmapped {
                out.push(format!("    /* TODO(unmapped): {} */", sanitize_comment(u)));
            }
            out.push("    /* 该函数是**部分实现**：调用方应视为未完成。 */".to_string());
            for t in &need_free {
                out.push(format!("    mlc_array_free(&{});", t));
            }
            out.push("    return MLC_UNIMPLEMENTED;".to_string());
        } else {
            // 定点出口：内部 Q15 -> 外部 f64（在释放临时量之前做，输出还没被回收）
            if is_fixed_point() {
                for r in &f.rets {
                    if is_scalar_dt(&r.dtype) {
                        continue;
                    }
                    let ptr = ret_cname(f, &r.name);
                    out.push(format!(
                        "    if (mlc_op_q15_to_f64({p}, {p}) != MLC_OK) {{ st = MLC_ERR; }}",
                        p = ptr));
                }
            }
            for t in &need_free {
                out.push(format!("    mlc_array_free(&{});", t));
            }
            out.push("    return st;".to_string());
        }
    }
    out.push("}".to_string());
    Ok(out.join("\n"))
}
