//! MIR：MATLAB 的**语句级**中间表示（R434 … R437）。
//!
//! 文本格式（行式，故意不用 JSON —— 零依赖下自写 JSON 解析器是负债）：
//!
//! ```text
//! version 3
//! func:pickbig
//! arg:v:f64:3
//! arg:i:i64
//! ret:r:f64:1
//! if:i:gt:1
//! op:OP-INDEX:r:v:i
//! else
//! op:OP-SUM:r:v
//! end
//! end
//! ```
//!
//! 为什么是**语句树**而不是三个平铺列表：真实函数有嵌套（`for` 里套 `if`，
//! `if` 里再套 `for`）。平铺时"这条语句属于哪个块"只能靠下标猜，
//! 而一旦猜错，生成的 C 语义就变了 —— 且看不出来。
//!
//! 设计纪律：
//! * **不认识的行 = 错误**（不静默跳过）；
//! * `unmapped:` 是一等公民：显式记录"这段没被确定性映射"；
//! * 条件只收「标量与整数/标量」的六种比较 —— 没有表达式 IR 时不透传任意条件。

/// 一条算子用例：`op:<OP-ID>:<lhs>:<arg>[:<arg>...]`
#[derive(Debug, Clone, PartialEq)]
pub struct Op {
    pub id: String,
    pub lhs: String,
    pub args: Vec<String>,
    /// 原始 MATLAB 行号；0 = 未知（不伪造映射）。
    pub src: i64,
}

/// 变量声明：名字 / dtype / 形状（形状为空 = 未知）。
#[derive(Debug, Clone, PartialEq)]
pub struct Var {
    pub name: String,
    pub dtype: String,
    pub shape: Vec<i64>,
}

/// 条件：`<变量> <比较> <右值>`，右值是整数字面量或已声明的标量名。
#[derive(Debug, Clone, PartialEq)]
pub struct Cond {
    pub var: String,
    pub cmp: String,
    pub rhs: String,
}

/// 语句树。
#[derive(Debug, Clone, PartialEq)]
pub enum Stmt {
    Op(Op),
    /// `for:<var>:<起>:<止>` —— 整数步长
    For { var: String, from: String, to: String, body: Vec<Stmt>, src: i64 },
    /// `if:<var>:<cmp>:<rhs>` … [`else`]
    If { cond: Cond, then_body: Vec<Stmt>, else_body: Vec<Stmt>, src: i64 },
    /// `while:<var>:<cmp>:<rhs>`
    While { cond: Cond, body: Vec<Stmt>, src: i64 },
    /// `break` —— 提前跳出当前循环。
    ///
    /// 为什么需要：`while` 的条件若需要降级（语句只能写在循环体内），
    /// 就得写成 `while (1) { <降级>; if (!cond) break; ... }`。
    Break { src: i64 },
    /// `continue` —— 跳过本轮剩余语句（R1594/P1-5）。
    Continue { src: i64 },
    /// `fail` —— `error(...)` 的端口：以 MLC_ERR 退出（跳到清理段）。
    Fail { src: i64 },
    /// `return` —— 提前结束本函数（跳到清理段，先释放临时量）。
    Return { src: i64 },
    /// `set:<lhs>:<值>` —— 标量赋值（值：整数字面量，或已声明的 i64 标量名）
    Set { lhs: String, value: String, src: i64 },
    /// `mov:<dst>:<值>` —— **块内赋值**（dst 必须已经有声明）。
    /// 与 `const:` 的分工：`const` 只给"首次出现"的名字（发射器会把它提到函数头），
    /// `mov` 是运行期动作，**原地发射、绝不提前**（F084：`if lo<1 → lo=1` 曾被提到顶部）。
    Mov { dst: String, value: String, src: i64 },
    /// `setb:<lhs>:<op>:<a>:<b>` —— 标量二元运算（+ - * /），int64
    SetBin { lhs: String, op: String, a: String, b: String, src: i64 },
    /// `call:<lhs>:<函数名>:<实参...>` —— 调用同文件内的另一个生成函数
    Call { lhs: String, func: String, args: Vec<String>, src: i64 },
    /// `call2:<左值1>,<左值2>:<函数名>:<实参...>` —— 多返回值调用
    Call2 { lhs: Vec<String>, func: String, args: Vec<String>, src: i64 },
    /// `fill:<名字>:<d1,d2,...>:<值>` —— 多维常量（`zeros(3)` / `ones(2,3)`）
    ///
    /// 与 `const` 的区别：`const` 是**标量**（1×1），`fill` 带真实形状。
    /// 真实工程的初值多是矩阵，只有标量常量的话，"给矩阵赋初值"这一步就没法表达。
    Fill { name: String, dims: Vec<i64>, value: String, src: i64 },
    /// `const:<名字>:<数值>` —— 立即数变成形状 `[1]` 的数组
    ///
    /// 为什么需要它：算子签名全是 `mlc_array`，没有标量版本。
    /// `r = r * 2` 要么被拒绝（现状），要么给它造一个 1×1 的数组 ——
    /// 后者是 MATLAB 的真实语义（标量就是 1×1）。
    Const { name: String, value: String, src: i64 },
}

