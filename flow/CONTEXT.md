# 上下文快照 · malabc

<!-- context.head: b014942d52d6 -->
<!-- 由 tools/context_digest.py 现产；数字全部来自 flow/*.json，勿手改 -->

**一句话**：把「读代码」变成工作台 —— 四语言静态分析 + MATLAB→C 确定性翻译，每条结论都有判据、每个判据都有对手方。

## 一、现在在哪（全部现算）

| 读数 | 值 |
|---|---|
| 门禁 | 48/48 |
| ANE 规范 | 7/7 条可机检全绿 |
| 大脑 | 79 条（已修 25 / 未闭 54） |
| 全流程压测 | 1,000,000 次 · 7343 次/秒 · full 96.9% · HIR 96.9% |
| 转换后可运行 | VM⇄C 6036/6036 |
| 完成度 | done 3 / partial 4 / gap 0 |

## 二、七个能力域（谁 done、谁 partial、缺什么）

| 域 | 状态 | 读数 | 缺 |
|---|---|---|---|
| 四语言静态分析 | **partial** | 56 yes / 4 no（均有裁决）/ 8 na | 4 格 no 已裁决（defer + 复评条件），待复评 |
| MATLAB → C 翻译 | **partial** | full 96.9% · HIR 96.9% | KNOWN_LIMITS：1204 个函数按设计被整函数拒绝（struct/cell/方法） |
| C 运行时 + Rust 发射器 | **done** | C 工程 50/50 编译 | — |
| 编辑器（LSP + VSIX） | **done** | VSIX 2.4.8 | — |
| 大脑与规范 | **partial** | ANE 7/7 · 经验 79 条 · 复现 20/25 | 复现覆盖 20/25 已修（80%） |
| 全链路可视与可观测 | **partial** | 控制台 有 · 图 16 张 · 历史 145 点 | web/ 依赖的 scripts/dash_api.py 缺失（React 控制台跑不起来） |
| 转换后可运行（数值对拍） | **done** | VM⇄C 6036/6036（100.0%） | — |

## 三、下一步（手写，每轮更新）

1. 把复现覆盖率从 3/22 补到 ≥50%（每条已修都要有一条此刻会重跑的复现）
2. 给压测小跑加「每个形状至少 1 条 full」断言，防整批静默消失  ✅（上一轮已完成）
3. 控制台加「修复复现」面板：贴出案例与它当初红的样子
4. `to_mir` 是当前最大热点（76µs/次），先 profile 再决定缓存还是改词法
5. 给分析器补 4 个 `no` 能力的证据（parity 记分牌里唯一还红的地方）
6. 历史瘦身（filter-repo）等你拍板；否则接受 119 MB 的 .git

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
