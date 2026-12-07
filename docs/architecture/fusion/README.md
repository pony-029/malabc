# fusion/ —— 四条演进机制的设计图

> 这三张图是**设计图**：画的是「四条演进机制接进来的位置」，不是现有实现的拓扑。
> 现有实现看 `docs/ARCHITECTURE_MAP.md` 的 14 张登记图；两者的分工与不可混用，
> 见 `docs/DESIGN_AI_ARCH_FUSION.md` §6。
>
> **现在的状态（2026-12-07，全部完成）**：20 / 21 / 22 / 23 / 24 / 25 / 26 **七张全部迁进主登记表**
> （`FLOW_INDEX.json` 21 条 = 原 14 条 + 这七条），中文 SVG、英文 SVG、`MANIFEST` 哈希、ADR 挂接齐备，
> AD1–AD11 全绿。**本目录只保留"设计过程"证据**（旧 schema 的 `specs/` 与四道闸回执），
> 登记面以 `docs/architecture/candidates|html|svg` 为准。
>
> 以下为迁移过程中的历史记录：21 / 22 / 24 / 25 四张**已经迁进主登记表**
> （`FLOW_INDEX.json` 对应条目，含中文 SVG、英文 SVG、`MANIFEST` 哈希、ADR 挂接），
> 两份 README 里各有一行入口，AD1–AD11 全绿。
>
> 20 / 23 / 26 三张仍是**设计图**：它们是 `architecture` 类型（`components` 结构），
> 新渲染器不接受 v2 写法的 architecture 图，改成 workflow 会把"分区带"压成"泳道行"、
> 丢掉分组语义。要么等 v2 渲染器回来，要么接受一次语义降级 —— 第 47 轮再决定。
>
> 迁移配方（已跑通四次）：`specs/<id>.json` → `candidates/<id>.json`（加 `meta.output`）
> → `finalize workflow` → `export_arch_svg.py --all` → `en/candidates/<id>.json`
> → `build_arch_svg_en.py` → `FLOW_INDEX` 加条目 → 架构 README 加一行。

## 三张图

| 图 | 文件 | 它回答什么 |
|---|---|---|
| F20 接入点总览 | [`20-fusion-overview.html`](20-fusion-overview.html) | 四条机制各插在哪一站；三档判别器如何汇进同一个 Loss（设计图，未登记） |
| F21 一轮对抗闭环 | [`21-fusion-adversarial.html`](21-fusion-adversarial.html) | 从 MIR 到带 `hinge` 的 Loss，再回到「只改一条规则」 |
| F22 加噪幂等 | [`22-fusion-noise-residual.html`](22-fusion-noise-residual.html) | 加噪须改中间态但不改产物（N-1/N-2 串联） |
| F23 计算模型地基 | [`23-fusion-foundation.html`](23-fusion-foundation.html) | 列主序在哪一行断掉；dtype / NaN·Inf / 元数据挂在哪层（设计图，未登记） |
| F24 残差与位置编码 | [`24-fusion-residual-position.html`](24-fusion-residual-position.html) | Base+Delta 与 R-1/R-2；depth/dist/slot 只做派生 |
| F25 Phase F 六轮路线 | [`25-fusion-roadmap.html`](25-fusion-roadmap.html) | 42–47 的出口判据；判据轮排在 schema 迁移前 |
| F26 判据地图 | [`26-fusion-criteria-map.html`](26-fusion-criteria-map.html) | 四条机制各由哪条判据证明、挂哪道门、反例怎么造（设计图，未登记） |

## `08-fix-loop` 的迁移（2026-12-08）

主表里的 `08-fix-loop` 已从 **v2 `lifecycle`**（`lanes`/`states[].col·width`）迁到 **v3**
（`mainPath` + `states[].type·step` + `transitions[].id`）。所以：

* **改它请改 `docs/architecture/candidates/08-fix-loop.json`**（登记面），不要再改这里；
* `fusion/specs/` 下没有 `08` 的设计版（它本来就在登记面里）；
* 迁移后英文侧去掉了 `meta.repository`（`states` 已无 `sources`，两者必须同时存在或同时缺席）。

## 目录约定

- `specs/<id>.json` —— **只读存档**：设计阶段用旧 schema 写在这里，登记面已迁到
  `docs/architecture/candidates/`。现在这里留 **7 张**（20–26），
  而 `08-fix-loop` 本来就在登记面、没有设计版。改图**只改 candidates 那份**，
  改这里不会生效（白改一轮）。
- `<id>.html` —— 自足可交互产物（带 Live/Still）
- `<id>.finalize.json` / `.finalize-summary.json` / `.browser-check.json` / `.delivery.json`
  —— 四道闸的回执（validate / deliver / check / browser-check）

## 重渲染

```bash
node <archify>/bin/archify.mjs finalize architecture specs/20-fusion-overview.json 20-fusion-overview.html --quality showcase --json
node <archify>/bin/archify.mjs finalize workflow     specs/21-fusion-adversarial.json 21-fusion-adversarial.html --quality showcase --json
node <archify>/bin/archify.mjs finalize workflow     specs/22-fusion-noise-residual.json 22-fusion-noise-residual.html --quality showcase --json
node <archify>/bin/archify.mjs finalize architecture specs/23-fusion-foundation.json 23-fusion-foundation.html --quality showcase --json
node <archify>/bin/archify.mjs finalize workflow     specs/24-fusion-residual-position.json 24-fusion-residual-position.html --quality showcase --json
node <archify>/bin/archify.mjs finalize workflow     specs/25-fusion-roadmap.json 25-fusion-roadmap.html --quality showcase --json
node <archify>/bin/archify.mjs finalize architecture specs/26-fusion-criteria-map.json 26-fusion-criteria-map.html --quality showcase --json
node <archify>/bin/archify.mjs finalize lifecycle    ../candidates/08-fix-loop.json ../html/08-fix-loop.html --repo-root . --quality showcase --json
```

改了 `specs/` 的图必须重渲染：回执里的 sha256 是**那一次**的产物，旧 HTML 会与新规格对不上。