/// 一个 MATLAB 函数。
#[derive(Debug, Clone, PartialEq)]
pub struct Func {
    pub name: String,
    pub args: Vec<Var>,
    pub rets: Vec<Var>,
    /// 局部标量声明（`var:n:i64`）。数组临时仍由算子输出隐式产生。
    pub locals: Vec<Var>,
    pub body: Vec<Stmt>,
    pub unmapped: Vec<String>,
    /// 原始 `.m` 内容的 sha256；空 = 没提供（不伪造）。
    pub source_hash: String,
    /// 来源 `.m` 的相对路径（空 = 未知/单文件模式）。
    /// 有了它才能"一个 .m 对应一个 .c"，否则 2MB 的单文件没法定位编译错误。
    pub srcfile: String,
    /// **透传注释**（`# @m2c hotspot: ...` 这类）：原样带到 C 的函数头。
    ///
    /// 为什么要有：静态热度分析（tools/heat_analyzer.py）把热点标签写进 MIR，
    /// 而 MIR 的 `#` 注释默认是被丢掉的 —— 标签必须能出现在最终 C 里，
    /// 否则"注入了元数据"只是一句自我安慰。
    pub notes: Vec<String>,
    /// 显式拒绝的原因（如 `varargin`）：签名本身无法用 C 表达。
    /// 有值时**不生成实现**，只留桩 —— 而不是按 f64 硬套。
    pub reject: Option<String>,
}

impl Func {
    /// 作用域内已声明的名字（参数 + 返回值 + 所有算子输出 + 循环变量）。
    /// 是否是 `for` 的循环变量 —— 它在 C 里天然就是 int64_t。
    ///
    /// 没有它的话，`y(i) = x(i)` 里的 i 会被判成"非 i64 标量"，
    /// 而真实代码里用循环变量取下标的写法到处都是。
    pub fn is_loop_var(&self, name: &str) -> bool {
        let mut hit = false;
        walk_stmts(&self.body, &mut |s| {
            if let Stmt::For { var, .. } = s {
                if var == name {
                    hit = true;
                }
            }
        });
        hit
    }

    pub fn declared(&self) -> Vec<String> {
        let mut v: Vec<String> = Vec::new();
        for a in &self.args {
            v.push(a.name.clone());
        }
        for r in &self.rets {
            v.push(r.name.clone());
        }
        for l in &self.locals {
            v.push(l.name.clone());
        }
        walk_stmts(&self.body, &mut |s| match s {
            Stmt::Op(op) => v.push(op.lhs.clone()),
            Stmt::Const { name, .. } => v.push(name.clone()),
            Stmt::Fill { name, .. } => v.push(name.clone()),
            // R1320：`set:` / `setb:` 的**左值也是一个被声明的名字**。
            // 少了这两条，`while k <= i`（k 来自 `set:k:lo`）会被判成"未声明"，
            // while 直接退化成 `TODO(while)` —— moving_avg 就是这样转不完整的。
            Stmt::Set { lhs, .. } => v.push(lhs.clone()),
            Stmt::Mov { dst, .. } => v.push(dst.clone()),
            Stmt::SetBin { lhs, .. } => v.push(lhs.clone()),
            Stmt::For { var, .. } => v.push(var.clone()),
            // 调用的输出也是名字：单返回 / 多返回都要算进来
            Stmt::Call { lhs, .. } => v.push(lhs.clone()),
            Stmt::Call2 { lhs, .. } => {
                for n in lhs {
                    v.push(n.clone());
                }
            }
            _ => {}
        });
        v.sort();
        v.dedup();
        v
    }

