//! **MIR 解释器**（Rust 运行时）：直接执行 MIR，不经 C 编译。
//!
//! ## 为什么需要它
//!
//! 每一次"数值是否正确"的判定都要靠 Octave。VM 让"这段 MIR 算出来是多少"
//! 变成一个库调用，用于快速自证与回归。
//!
//! **不是**另一条产物线：C 仍是唯一交付物（嵌入式、静态内存、q15）。
//!
//! ## 值模型（R695 起支持二维）
//!
//! `Val { data, rows, cols }`，**行主序存储**（与 C 运行时的 `mlc_array` 一致），
//! 但**线性下标按 MATLAB 的列主序换算**（`(r,c) -> r + c*rows`）。
//!
//! 这个区分是被实测逼出来的：驱动按行主序把 `1..n` 填进形参
//! （`meancols` 的 A 是 `[1 2 3; 4 5 6]`），而 `A(3)` 在 MATLAB 里是 `(1,2)=2`。
//! 两者混用会让归约和下标同时错，且错得很像对的。

use crate::mir::{Cond, Func, Stmt};
use std::collections::HashMap;

/// 值：行主序存储 + 形状。标量是 1×1。
#[derive(Clone, Debug, Default)]
pub struct Val {
    pub data: Vec<f64>,
    pub rows: usize,
    pub cols: usize,
}

impl Val {
    fn scalar(x: f64) -> Val {
        Val {
            data: vec![x],
            rows: 1,
            cols: 1,
        }
    }

    fn from_vec(v: Vec<f64>) -> Val {
        let n = v.len();
        Val {
            data: v,
            rows: 1,
            cols: n.max(1),
        }
    }

    fn zeros(rows: usize, cols: usize, fill: f64) -> Val {
        Val {
            data: vec![fill; rows.max(1) * cols.max(1)],
            rows: rows.max(1),
            cols: cols.max(1),
        }
    }

    fn numel(&self) -> usize {
        self.data.len()
    }

    fn at(&self, r: usize, c: usize) -> f64 {
        self.data[r * self.cols + c]
    }

    /// 形状兼容的逐元素运算：同形，或一方为 1×1（标量广播）。
    fn ew(&self, other: &Val, f: fn(f64, f64) -> f64) -> Result<Val, String> {
        if self.rows == other.rows && self.cols == other.cols {
            return Ok(Val {
                data: self
                    .data
                    .iter()
                    .zip(&other.data)
                    .map(|(a, b)| f(*a, *b))
                    .collect(),
                rows: self.rows,
                cols: self.cols,
            });
        }
        if other.numel() == 1 {
            let k = other.data[0];
            return Ok(Val {
                data: self.data.iter().map(|a| f(*a, k)).collect(),
                rows: self.rows,
                cols: self.cols,
            });
        }
        if self.numel() == 1 {
            let k = self.data[0];
            return Ok(Val {
                data: other.data.iter().map(|b| f(k, *b)).collect(),
                rows: other.rows,
                cols: other.cols,
            });
        }
        Err(format!(
            "形状不匹配：{:?}x{:?} vs {:?}x{:?}",
            self.rows, self.cols, other.rows, other.cols
        ))
    }
}

pub struct Vm {
    env: HashMap<String, Val>,
    /// 同一份 MIR 里的**全部函数**：`call:` 靠它链接。
    ///
    /// 早前这里直接报「VM 不做链接」—— 那让"多函数工程"在 VM 这一路完全跑不了，
    /// 于是跨函数工程只能靠 C 路验证（而 C 路要编译器 + 几十秒）。链接的本质
    /// 只是"换一份形参绑定、执行体、取返回值"，没有理由不做。
    program: Vec<Func>,
    /// 调用深度上限的计数器（递归 MIR 会让 VM 栈无限增长）。
    depth: usize,
    /// **当前被跑函数的返回声明**（R909）。`OP-SETIDX` 遇到"目标还没写过"时，
    /// 要按**声明形状**开数组，而不是按下标撑到几格：
    ///     y 声明 [3]，执行 `y(2)=3`  →  期望 `0 3 0`
    /// 而按下标撑开只有 `0 3`（实测：C 侧给 `0 3 0`、VM 给 `0 3`，
    /// 于是被判成"两个后端算得不一样"）。
    rets: Vec<crate::mir::Var>,
}

/// 单次运行的调用深度上限。超过就报错而不是栈溢出 —— 栈溢出会把整个进程带走，
/// 连"哪个调用链太深"都印不出来。
const MAX_CALL_DEPTH: usize = 32;

impl Vm {
    pub fn new() -> Self {
        Vm {
            env: HashMap::new(),
            program: Vec::new(),
            depth: 0,
            rets: Vec::new(),
        }
    }

    /// 注册可被 `call:` 链接的函数集合（同一份 MIR 的全部函数）。
    pub fn set_program(&mut self, program: &[Func]) {
        self.program = program.to_vec();
    }

