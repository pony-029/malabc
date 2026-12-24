# Struct 语义决策记录（Stage6，2026-12-24）

状态：`semantics_decision_record`；归属 `M4`；复评日 `2027-01-25`（2026-12-25 复评：仍无运行时 MATLAB 真值，以下边界与升级条件均不变，仅延期）。

## 已实现并测的语义切片
- `struct()` 标量空/字段值对构造；`struct('a',{1,2})` 结构数组创建显式 `matlabc:UnsupportedSyntax`。
- 字段路径 `s.a=1` / `s.a.b=2` 读写、嵌套 Struct/Cell、值语义别名拷贝（`t=s; t.a=...` 不改 s）。
- 子字段缺失 `MATLAB:nonExistentField`、非 Struct 穿透 `matlabc:TypeError`。
- 字段矩阵索引读写 `s.a(1)` / `s.a(1:2)` / `s.a(i)=v`；字段 Cell 读写删/括号赋值 `s.c(i)=...` / `s.c{i}=[]`；多赋值 cs-list `[a,b]=s.c{1:2}`（输出数不匹配 `MATLAB:TooManyOutputs`）。
- 字段/方法：`isfield`、`fieldnames`、`isstruct`、`class`、`logical`、`disp`、`ValueTree::Struct`。

## 暂不实现、显式边界的语义（避免臆造 MATLAB 行为）
| 语义 | 边界样本 | 错误标识 | 决策依据 |
|---|---|---|---|
| `x=s.c{1:2}` 单输出 cs-list | STRUCT-29 | `matlabc:UnsupportedSyntax` | 多元素花括号列表在单赋值上下文的行为需 MATLAB 真值核对，当前无运行时 oracle |
| `s.c{1:2}={8,7}` 花括号范围赋值 | STRUCT-30 | `matlabc:UnsupportedSyntax` | 与括号赋值 `s.c(1:2)={...}` 语义不同，未核对前不静默近似 |
| 结构数组创建 `struct('a',{1,2})` | STRUCT-01 | `matlabc:UnsupportedSyntax` | 需要 struct array 形状/广播语义，未建模前拒绝 |
| 结构数组索引 `s(1)` | STRUCT-31、STRUCT-37 | `matlabc:UnsupportedSyntax` | 依赖结构数组对象模型 |
| CoreVM Struct/句柄 | STRUCT-05/10/14/19/23/24/37..39、CELLFUN-37..38 | `matlabc:UnsupportedSyntax` | CoreVM 保持 MdArray 栈，边界显式留账 |

## 升级条件
1. 获得可对照的 MATLAB 语义真值（干净室规则下记录行为样本，不复制实现）。
2. 为单输出 cs-list/范围赋值/结构数组补充正反样本并先红后绿。
3. 满足 `docs/UIR_VERILOOM_INTERFACE_DRAFT.md` 的联合前置条件后再评审升级。