    pub fn var_shape(&self, name: &str) -> Option<Vec<i64>> {
        for a in self.args.iter().chain(self.rets.iter()) {
            if a.name == name {
                return if a.shape.is_empty() { None } else { Some(a.shape.clone()) };
            }
        }
        None
    }

    pub fn var_dtype(&self, name: &str) -> Option<String> {
        for a in self.args.iter().chain(self.rets.iter()).chain(self.locals.iter()) {
            if a.name == name {
                return Some(a.dtype.clone());
            }
        }
        None
    }
}

/// 前序遍历所有语句（含嵌套）。
pub fn walk_stmts<F: FnMut(&Stmt)>(stmts: &[Stmt], f: &mut F) {
    for s in stmts {
        f(s);
        match s {
            Stmt::Op(_) | Stmt::Set { .. } | Stmt::SetBin { .. } | Stmt::Call { .. }
            | Stmt::Mov { .. }
            | Stmt::Call2 { .. }
            | Stmt::Const { .. } | Stmt::Fill { .. } | Stmt::Break { .. } | Stmt::Continue { .. }
            | Stmt::Return { .. } | Stmt::Fail { .. } => {}
            Stmt::For { body, .. } => walk_stmts(body, f),
            Stmt::If { then_body, else_body, .. } => {
                walk_stmts(then_body, f);
                walk_stmts(else_body, f);
            }
            Stmt::While { body, .. } => walk_stmts(body, f),
        }
    }
}

fn parse_var(spec: &str) -> Result<Var, String> {
    let parts: Vec<&str> = spec.split(':').map(|x| x.trim()).collect();
    if parts.len() < 2 {
        return Err(format!("变量声明至少要有 名字:类型：{}", spec));
    }
    let mut shape = Vec::new();
    if parts.len() >= 3 && !parts[2].is_empty() {
        for d in parts[2].split(',') {
            let v: i64 = d
                .trim()
                .parse()
                .map_err(|_| format!("形状不是整数：{}", spec))?;
            // 0 是合法维度（`A = []` 就是 numel 0 的空数组）；只有负数才非法
            if v < 0 {
                return Err(format!("形状不能为负：{}", spec));
            }
            shape.push(v);
        }
    }
    Ok(Var { name: parts[0].to_string(), dtype: parts[1].to_string(), shape })
}

/// `(op-id, 最少实参个数, 最多实参个数)` —— **由 `mlc_ops.h` 原型 − 1 推出**。
///
/// 为什么放进解析期：实参个数不对时，生成物仍会写出 `mlc_op_min(&x, &x, y)`，
/// 然后 **gcc 报 `too many arguments`** —— 错误报在 C 编译器，而不是我们的工具里；
/// 而 VM 会忽略多余实参照常出数，于是现场像"两条实现算出了不同的数"
/// （R813 实测：三个假分岔全来自此）。
///
/// **两向核对**：`tests/test_op_arity.py` 会重新从原型推导一遍并与本表比对
/// （表里多一条或少数一条都会红），所以这里不会悄悄过期。
pub const OP_ARITY: &[(&str, usize, usize)] = &[
    ("OP-ABS", 1, 1),
    ("OP-ADD", 2, 2),
    ("OP-ALL", 1, 1),
    ("OP-AND", 2, 2),
    ("OP-ANY", 1, 1),
    ("OP-CEIL", 1, 1),
    ("OP-COL", 2, 2),
    ("OP-COLRANGE", 3, 3),
    ("OP-COPY", 1, 1),
    ("OP-COS", 1, 1),
    ("OP-DIFF", 1, 1),
    ("OP-DIV", 2, 2),
    ("OP-EQ", 2, 2),
    ("OP-EXP", 1, 1),
    ("OP-FILLA", 3, 3),
    ("OP-FIND", 3, 3),
    ("OP-FIND2", 3, 3),
    ("OP-FIND3", 4, 4),
    ("OP-FLATTEN", 1, 1),
    ("OP-FLOOR", 1, 1),
    ("OP-GE", 2, 2),
    ("OP-GT", 2, 2),
    ("OP-HCAT", 2, 2),
    ("OP-IDX2", 3, 3),
    ("OP-INDEX", 2, 2),
    ("OP-ISEMPTY", 1, 1),
    ("OP-ISEQUAL", 2, 2),
    ("OP-ISEQUALK", 2, 2),
    ("OP-ISINF", 1, 1),
    ("OP-ISNAN", 1, 1),
    ("OP-ISNUMERIC", 1, 1),
    ("OP-ISREAL", 1, 1),
    ("OP-LE", 2, 2),
    ("OP-LENGTH", 1, 1),
    ("OP-LOG", 1, 1),
    ("OP-LOG10", 1, 1),
    ("OP-LOG2", 1, 1),
    ("OP-LT", 2, 2),
    ("OP-MASK", 3, 3),
    ("OP-MATMUL", 2, 2),
    ("OP-MAX", 1, 1),
    ("OP-MEAN", 1, 1),
    ("OP-MIN", 1, 1),
    ("OP-MOD", 2, 2),
    ("OP-MUL", 2, 2),
    ("OP-NE", 2, 2),
    ("OP-NNZ", 1, 1),
    ("OP-NUMEL", 1, 1),
    ("OP-OR", 2, 2),
    ("OP-POW", 2, 2),
    ("OP-PROD", 1, 1),
    ("OP-RANGE", 2, 2),
    ("OP-ROUND", 1, 1),
    ("OP-ROW", 2, 2),
    ("OP-SCALAR", 1, 1),
    ("OP-SETDIFF", 2, 2),
    ("OP-SETIDX", 2, 2),
    ("OP-SETIDX2", 3, 3),
    ("OP-SIN", 1, 1),
    ("OP-SIZE", 1, 2),
    ("OP-SLICE", 3, 3),
    ("OP-SQRT", 1, 1),
    ("OP-SUB", 2, 2),
    ("OP-SUM", 1, 1),
    ("OP-SUM2", 1, 1),
    ("OP-MEAN2", 1, 1),
    ("OP-HILBERTENV", 1, 1),
    ("OP-RESHAPE", 3, 3),
    ("OP-TAN", 1, 1),
    ("OP-TRANSPOSE", 1, 1),
    ("OP-VCAT", 2, 2),
];