    /// 执行一个函数。形参按**行主序**填 `1..=n`（与 C 驱动一致）。
    ///
    /// `shapes` 可覆盖形参形状（`--shape x=2,3`）：回译出的 `.m'` 往往**没有**
    /// `% @m2c shape` 注解，若不做覆盖，两侧输入就不同形 —— 而"输入不同"
    /// 会被误判成"回译算错了"（实测 5 个函数因此假红）。
    pub fn run(
        &mut self,
        f: &Func,
        shapes: &HashMap<String, Vec<i64>>,
    ) -> Result<HashMap<String, Val>, String> {
        self.env.clear();
        self.rets = f.rets.clone();
        let mut effective = Vec::new();
        for a in &f.args {
            let sh = shapes.get(&a.name).cloned().unwrap_or_else(|| a.shape.clone());
            effective.push((a.name.clone(), sh));
        }
        for (name, sh) in &effective {
            let a = crate::mir::Var {
                name: name.clone(),
                dtype: "f64".into(),
                shape: sh.clone(),
            };
            let a = &a;
            // **一维声明按 1×N**（行向量）。这与 C 驱动、Octave 真值的打印口径一致；
            // 若按 N×1 处理，`size(x)` 会返回 `[N 1]` 而不是 `[1 N]`（实测 sizeall 就是这样错的）。
            let single = a.shape.len() < 2;
            let rows = a.shape.first().copied().unwrap_or(3).max(1) as usize;
            let cols = if single {
                rows
            } else {
                a.shape.get(1).copied().unwrap_or(1).max(1) as usize
            };
            let rows = if single { 1 } else { rows };
            let n = rows * cols;
            let v: Vec<f64> = (1..=n).map(|x| x as f64).collect();
            self.env.insert(
                a.name.clone(),
                Val {
                    data: v,
                    rows,
                    cols,
                },
            );
        }
        for l in &f.locals {
            self.env.insert(l.name.clone(), Val::scalar(0.0));
        }
        self.exec_block(&f.body)?;
        let mut out = HashMap::new();
        for r in &f.rets {
            out.insert(
                r.name.clone(),
                self.env.get(&r.name).cloned().unwrap_or_default(),
            );
        }
        Ok(out)
    }

    fn exec_block(&mut self, body: &[Stmt]) -> Result<Flow, String> {
        for st in body {
            match self.exec_stmt(st)? {
                Flow::Next => {}
                f => return Ok(f),
            }
        }
        Ok(Flow::Next)
    }

