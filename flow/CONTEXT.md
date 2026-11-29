# 上下文快照 · malabc

<!-- context.head: 61cb58364821 -->
<!-- 由 tools/context_digest.py 现产；数字全部来自 flow/*.json，勿手改 -->

**一句话**：把「读代码」变成工作台 —— 四语言静态分析 + MATLAB→C 确定性翻译，每条结论都有判据、每个判据都有对手方。

## 一、现在在哪（全部现算）

| 读数 | 值 |
|---|---|
| 门禁 | 45/48 |
| ANE 规范 | 7/7 条可机检全绿 |
| 大脑 | 87 条（已修 34 / 未闭 53） |
| 全流程压测 | 1,000,000 次 · 6668 次/秒 · full 96.9% · HIR 96.9% |
| 转换后可运行 | VM⇄C 6036/6036 |
| 完成度 | done 2 / partial 4 / gap 1 |

## 二、七个能力域（谁 done、谁 partial、缺什么）

| 域 | 状态 | 读数 | 缺 |
|---|---|---|---|
| 四语言静态分析 | **partial** | 56 yes / 4 no（均有裁决）/ 8 na | 4 格 no 已裁决（defer + 复评条件），待复评 |
| MATLAB → C 翻译 | **partial** | full 96.9% · HIR 96.9% | KNOWN_LIMITS：1204 个函数按设计被整函数拒绝（struct/cell/方法） |
| C 运行时 + Rust 发射器 | **gap** | 门未全绿 | 门禁有红：['check_generated_compiles.py', 'check_tool_selftests.py', 'check_tool_selftests.py(selftest)'] |
| 编辑器（LSP + VSIX） | **partial** | VSIX 2.4.8 | — |
| 大脑与规范 | **partial** | ANE 7/7 · 经验 87 条 · 复现 31/34 | 复现覆盖 31/34 已修（91%） |
| 全链路可视与可观测 | **done** | 控制台 有 · 图 16 张 · 历史 159 点 | — |
| 转换后可运行（数值对拍） | **done** | VM⇄C 6036/6036（100.0%） | — |

## 三、下一步（手写，每轮更新）

1. 建 `scripts/dash_api.py`（/api/state 供 web 用），判据=web 与 dashboard 六个数逐字相同
2. to_mir 余下热点（自身 21% + startswith 7%）：先做实验再改，目标 9k 次/秒
3. 复现覆盖 80%→100%（还剩 5 条已修没有复现）
4. JS 那 4 格：给「类/实体」写一次性实现评估（工时 + 判据），不写代码
5. `.git` 119 MB：**到期 R1320** —— 要么批准 filter-repo，要么到期时明确接受并销账
6. CONTEXT 的 `step` 改成「按内容认领」（序号会随重写漂移，现在会指错行）

## 四、不变量（破了就是这一轮白做）

- `close()` 严格最后：任何收尾动作都不许早于状态落盘
- 门只能加、不能悄悄减；新增一门必须同步 README 两侧与门数
- 判据要两向：坏样本必须红，好样本必须绿
- 报读数必须带分母；没有分母的「全」不可证伪
- 零外链、零 JS（报告与站点）；图用内联 SVG
- Python 3.6.5 兼容（check_py36_clean）
- 手写物 CRLF、生成物 LF（check_eol_convention）
- 会话交接只看 flow/CONTEXT.md；它过期就是红的

## 五、30 秒上手

```
python tools/check_all.py            # 48 道门（约 9 分钟；含 50k 压测小跑）
python tools/dashboard.py            # 一页控制台 -> flow/dashboard.html
python tools/brain.py status         # 大脑 + ANE 读数
python tools/completion_audit.py     # 完成度七域
python tools/context_digest.py       # 刷新本页（每轮收尾必跑）
```

> 会话被截断时：**先读这一页**，再按「下一步」第一条继续。