fn parse_op(rest: &str, src: i64) -> Result<Op, String> {
    let parts: Vec<&str> = rest.split(':').map(|x| x.trim()).collect();
    if parts.len() < 3 {
        return Err(format!("op 至少要有 id/lhs/一个参数：{}", rest));
    }
    let args: Vec<String> = parts[2..]
        .iter()
        .filter(|x| !x.is_empty())
        .map(|x| x.to_string())
        .collect();
    if args.is_empty() {
        return Err(format!("op 参数为空：{}", rest));
    }
    // **实参个数必须与 C 原型一致**（见下方 `OP_ARITY` 的说明）。
    // 未知 op-id 不在这里判 —— 那是"算子未登记"的另一种病，由别的门管。
    if let Some(&(id, lo, hi)) = OP_ARITY.iter().find(|(id, _, _)| *id == parts[0]) {
        if args.len() < lo || args.len() > hi {
            // 两种契约，**由环境变量选**（R931）：
            //
            // * 默认（严格）：报错返回 —— 判据 `test_op_arity` / `test_vm_calls`
            //   钉的就是这条："实参个数不符必须在解析期被拒，且说清个数"。
            // * `M2C_LENIENT_ARITY=1`（宽松）：降级成未知算子
            //   `OP-ARITY-ERROR`，发射器发 `TODO(op)`+`MLC_UNIMPLEMENTED`，
            //   于是"这一个函数残缺、其余照常产出"。批量转换一棵 1682 文件的
            //   真实工程时用它 —— 否则**一条坏语句**让整棵树 0 产出（R917）。
            //
            // 为什么不做成默认宽松：那等于把"解析期能不能发现降级错误"这件事
            // 永久关掉，而 CLI 单文件转换最需要的恰恰是这句明确报错。
            let lenient = std::env::var("M2C_LENIENT_ARITY")
                .map(|v| v == "1").unwrap_or(false);
            if lenient {
                let mut a = args.clone();
                a.retain(|x| !x.is_empty());
                return Ok(Op {
                    id: "OP-ARITY-ERROR".to_string(),
                    lhs: parts[1].to_string(),
                    args: a,
                    src,
                });
            }
            return Err(format!(
                "算子 {} 接受 {}..={} 个输入，实际给了 {} 个（生成物会被 C 原型拒绝）：{}",
                id, lo, hi, args.len(), rest
            ));
        }
    }
    Ok(Op { id: parts[0].to_string(), lhs: parts[1].to_string(),
            args, src })
}