    fn exec_stmt(&mut self, st: &Stmt) -> Result<Flow, String> {
        match st {
            Stmt::Const { name, value, .. } => {
                let v = to_f64(value).ok_or_else(|| format!("const 不是数字：{}", value))?;
                self.env.insert(name.clone(), Val::scalar(v));
                Ok(Flow::Next)
            }
            Stmt::SetBin { lhs, op, a, b, .. } => {
                let va = self.get(a)?;
                let vb = self.get(b)?;
                let v = match op.as_str() {
                    "add" => va.ew(&vb, |x, y| x + y)?,
                    "sub" => va.ew(&vb, |x, y| x - y)?,
                    "mul" => va.ew(&vb, |x, y| x * y)?,
                    "div" => va.ew(&vb, |x, y| x / y)?,
                    other => return Err(format!("未知 setb 运算：{}", other)),
                };
                self.env.insert(lhs.clone(), v);
                Ok(Flow::Next)
            }
            Stmt::Set { lhs, value, .. } => {
                let v = self.get(value)?;
                self.env.insert(lhs.clone(), v);
                Ok(Flow::Next)
            }
            Stmt::Mov { dst, value, .. } => {
                let v = self.get(value)?;
                self.env.insert(dst.clone(), v);
                Ok(Flow::Next)
            }
            Stmt::Op(op) => {
                // `y(i) = v` 是**就地写**：要读回 `op.lhs` 当前的值，再改一个元素。
                // 这类算子不能只靠 args 求值（args 里没有被写的数组本身）。
                // `A(i,j) = v`：二维就地写（偏移换算与 OP-INDEX 的列主序一致）
                if op.id == "OP-SETIDX2" {
                    let cur = self
                        .env
                        .get(&op.lhs)
                        .cloned()
                        .ok_or_else(|| format!("setidx2 的目标未定义：{}", op.lhs))?;
                    let i = self.scalar(&op.args[0])? as i64;
                    let j = self.scalar(&op.args[1])? as i64;
                    let v = self.scalar(&op.args[2])?;
                    if i < 1 || j < 1
                        || (i as usize) > cur.rows
                        || (j as usize) > cur.cols
                    {
                        return Err(format!(
                            "setidx2 越界：({},{}) / {}x{}",
                            i, j, cur.rows, cur.cols
                        ));
                    }
                    let mut newv = cur.clone();
                    let pos = (i as usize - 1) * newv.cols + (j as usize - 1);
                    if let Some(slot) = newv.data.get_mut(pos) {
                        *slot = v;
                    }
                    self.env.insert(op.lhs.clone(), newv);
                    return Ok(Flow::Next);
                }
                if op.id == "OP-SETIDX" {
                    let v = self.scalar(&op.args[0])?;
                    let k = self.scalar(&op.args[1])? as i64;
                    // **目标未预置**时的回退（R889）。
                    //
                    // 典型形态 `y(2) = 3`：`y` 是**返回值**，而 VM 只预置了
                    // `locals`，从没把 `rets` 放进 env —— 于是这里报
                    // 「setidx 的目标未定义：y」。C 侧没这个问题：生成物
                    // 先 `mlc_array_init(y, …)` 再按下标写。
                    //
                    // 语义上"没写过就读作 0"是对的（MATLAB 里 `y(2)=3` 会让
                    // `y` 变成 `[0 3]`），所以这里按下标**撑开**一个零向量，
                    // 而不是猜一个形状。
                    let cur = match self.env.get(&op.lhs).cloned() {
                        Some(c) => c,
                        // 没写过 ⇒ 按 MATLAB 语义读作 0。
                        // **长度取声明形状**（`rets` 里能查到就用它），因为
                        // "没写过"不等于"只有到下标这么长"：`y` 声明 [3]、
                        // 执行 `y(2)=3` 的结果是 `0 3 0`，不是 `0 3`。
                        None => {
                            let declared = self
                                .rets
                                .iter()
                                .find(|r| r.name == op.lhs)
                                .map(|r| r.shape.iter().product::<i64>().max(1) as usize)
                                .unwrap_or(0);
                            let n = declared.max(k.max(1) as usize);
                            Val::from_vec(vec![0.0; n])
                        }
                    };
                    if k < 1 || (k as usize) > cur.numel() {
                        return Err(format!("setidx 越界：{} / {}", k, cur.numel()));
                    }
                    let k = (k - 1) as usize;
                    let (r, c) = (k % cur.rows.max(1), k / cur.rows.max(1));
                    let mut newv = cur.clone();
                    let pos = r * newv.cols.max(1) + c;
                    if let Some(slot) = newv.data.get_mut(pos) {
                        *slot = v;
                    }
                    self.env.insert(op.lhs.clone(), newv);
                    return Ok(Flow::Next);
                }
                let v = self.eval_op(&op.id, &op.args)?;
                self.env.insert(op.lhs.clone(), v);
                Ok(Flow::Next)
            }
            Stmt::If {
                cond,
                then_body,
                else_body,
                ..
            } => {
                if self.test(cond)? {
                    self.exec_block(then_body)
                } else {
                    self.exec_block(else_body)
                }
            }
            Stmt::While { cond, body, .. } => {
                let mut guard = 0u64;
                while self.test(cond)? {
                    guard += 1;
                    if guard > 1_000_000 {
                        return Err("while 迭代超过 1e6（疑似死循环）".into());
                    }
                    match self.exec_block(body)? {
                        Flow::Break => break,
                        Flow::Continue => continue,
                        Flow::Return => return Ok(Flow::Return),
                        Flow::Next => {}
                    }
                }
                Ok(Flow::Next)
            }
            Stmt::For {
                var,
                from,
                to,
                body,
                ..
            } => {
                let a = self.scalar(from)?;
                let b = self.scalar(to)?;
                let mut k = a;
                let mut guard = 0u64;
                while k <= b + 1e-12 {
                    guard += 1;
                    if guard > 1_000_000 {
                        return Err("for 迭代超过 1e6".into());
                    }
                    self.env.insert(var.clone(), Val::scalar(k));
                    match self.exec_block(body)? {
                        Flow::Break => break,
                        Flow::Continue => { k += 1.0; continue; }
                        Flow::Return => return Ok(Flow::Return),
                        Flow::Next => {}
                    }
                    k += 1.0;
                }
                Ok(Flow::Next)
            }
            Stmt::Break { .. } => Ok(Flow::Break),
            Stmt::Continue { .. } => Ok(Flow::Continue),
            Stmt::Return { .. } => Ok(Flow::Return),
            Stmt::Fail { .. } => Err("MIR 里显式标记了 Fail（该路径不支持）".into()),
            Stmt::Call { lhs, func, args, .. } => {
                // 同 MIR 内的函数链接：绑定形参 → 执行体 → 取第一个返回值。
                let callee = match self.program.iter().find(|k| &k.name == func) {
                    Some(c) => c.clone(),
                    None => {
                        return Err(format!(
                            "调用了不在本 MIR 内的函数：{}（跨文件需要先合到一份 MIR）",
                            func))
                    }
                };
                if self.depth >= MAX_CALL_DEPTH {
                    return Err(format!("调用深度超过 {}（{}）", MAX_CALL_DEPTH, func));
                }
                // 实参值先取出来（取的时候还在调用者的环境里）。
                // **字面量实参**（`scale(a, 2)` 里的 `2`）在环境里没有名字，
                // 必须按数值解析 —— 直接 `unwrap_or_default()` 会得到 0×0，
                // 于是被调方拿到的形参是空数组（实测报「形状不匹配：1x3 vs 0x0」）。
                let actual: Vec<Val> = args
                    .iter()
                    .map(|a| match self.env.get(a).cloned() {
                        Some(v) => v,
                        None => match to_f64(a) {
                            Some(x) => Val::scalar(x),
                            None => Val::default(),
                        },
                    })
                    .collect();

                let saved = std::mem::replace(&mut self.env, HashMap::new());
                for (p, v) in callee.args.iter().zip(actual.into_iter()) {
                    self.env.insert(p.name.clone(), v);
                }
                for l in &callee.locals {
                    self.env.entry(l.name.clone()).or_insert_with(|| Val::scalar(0.0));
                }
                self.depth += 1;
                let r = self.exec_block(&callee.body);
                self.depth -= 1;
                let rets: Vec<Val> = callee
                    .rets
                    .iter()
                    .map(|r| self.env.get(&r.name).cloned().unwrap_or_default())
                    .collect();
                self.env = saved;
                // 被调方里的 `return` 只结束它自己（Flow::Return 在此吞掉）
                r?;
                if let Some(v) = rets.into_iter().next() {
                    self.env.insert(lhs.clone(), v);
                }
                Ok(Flow::Next)
            }
            Stmt::Call2 { lhs, func, args, .. } => {
                // 多返回值：与 `Call` 同一条链接路径，区别只在**写回多个左值**。
                let callee = match self.program.iter().find(|k| &k.name == func) {
                    Some(c) => c.clone(),
                    None => {
                        return Err(format!(
                            "调用了不在本 MIR 内的函数：{}（跨文件需要先合到一份 MIR）",
                            func))
                    }
                };
                if self.depth >= MAX_CALL_DEPTH {
                    return Err(format!("调用深度超过 {}（{}）", MAX_CALL_DEPTH, func));
                }
                let actual: Vec<Val> = args
                    .iter()
                    .map(|a| match self.env.get(a).cloned() {
                        Some(v) => v,
                        None => match to_f64(a) {
                            Some(x) => Val::scalar(x),
                            None => Val::default(),
                        },
                    })
                    .collect();

                let saved = std::mem::replace(&mut self.env, HashMap::new());
                for (p, v) in callee.args.iter().zip(actual.into_iter()) {
                    self.env.insert(p.name.clone(), v);
                }
                for l in &callee.locals {
                    self.env.entry(l.name.clone()).or_insert_with(|| Val::scalar(0.0));
                }
                self.depth += 1;
                let r = self.exec_block(&callee.body);
                self.depth -= 1;
                let rets: Vec<Val> = callee
                    .rets
                    .iter()
                    .map(|r| self.env.get(&r.name).cloned().unwrap_or_default())
                    .collect();
                self.env = saved;
                r?;
                for (name, v) in lhs.iter().zip(rets.into_iter()) {
                    self.env.insert(name.clone(), v);
                }
                Ok(Flow::Next)
            }
            Stmt::Fill {
                name,
                dims,
                value,
                ..
            } => {
                let rows = dims.first().copied().unwrap_or(0).max(0) as usize;
                let cols = dims.get(1).copied().unwrap_or(1).max(0) as usize;
                let v = to_f64(value).ok_or_else(|| format!("fill 的值不是数字：{}", value))?;
                if rows == 0 || cols == 0 {
                    self.env.insert(
                        name.clone(),
                        Val {
                            data: vec![],
                            rows: 1,
                            cols: 0,
                        },
                    );
                } else {
                    self.env.insert(name.clone(), Val::zeros(rows, cols, v));
                }
                Ok(Flow::Next)
            }
        }
    }

    fn test(&self, c: &Cond) -> Result<bool, String> {
        let a = self.scalar(&c.var)?;
        let b = self.scalar(&c.rhs)?;
        Ok(match c.cmp.as_str() {
            "lt" => a < b,
            "le" => a <= b,
            "gt" => a > b,
            "ge" => a >= b,
            "eq" => (a - b).abs() < 1e-12,
            "ne" => (a - b).abs() >= 1e-12,
            other => return Err(format!("未知比较：{}", other)),
        })
    }

    fn scalar(&self, tok: &str) -> Result<f64, String> {
        let v = self.get(tok)?;
        v.data
            .first()
            .copied()
            .ok_or_else(|| format!("空值：{}", tok))
    }

    fn get(&self, tok: &str) -> Result<Val, String> {
        let t = tok.trim();
        if let Some(x) = to_f64(t) {
            return Ok(Val::scalar(x));
        }
        self.env
            .get(t)
            .cloned()
            .ok_or_else(|| format!("未定义的量：{}", t))
    }

    /// 沿第 1 维（列）归约 —— MATLAB 的默认行为。结果是 **1×cols**。
    fn reduce_cols(&self, a: &Val, f: fn(&[f64]) -> f64) -> Val {
        // **沿第一个非单维归约**（MATLAB 规则）：
        // 行向量（rows==1）→ 全部元素归约成一个标量；否则逐列归约。
        // 少了这条，`sum([1 4 9])` 会返回 `1 4 9`（每列只有一个元素），
        // 实测让 `dotp`/`dynsum`/`fir_lp` 等 5 个函数同时算错。
        if a.rows == 1 {
            return Val::scalar(f(&a.data));
        }
        let mut out = Vec::with_capacity(a.cols);
        for c in 0..a.cols {
            let col: Vec<f64> = (0..a.rows).map(|r| a.at(r, c)).collect();
            out.push(f(&col));
        }
        Val::from_vec(out)
    }