fn parse_cond(rest: &str, kw: &str) -> Result<Cond, String> {
    let parts: Vec<&str> = rest.split(':').map(|x| x.trim()).collect();
    if parts.len() != 3 {
        return Err(format!("{} 需要 变量:比较:右值：{}", kw, rest));
    }
    if !["eq", "ne", "lt", "le", "gt", "ge"].contains(&parts[1]) {
        return Err(format!("不支持的比较符：{}", parts[1]));
    }
    Ok(Cond { var: parts[0].to_string(), cmp: parts[1].to_string(),
              rhs: parts[2].to_string() })
}

enum Frame {
    For { var: String, from: String, to: String, body: Vec<Stmt>, src: i64 },
    If { cond: Cond, then_body: Vec<Stmt>, else_body: Vec<Stmt>, in_else: bool,
         src: i64 },
    While { cond: Cond, body: Vec<Stmt>, src: i64 },
}

fn frame_stmts(f: &mut Frame) -> &mut Vec<Stmt> {
    match f {
        Frame::For { body, .. } => body,
        Frame::If { then_body, else_body, in_else, .. } => {
            if *in_else { else_body } else { then_body }
        }
        Frame::While { body, .. } => body,
    }
}

fn finish_frame(f: Frame) -> Stmt {
    match f {
        Frame::For { var, from, to, body, src } => {
            Stmt::For { var, from, to, body, src }
        }
        Frame::If { cond, then_body, else_body, src, .. } => {
            Stmt::If { cond, then_body, else_body, src }
        }
        Frame::While { cond, body, src } => Stmt::While { cond, body, src },
    }
}