    fn eval_op(&self, id: &str, args: &[String]) -> Result<Val, String> {
        let unary = |f: fn(f64) -> f64| -> Result<Val, String> {
            let a = self.get(&args[0])?;
            Ok(Val {
                data: a.data.iter().map(|x| f(*x)).collect(),
                rows: a.rows,
                cols: a.cols,
            })
        };
        let binary = |f: fn(f64, f64) -> f64| -> Result<Val, String> {
            let a = self.get(&args[0])?;
            let b = self.get(&args[1])?;
            a.ew(&b, f)
        };
        match id {
            "OP-ADD" => binary(|x, y| x + y),
            "OP-SUB" => binary(|x, y| x - y),
            "OP-MUL" => binary(|x, y| x * y),
            "OP-DIV" => binary(|x, y| x / y),
            // R1594/P1-8：补齐 Rust 辅助 VM 与 C_IMPLEMENTED 的分派差（test_vm_coverage）。
            "OP-POW" => binary(|x, y| x.powf(y)),
            "OP-EQ" => binary(|x, y| if x == y { 1.0 } else { 0.0 }),
            "OP-NE" => binary(|x, y| if x != y { 1.0 } else { 0.0 }),
            "OP-GT" => binary(|x, y| if x > y { 1.0 } else { 0.0 }),
            "OP-GE" => binary(|x, y| if x >= y { 1.0 } else { 0.0 }),
            "OP-LT" => binary(|x, y| if x < y { 1.0 } else { 0.0 }),
            "OP-LE" => binary(|x, y| if x <= y { 1.0 } else { 0.0 }),
            // MATLAB 数值 & / |：非零为真，结果 0/1
            "OP-AND" => binary(|x, y| if x != 0.0 && y != 0.0 { 1.0 } else { 0.0 }),
            "OP-OR" => binary(|x, y| if x != 0.0 || y != 0.0 { 1.0 } else { 0.0 }),
            // 1 元素包装（R1593）：取第 0 个元素成 1×1
            "OP-SCALAR" => {
                let a = self.get(&args[0])?;
                let v = *a.data.first().ok_or_else(|| "OP-SCALAR 输入为空".to_string())?;
                Ok(Val::scalar(v))
            }
            // 按行求和（R1588）：2-D rows>1 → [rows,1]；行向量 → 标量（总 sum）
            "OP-SUM2" => {
                let a = self.get(&args[0])?;
                if a.rows > 1 {
                    let mut out = Vec::with_capacity(a.rows);
                    for r in 0..a.rows {
                        let mut s = 0.0;
                        for c in 0..a.cols { s += a.at(r, c); }
                        out.push(s);
                    }
                    Ok(Val { data: out, rows: a.rows, cols: 1 })
                } else {
                    Ok(Val::scalar(a.data.iter().sum()))
                }
            }
            "OP-MEAN2" => {
                let a = self.get(&args[0])?;
                if a.rows > 1 {
                    let mut out = Vec::with_capacity(a.rows);
                    for r in 0..a.rows {
                        let mut s = 0.0;
                        for c in 0..a.cols { s += a.at(r, c); }
                        out.push(s / (a.cols as f64));
                    }
                    Ok(Val { data: out, rows: a.rows, cols: 1 })
                } else {
                    let n = a.data.len() as f64;
                    Ok(Val::scalar(a.data.iter().sum::<f64>() / if n > 0.0 { n } else { 1.0 }))
                }
            }
            "OP-RESHAPE" => {
                let a = self.get(&args[0])?;
                let r = self.get(&args[1])?.data.get(0).copied().unwrap_or(0.0) as usize;
                let c = self.get(&args[2])?.data.get(0).copied().unwrap_or(0.0) as usize;
                if r == 0 || c == 0 || r * c != a.data.len() { return Err("reshape dims".into()); }
                Ok(Val { data: a.data, rows: r, cols: c })
            }
            "OP-HILBERTENV" => {
                let a = self.get(&args[0])?;
                let n = a.data.len();
                if n == 0 { return Err("hilbert empty".into()); }
                let pi = std::f64::consts::PI;
                let mut xr = vec![0.0f64; n];
                let mut xi = vec![0.0f64; n];
                for k in 0..n {
                    let mut re = 0.0; let mut im = 0.0;
                    for i in 0..n {
                        let ang = 2.0 * pi * (k as f64) * (i as f64) / (n as f64);
                        re += a.data[i] * ang.cos();
                        im -= a.data[i] * ang.sin();
                    }
                    xr[k] = re; xi[k] = im;
                }
                let mut out = vec![0.0f64; n];
                for i in 0..n {
                    let mut zr = 0.0; let mut zi = 0.0;
                    for k in 0..n {
                        let h = if k == 0 { 1.0 } else if 2 * k < n { 2.0 } else if 2 * k == n { 1.0 } else { 0.0 };
                        if h == 0.0 { continue; }
                        let ang = 2.0 * pi * (k as f64) * (i as f64) / (n as f64);
                        let (c, sn) = (ang.cos(), ang.sin());
                        zr += h * (xr[k] * c - xi[k] * sn);
                        zi += h * (xr[k] * sn + xi[k] * c);
                    }
                    zr /= n as f64; zi /= n as f64;
                    out[i] = (zr * zr + zi * zi).sqrt();
                }
                Ok(Val { data: out, rows: a.rows, cols: a.cols })
            }
            // 一阶差分（R1585）：2-D rows>1 沿行；行向量沿列；单元素拒绝
            "OP-DIFF" => {
                let a = self.get(&args[0])?;
                if a.numel() < 2 {
                    // 与 C/Python VM 一致：单元素 diff 返回空结果（shape [0]），不是错误
                    return Ok(Val { data: vec![], rows: 1, cols: 0 });
                }
                if a.rows > 1 {
                    let mut out = Vec::with_capacity((a.rows - 1) * a.cols);
                    for r in 0..(a.rows - 1) {
                        for c in 0..a.cols {
                            out.push(a.at(r + 1, c) - a.at(r, c));
                        }
                    }
                    Ok(Val { data: out, rows: a.rows - 1, cols: a.cols })
                } else {
                    let mut out = Vec::with_capacity(a.cols - 1);
                    for c in 0..(a.cols - 1) {
                        out.push(a.at(0, c + 1) - a.at(0, c));
                    }
                    Ok(Val { data: out, rows: 1, cols: a.cols - 1 })
                }
            }
            "OP-ABS" => unary(f64::abs),
            "OP-SQRT" => unary(f64::sqrt),
            "OP-LOG10" => unary(f64::log10),
            "OP-SIN" => unary(f64::sin),
            "OP-FLOOR" => unary(f64::floor),
            // ---- R888：补齐 C 运行时已有、VM 缺失的逐元素算子 ----
            // 此前 VM 只分派 40/55 个算子，而 `test_op_arity` 的棘轮只查
            // `C_IMPLEMENTED` —— 于是"两个执行后端覆盖不一致"一直没有红灯。
            // 实测：规模语料跑 VM 时 13 种算子直接报「VM 未实现该算子」。
            "OP-CEIL" => unary(f64::ceil),
            "OP-ROUND" => unary(f64::round),
            "OP-COS" => unary(f64::cos),
            "OP-TAN" => unary(f64::tan),
            "OP-EXP" => unary(f64::exp),
            "OP-LOG" => unary(f64::ln),
            "OP-LOG2" => unary(f64::log2),
            // 判定类：MATLAB 返回逻辑矩阵，本仓统一用 0/1 的 f64 表示
            "OP-ISNAN" => unary(|x| if x.is_nan() { 1.0 } else { 0.0 }),
            "OP-ISINF" => unary(|x| if x.is_infinite() { 1.0 } else { 0.0 }),
            // **`isnumeric` / `isreal` 返回 1×1 标量**，不是逐元素结果。
            //
            // R890 数值比对实测：C 侧（`mlc_pred_f64(a, out, 3|4)`）往 1×1
            // 输出写一个 1，而 VM 我最初写成 `unary(|_| 1.0)`（逐元素），
            // 于是 3 元素的输入算出 `1 1 1` vs C 的 `1` —— 6 个"真不同"里
            // 有 4 个是这一处语义错。
            // MATLAB 的语义确实是标量：`isreal([1 2 3])` 判的是**整体**。
            "OP-ISNUMERIC" => Ok(Val::scalar(1.0)),
            "OP-ISREAL" => Ok(Val::scalar(1.0)),
            // MATLAB `mod` 取**除数**的符号（Rust `%` 取被除数），且 `mod(x,0)=x`
            "OP-MOD" => binary(|x, y| if y == 0.0 { x } else { x - y * (x / y).floor() }),
            // ---- 归约：沿列（MATLAB 默认）----
            "OP-SUM" => Ok(self.reduce_cols(&self.get(&args[0])?, |v| v.iter().sum())),
            "OP-PROD" => Ok(self.reduce_cols(&self.get(&args[0])?, |v| {
                v.iter().product()
            })),
            "OP-MEAN" => Ok(self.reduce_cols(&self.get(&args[0])?, |v| {
                if v.is_empty() {
                    f64::NAN
                } else {
                    v.iter().sum::<f64>() / v.len() as f64
                }
            })),
            "OP-MAX" => Ok(self.reduce_cols(&self.get(&args[0])?, |v| {
                v.iter().cloned().fold(f64::NEG_INFINITY, f64::max)
            })),
            "OP-MIN" => Ok(self.reduce_cols(&self.get(&args[0])?, |v| {
                v.iter().cloned().fold(f64::INFINITY, f64::min)
            })),
            // ---- 谓词/尺寸 ----
            "OP-ISEMPTY" => Ok(Val::scalar(if self.get(&args[0])?.numel() == 0 {
                1.0
            } else {
                0.0
            })),
            // 等差序列 `lo:hi`（步长 1）-> 列向量（R1006）。
            // 与 `OP-COLRANGE` 的列切片语义**不同**（R990 踩过：只按名字像
            // 就复用会把"生成 1..n"编成"取第 1..n 列"）。
            // 参考实现必须与 C 侧 `mlc_op_range` 同语义，否则规模比对里的
            // "真不同"会变成噪音。
            "OP-RANGE" => {
                let lo = self.get(&args[0])?.data[0].round() as i64;
                let hi = self.get(&args[1])?.data[0].round() as i64;
                let mut v: Vec<f64> = Vec::new();
                let mut k = lo;
                while k <= hi {
                    v.push(k as f64);
                    k += 1;
                }
                let n = v.len();
                Ok(Val { data: v, rows: n, cols: 1 })
            }
            "OP-NUMEL" => Ok(Val::scalar(self.get(&args[0])?.numel() as f64)),
            "OP-LENGTH" => {
                let a = self.get(&args[0])?;
                Ok(Val::scalar(a.rows.max(a.cols) as f64))
            }
            "OP-ANY" => Ok(Val::scalar(if self.get(&args[0])?.data.iter().any(|x| *x != 0.0) {
                1.0
            } else {
                0.0
            })),
            "OP-ALL" => Ok(Val::scalar(if self.get(&args[0])?.data.iter().all(|x| *x != 0.0) {
                1.0
            } else {
                0.0
            })),
            "OP-NNZ" => Ok(Val::scalar(
                self.get(&args[0])?
                    .data
                    .iter()
                    .filter(|x| **x != 0.0)
                    .count() as f64,
            )),
            // ---- 尺寸查询 ----
            "OP-SIZE" => {
                let a = self.get(&args[0])?;
                if args.len() >= 2 {
                    let d = self.scalar(&args[1])? as usize;
                    let v = if d == 1 { a.rows } else { a.cols };
                    Ok(Val::scalar(v as f64))
                } else {
                    Ok(Val::from_vec(vec![a.rows as f64, a.cols as f64]))
                }
            }
            "OP-COPY" => self.get(&args[0]),
            // ---- 转置 ----
            "OP-TRANSPOSE" => {
                let a = self.get(&args[0])?;
                let mut data = vec![0.0; a.numel()];
                for r in 0..a.rows {
                    for c in 0..a.cols {
                        data[c * a.rows + r] = a.at(r, c);
                    }
                }
                Ok(Val {
                    data,
                    rows: a.cols,
                    cols: a.rows,
                })
            }
            // ---- 矩阵乘（行向量 × 列向量时退化为内积）----
            "OP-MATMUL" => {
                let a = self.get(&args[0])?;
                let b = self.get(&args[1])?;
                if a.cols != b.rows {
                    return Err(format!(
                        "矩阵乘维度不匹配：{}x{} * {}x{}",
                        a.rows, a.cols, b.rows, b.cols
                    ));
                }
                let mut data = vec![0.0; a.rows * b.cols];
                for r in 0..a.rows {
                    for c in 0..b.cols {
                        let mut acc = 0.0;
                        for k in 0..a.cols {
                            acc += a.at(r, k) * b.at(k, c);
                        }
                        data[r * b.cols + c] = acc;
                    }
                }
                Ok(Val {
                    data,
                    rows: a.rows,
                    cols: b.cols,
                })
            }
            // ---- 相等判定（逐元素全等）----
            "OP-ISEQUAL" | "OP-ISEQUALK" => {
                let a = self.get(&args[0])?;
                let b = self.get(&args[1])?;
                let same = a.numel() == b.numel()
                    && a
                        .data
                        .iter()
                        .zip(&b.data)
                        .all(|(x, y)| (x - y).abs() < 1e-12);
                Ok(Val::scalar(if same { 1.0 } else { 0.0 }))
            }
            // ---- 集合差：a 中不在 b 里的元素，去重升序 ----
            "OP-SETDIFF" => {
                let a = self.get(&args[0])?;
                let b = self.get(&args[1])?;
                let mut out: Vec<f64> = a
                    .data
                    .iter()
                    .cloned()
                    .filter(|x| !b.data.iter().any(|y| (y - x).abs() < 1e-12))
                    .collect();
                out.sort_by(|x, y| x.partial_cmp(y).unwrap_or(std::cmp::Ordering::Equal));
                out.dedup_by(|x, y| (*x - *y).abs() < 1e-12);
                Ok(Val::from_vec(out))
            }
            // ---- 展平：按**列主序**拉成 1×N（MATLAB 的 `A(:)`）----
            "OP-FLATTEN" => {
                let a = self.get(&args[0])?;
                let mut out = Vec::with_capacity(a.numel());
                for c in 0..a.cols {
                    for r in 0..a.rows {
                        out.push(a.at(r, c));
                    }
                }
                Ok(Val::from_vec(out))
            }
            // ---- 按运行期维度造数组：`alloc.fill:dst:m:n:v` ----
            "OP-FILLA" => {
                let m = self.scalar(&args[0])?.max(0.0) as usize;
                let n = self.scalar(&args[1])?.max(0.0) as usize;
                let v = self.scalar(&args[2])?;
                if m == 0 || n == 0 {
                    Ok(Val {
                        data: vec![],
                        rows: 1,
                        cols: 0,
                    })
                } else {
                    Ok(Val::zeros(m, n, v))
                }
            }
            // ---- `find(a cmp b)`：逐元素比较两个数组，返回线性下标 ----
            "OP-FIND2" => {
                let a = self.get(&args[0])?;
                let b = self.get(&args[1])?;
                let sym = cmp_sym(&args[2])?;
                let mut out = Vec::new();
                for c in 0..a.cols.max(b.cols) {
                    for r in 0..a.rows.max(b.rows) {
                        if sym(a.at(r, c), b.at(r, c)) {
                            out.push((r + c * a.rows.max(1) + 1) as f64);
                        }
                    }
                }
                Ok(Val::from_vec(out))
            }
            // ---- `find(cond, n)`：前 n 个满足条件的线性下标 ----
            "OP-FIND3" => {
                let a = self.get(&args[0])?;
                let sym = cmp_sym(&args[1])?;
                let k = self.scalar(&args[2])?;
                let n = self.scalar(&args[3])? as usize;
                let mut out = Vec::new();
                for c in 0..a.cols {
                    for r in 0..a.rows {
                        if sym(a.at(r, c), k) {
                            out.push((r + c * a.rows + 1) as f64);
                            if out.len() >= n {
                                return Ok(Val::from_vec(out));
                            }
                        }
                    }
                }
                Ok(Val::from_vec(out))
            }
            // R1594/P1-8：C 有 OP-IDX2（2-D 逐维边界）；Rust VM 补上否则反推 MIR 报未实现。
            "OP-IDX2" => {
                let a = self.get(&args[0])?;
                let r = self.scalar(&args[1])? as i64;
                let c = self.scalar(&args[2])? as i64;
                if r < 1 || c < 1 || (r as usize) > a.rows || (c as usize) > a.cols {
                    return Err(format!("OP-IDX2 越界：({},{}) / {}x{}", r, c, a.rows, a.cols));
                }
                Ok(Val::scalar(a.at(r as usize - 1, c as usize - 1)))
            }
            // ---- 线性下标：**列主序换算**（与 MATLAB 一致）----
            "OP-INDEX" => {
                let a = self.get(&args[0])?;
                let k = self.scalar(&args[1])? as i64;
                if k < 1 || (k as usize) > a.numel() {
                    return Err(format!("下标越界：{} / {}", k, a.numel()));
                }
                let k = (k - 1) as usize;
                let (r, c) = (k % a.rows, k / a.rows);
                Ok(Val::scalar(a.at(r, c)))
            }
            // ---- 切片（1-based 闭区间，按线性下标）----
            "OP-SLICE" => {
                let a = self.get(&args[0])?;
                let from = self.scalar(&args[1])? as i64;
                let to = self.scalar(&args[2])? as i64;
                let n = a.numel() as i64;
                let (lo, hi) = (from.max(1), to.min(n));
                if lo > hi {
                    return Ok(Val::from_vec(vec![]));
                }
                // 线性区间按列主序取，再还原行主序
                let mut out = Vec::new();
                for k in (lo - 1)..hi {
                    let k = k as usize;
                    out.push(a.at(k % a.rows, k / a.rows));
                }
                Ok(Val::from_vec(out))
            }
            // ---- 行/列切片 ----
            "OP-ROW" => {
                let a = self.get(&args[0])?;
                let r = self.scalar(&args[1])? as usize;
                if r < 1 || r > a.rows {
                    return Err(format!("行越界：{} / {}", r, a.rows));
                }
                let mut out = Vec::with_capacity(a.cols);
                for c in 0..a.cols {
                    out.push(a.at(r - 1, c));
                }
                Ok(Val::from_vec(out))
            }
            "OP-COLRANGE" => {
                let a = self.get(&args[0])?;
                let from = self.scalar(&args[1])? as i64;
                let to_tok = args[2].trim();
                let to = if to_tok == "-1" {
                    a.cols as i64
                } else {
                    self.scalar(to_tok)? as i64
                };
                let (lo, hi) = (from.max(1), to.min(a.cols as i64));
                if lo > hi {
                    return Ok(Val::zeros(a.rows, 0, 0.0));
                }
                let mut out = vec![0.0; a.rows * (hi - lo + 1) as usize];
                for r in 0..a.rows {
                    for (i, c) in (lo..=hi).enumerate() {
                        out[r * (hi - lo + 1) as usize + i] = a.at(r, (c - 1) as usize);
                    }
                }
                Ok(Val {
                    data: out,
                    rows: a.rows,
                    cols: (hi - lo + 1) as usize,
                })
            }
            // ---- 逻辑下标选值（结果变短）----
            "OP-MASK" => {
                let a = self.get(&args[0])?;
                let k = self.scalar(&args[2])?;
                let sym = cmp_sym(&args[1])?;
                Ok(Val::from_vec(
                    a.data.iter().cloned().filter(|x| sym(*x, k)).collect(),
                ))
            }
            // ---- 查找：满足条件的 1-based 线性下标（列主序）----
            "OP-FIND" => {
                let a = self.get(&args[0])?;
                let k = self.scalar(&args[2])?;
                let sym = cmp_sym(&args[1])?;
                let mut out = Vec::new();
                for c in 0..a.cols {
                    for r in 0..a.rows {
                        if sym(a.at(r, c), k) {
                            out.push((r + c * a.rows + 1) as f64);
                        }
                    }
                }
                Ok(Val::from_vec(out))
            }
            // ---- 拼接 ----
            "OP-HCAT" => {
                let a = self.get(&args[0])?;
                let b = self.get(&args[1])?;
                if a.rows != b.rows {
                    return Err("水平拼接行数不同".into());
                }
                let cols = a.cols + b.cols;
                let mut out = Vec::with_capacity(a.rows * cols);
                for r in 0..a.rows {
                    for c in 0..a.cols {
                        out.push(a.at(r, c));
                    }
                    for c in 0..b.cols {
                        out.push(b.at(r, c));
                    }
                }
                Ok(Val {
                    data: out,
                    rows: a.rows,
                    cols,
                })
            }
            "OP-VCAT" => {
                let a = self.get(&args[0])?;
                let b = self.get(&args[1])?;
                if a.cols != b.cols {
                    return Err("竖直拼接列数不同".into());
                }
                let mut data = a.data.clone();
                data.extend(b.data.clone());
                Ok(Val {
                    data,
                    rows: a.rows + b.rows,
                    cols: a.cols,
                })
            }
            other => Err(format!("VM 未实现该算子：{}", other)),
        }
    }
}

enum Flow {
    Next,
    Break,
    Continue,
    Return,
}

fn to_f64(t: &str) -> Option<f64> {
    t.trim().parse::<f64>().ok()
}

/// 掩码/查找的比较码 → 判定函数。**取值来自 C 的 `mlc_mask_test`**。
fn cmp_sym(code: &str) -> Result<fn(f64, f64) -> bool, String> {
    Ok(match code.trim() {
        "0" => |a, b| a > b,
        "1" => |a, b| a >= b,
        "2" => |a, b| a < b,
        "3" => |a, b| a <= b,
        "4" => |a, b| (a - b).abs() < 1e-12,
        "5" => |a, b| (a - b).abs() >= 1e-12,
        o => return Err(format!("未知比较码：{}", o)),
    })
}