/// 解析 MIR 文本。任何不认识的构造都是错误 —— 宁可红，不要静默丢语句。
pub fn parse(text: &str) -> Result<Vec<Func>, String> {
    let mut funcs: Vec<Func> = Vec::new();
    let mut cur: Option<Func> = None;
    let mut stack: Vec<Frame> = Vec::new();
    let mut seen_version = false;
    let mut pending_src: i64 = 0;
    let mut pending_hash = String::new();
    let mut pending_srcfile = String::new();

    macro_rules! push_stmt {
        ($st:expr) => {{
            let st = $st;
            match stack.last_mut() {
                Some(fr) => frame_stmts(fr).push(st),
                None => match cur.as_mut() {
                    Some(f) => f.body.push(st),
                    None => return Err("语句出现在 func 之外".to_string()),
                },
            }
        }};
    }

    for (lineno, raw) in text.lines().enumerate() {
        let line = raw.trim();
        if let Some(rest) = line.strip_prefix("# source_sha256:") {
            pending_hash = rest.trim().to_string();
            continue;
        }
        if let Some(rest) = line.strip_prefix("# src:") {
            pending_src = rest.trim().parse().unwrap_or(0);
            continue;
        }
        if let Some(rest) = line.strip_prefix("# @m2c ") {
            let r = rest.trim();
            if !r.starts_with("src") && !r.starts_with("srcfile") {
                if let Some(f) = cur.as_mut() {
                    f.notes.push(r.to_string());
                }
            }
            continue;
        }
        if let Some(p) = line.strip_prefix("# srcfile:") {
            pending_srcfile = p.trim().to_string();
            continue;
        }
        if line.is_empty() || line.starts_with('#') {
            continue;
        }
        if let Some(rest) = line.strip_prefix("version ") {
            let v: u32 = rest
                .trim()
                .parse()
                .map_err(|_| format!("第 {} 行：version 不是整数", lineno + 1))?;
            if !(1..=3).contains(&v) {
                return Err(format!("不支持的 MIR 版本：{}", v));
            }
            seen_version = true;
            continue;
        }
        if let Some(rsn) = line.strip_prefix("reject:") {
            match cur.as_mut() {
                Some(f) => {
                    f.reject = Some(rsn.trim().to_string());
                    continue;
                }
                None => {
                    return Err(format!(
                        "第 {} 行：reject 出现在 func 之前", lineno + 1))
                }
            }
        }
        if let Some(name) = line.strip_prefix("func:") {
            if cur.is_some() {
                return Err(format!("第 {} 行：func 未以 end 收束", lineno + 1));
            }
            cur = Some(Func {
                name: name.trim().to_string(),
                args: Vec::new(),
                rets: Vec::new(),
                locals: Vec::new(),
                body: Vec::new(),
                unmapped: Vec::new(),
                source_hash: pending_hash.clone(),
                srcfile: pending_srcfile.clone(),
                notes: Vec::new(),
                reject: None,
            });
            continue;
        }
        if line == "fail" {
            push_stmt!(Stmt::Fail { src: pending_src });
            pending_src = 0;
            continue;
        }
        if line == "return" {
            push_stmt!(Stmt::Return { src: pending_src });
            pending_src = 0;
            continue;
        }
        if line == "break" {
            push_stmt!(Stmt::Break { src: pending_src });
            pending_src = 0;
            continue;
        }
        if line == "continue" {
            push_stmt!(Stmt::Continue { src: pending_src });
            pending_src = 0;
            continue;
        }
        if line == "else" {
            match stack.last_mut() {
                Some(Frame::If { in_else, .. }) => *in_else = true,
                _ => return Err(format!("第 {} 行：多余的 else", lineno + 1)),
            }
            pending_src = 0;
            continue;
        }
        if line == "end" {
            if let Some(fr) = stack.pop() {
                push_stmt!(finish_frame(fr));
                pending_src = 0;
                continue;
            }
            match cur.take() {
                Some(f) => funcs.push(f),
                None => return Err(format!("第 {} 行：多余的 end", lineno + 1)),
            }
            continue;
        }

        if cur.is_none() {
            return Err(format!("第 {} 行：语句出现在 func 之外", lineno + 1));
        }

        if let Some(rest) = line.strip_prefix("arg:") {
            let v = parse_var(rest)?;
            if let Some(f) = cur.as_mut() {
                f.args.push(v);
            }
        } else if let Some(rest) = line.strip_prefix("ret:") {
            let v = parse_var(rest)?;
            if let Some(f) = cur.as_mut() {
                f.rets.push(v);
            }
        } else if let Some(rest) = line.strip_prefix("for:") {
            let parts: Vec<&str> = rest.split(':').map(|x| x.trim()).collect();
            if parts.len() != 3 {
                return Err(format!("for 需要 变量:起:止：{}", rest));
            }
            stack.push(Frame::For {
                var: parts[0].to_string(),
                from: parts[1].to_string(),
                to: parts[2].to_string(),
                body: Vec::new(),
                src: pending_src,
            });
            pending_src = 0;
        } else if let Some(rest) = line.strip_prefix("while:") {
            let cond = parse_cond(rest, "while")?;
            stack.push(Frame::While { cond, body: Vec::new(), src: pending_src });
            pending_src = 0;
        } else if let Some(rest) = line.strip_prefix("if:") {
            let cond = parse_cond(rest, "if")?;
            stack.push(Frame::If {
                cond,
                then_body: Vec::new(),
                else_body: Vec::new(),
                in_else: false,
                src: pending_src,
            });
            pending_src = 0;
        } else if let Some(rest) = line.strip_prefix("op:") {
            let op = parse_op(rest, pending_src)?;
            pending_src = 0;
            push_stmt!(Stmt::Op(op));
        } else if let Some(rest) = line.strip_prefix("var:") {
            let v = parse_var(rest)?;
            if let Some(f) = cur.as_mut() {
                f.locals.push(v);
            }
        } else if let Some(rest) = line.strip_prefix("mov:") {
            let parts: Vec<&str> = rest.split(':').map(|x| x.trim()).collect();
            if parts.len() != 2 {
                return Err(format!("mov 需要 左值:值：{}", rest));
            }
            push_stmt!(Stmt::Mov {
                dst: parts[0].to_string(),
                value: parts[1].to_string(),
                src: pending_src,
            });
            pending_src = 0;
        } else if let Some(rest) = line.strip_prefix("set:") {
            let parts: Vec<&str> = rest.split(':').map(|x| x.trim()).collect();
            if parts.len() != 2 {
                return Err(format!("set 需要 左值:值：{}", rest));
            }
            push_stmt!(Stmt::Set {
                lhs: parts[0].to_string(),
                value: parts[1].to_string(),
                src: pending_src,
            });
            pending_src = 0;
        } else if let Some(rest) = line.strip_prefix("setb:") {
            let parts: Vec<&str> = rest.split(':').map(|x| x.trim()).collect();
            if parts.len() != 4 {
                return Err(format!("setb 需要 左值:运算:左:右：{}", rest));
            }
            if !["add", "sub", "mul", "div"].contains(&parts[1]) {
                return Err(format!("不支持的标量运算：{}", parts[1]));
            }
            push_stmt!(Stmt::SetBin {
                lhs: parts[0].to_string(),
                op: parts[1].to_string(),
                a: parts[2].to_string(),
                b: parts[3].to_string(),
                src: pending_src,
            });
            pending_src = 0;
        } else if let Some(rest) = line.strip_prefix("call2:") {
            let parts: Vec<&str> = rest.split(':').map(|x| x.trim()).collect();
            if parts.len() < 2 {
                return Err(format!("call2 需要 左值表:函数名：{}", rest));
            }
            let lhs: Vec<String> = parts[0]
                .split(',')
                .map(|x| x.trim())
                .filter(|x| !x.is_empty())
                .map(|x| x.to_string())
                .collect();
            if lhs.len() < 2 {
                return Err(format!("call2 至少要两个左值：{}", rest));
            }
            let args: Vec<String> = parts[2..]
                .iter()
                .filter(|x| !x.is_empty())
                .map(|x| x.to_string())
                .collect();
            push_stmt!(Stmt::Call2 {
                lhs,
                func: parts[1].to_string(),
                args,
                src: pending_src,
            });
            pending_src = 0;
        } else if let Some(rest) = line.strip_prefix("call:") {
            let parts: Vec<&str> = rest.split(':').map(|x| x.trim()).collect();
            if parts.len() < 2 {
                return Err(format!("call 需要 左值:函数名：{}", rest));
            }
            let args: Vec<String> = parts[2..]
                .iter()
                .filter(|x| !x.is_empty())
                .map(|x| x.to_string())
                .collect();
            push_stmt!(Stmt::Call {
                lhs: parts[0].to_string(),
                func: parts[1].to_string(),
                args,
                src: pending_src,
            });
            pending_src = 0;
        } else if let Some(rest) = line.strip_prefix("fill:") {
            let parts: Vec<&str> = rest.split(':').map(|x| x.trim()).collect();
            if parts.len() != 3 {
                return Err(format!("fill 需要 名字:形状:值：{}", rest));
            }
            let mut dims = Vec::new();
            for d in parts[1].split(',') {
                let v: i64 = d
                    .trim()
                    .parse()
                    .map_err(|_| format!("fill 的形状不是整数：{}", rest))?;
                // 0 合法：`A = []` 就是 numel 0 的空数组；只有负数非法
                if v < 0 {
                    return Err(format!("fill 的形状不能为负：{}", rest));
                }
                dims.push(v);
            }
            if dims.is_empty() {
                return Err(format!("fill 缺形状：{}", rest));
            }
            if parts[2].parse::<f64>().is_err() {
                return Err(format!("fill 的值不是数字：{}", rest));
            }
            push_stmt!(Stmt::Fill {
                name: parts[0].to_string(),
                dims,
                value: parts[2].to_string(),
                src: pending_src,
            });
            pending_src = 0;
        } else if let Some(rest) = line.strip_prefix("const:") {
            let parts: Vec<&str> = rest.split(':').map(|x| x.trim()).collect();
            if parts.len() != 2 {
                return Err(format!("const 需要 名字:数值：{}", rest));
            }
            if parts[1].parse::<f64>().is_err() {
                return Err(format!("const 的数值不是数字：{}", rest));
            }
            push_stmt!(Stmt::Const {
                name: parts[0].to_string(),
                value: parts[1].to_string(),
                src: pending_src,
            });
            pending_src = 0;
        } else if let Some(rest) = line.strip_prefix("unmapped:") {
            if let Some(f) = cur.as_mut() {
                f.unmapped.push(rest.to_string());
            }
            pending_src = 0;
        } else {
            return Err(format!("第 {} 行：不认识的构造：{}", lineno + 1, line));
        }
    }

    if !stack.is_empty() {
        return Err("文件结束时仍有未收束的块".to_string());
    }
    if cur.is_some() {
        return Err("文件结束时仍有未收束的 func".to_string());
    }
    if !seen_version {
        return Err("缺少 version 行".to_string());
    }
    if funcs.is_empty() {
        return Err("没有任何 func".to_string());
    }
    // **补算入参 shape**（R1169）。
    //
    // 为什么在这里：MIR 文本里没有 `shape:` 行，而 `project.rs` 的 `assumed`
    // 分支拿不到原始行（R1153 已确认），一律把入参当一维 [4]。
    // 结果是二维用例（6 或 16 个元素）只被分配 4 个 —— R1168 的统计证据显示
    // 3000 个用例里 ③ 的 582 个真失败 **100% 是二维**，非矩阵一个都不失败。
    //
    // 这一层能看到全部 `const:` 行，所以在这里按
    //     numel ≈ const 行数 / f64 入参个数
    // 补一个形状。**这是启发式，不是真正的形状推断**：
    // 多入参且元素数不同时会算错；但比"一律 4"更接近真实。
    // **按 owner 前缀分桶补算入参 shape**（R1172）。
    //
    // 演进：
    //   R1169 用 `per = n_const / n_arr`（总数平均）——
    //         多入参元素数不同时（a=4、b=9）两个都填 6，仍错一个。
    //   R1171 让前端把 owner 写进 const 名：`m2c_a_k1` / `m2c_b_k11`。
    //   本轮 后端按前缀分组，算出**每个入参各自的元素数**。
    //
    // 仍局限：只处理"字面量整体赋给入参"这一种形态；
    // 若入参来自计算而非字面量，shape 仍为空（此时保持空，不瞎猜）。
    // **先用"算子现推"给入参补形状**（R1567）：
    // 旧的常量计数启发式只会给一维 `[n]`；当入参其实是被 `a = [1 2; 3 4]`
    // 这类字面量重写成 2-D（降成 hcat/vcat 链）时，它会给出 `[4]` 而不是 `[2,2]`，
    // 于是混合维度 `[a b]`（2×2 + 1×2）被误算成 1×6 且**静默给错**。
    // 现在：能由赋值算子推出形状就用它（hcat/vcat/四则… 与 emit 同一套规则），
    // 推不出再退回常量计数（保持"字面量整赋值给入参"这一旧形态可用）。
    let mut inferred: Vec<(usize, String, Vec<i64>)> = Vec::new();
    for (fi, f) in funcs.iter().enumerate() {
        for a in f.args.iter() {
            if a.dtype != "f64" || !a.shape.is_empty() {
                continue;
            }
            if let Some(sh) = crate::emit::out_shape_for(f, &a.name, &funcs) {
                if !sh.is_empty() {
                    inferred.push((fi, a.name.clone(), sh));
                }
            }
        }
    }
    for (fi, nm, sh) in inferred {
        for a in funcs[fi].args.iter_mut() {
            if a.name == nm && a.shape.is_empty() {
                a.shape = sh.clone();
            }
        }
    }
    for f in funcs.iter_mut() {
        for a in f.args.iter_mut() {
            if a.dtype != "f64" || !a.shape.is_empty() {
                continue;
            }
            let prefix = format!("m2c_{}_k", a.name);
            let n = f
                .body
                .iter()
                .filter(|st| match st {
                    Stmt::Const { name, .. } => name.starts_with(prefix.as_str()),
                    _ => false,
                })
                .count() as i64;
            if n > 0 {
                a.shape = vec![n];
            }
        }
    }

    Ok(funcs)
}

#[cfg(test)]
mod shape_tests {
    use super::*;

    #[test]
    fn arg_shape_from_ops_2d() {
        // R1567：被字面量重写成 2-D 的入参，形状要由赋值算子推出来 [2,2]，
        // 而不是常量计数启发式的一维 [4]。
        let src = "version 3\nfunc:f\narg:a:f64\narg:b:f64\nret:y:f64\n\
const:m2c_a_k1:1\nconst:m2c_a_k2:2\nop:OP-HCAT:m2c_t3:m2c_a_k1:m2c_a_k2\n\
const:m2c_a_k4:3\nconst:m2c_a_k5:4\nop:OP-HCAT:m2c_t6:m2c_a_k4:m2c_a_k5\n\
op:OP-VCAT:a:m2c_t3:m2c_t6\n\
const:m2c_b_k7:5\nconst:m2c_b_k8:6\nop:OP-HCAT:b:m2c_b_k7:m2c_b_k8\n\
op:OP-HCAT:y:a:b\nend\n";
        let fs = parse(src).unwrap();
        assert_eq!(fs[0].args[0].shape, vec![2, 2]);
        assert_eq!(fs[0].args[1].shape, vec![2]);
    }
}
