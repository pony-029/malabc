# fusion/ —— 四条演进机制的设计图

> 这三张图是**设计图**：画的是「四条演进机制接进来的位置」，不是现有实现的拓扑。
> 现有实现看 `docs/ARCHITECTURE_MAP.md` 的 14 张登记图；两者的分工与不可混用，
> 见 `docs/DESIGN_AI_ARCH_FUSION.md` §6。
>
> 为什么它们不在 `FLOW_INDEX.json` 里：本站 14 张登记图用旧渲染器 v2 schema
> （`nodes`/`edges` + SVG + `MANIFEST` + 中英双语 + ADR + 术语表），而这三张用新渲染器
> schema（`components` 或 `nodes` 的现代形态）。**两套 schema 不同源**，硬塞进登记表
> 会让 `AD2`（未登记）或 `AD6`/`AD10`（读不懂结构）同时红。合并前必须先做一次
> schema 迁移 —— 那是 `ROUNDS:PLAN v1` 第 47 行的正题。

## 三张图

| 图 | 文件 | 它回答什么 |
|---|---|---|
| F20 接入点总览 | [`20-fusion-overview.html`](20-fusion-overview.html) | 四条机制各插在哪一站；三档判别器如何汇进同一个 Loss |
| F21 一轮对抗闭环 | [`21-fusion-adversarial.html`](21-fusion-adversarial.html) | 从 MIR 到带 `hinge` 的 Loss，再回到「只改一条规则」 |
| F22 加噪幂等 | [`22-fusion-noise-residual.html`](22-fusion-noise-residual.html) | 加噪须改中间态但不改产物（N-1/N-2 串联） |
| F23 计算模型地基 | [`23-fusion-foundation.html`](23-fusion-foundation.html) | 列主序在哪一行断掉；dtype / NaN·Inf / 元数据挂在哪层 |
| F24 残差与位置编码 | [`24-fusion-residual-position.html`](24-fusion-residual-position.html) | Base+Delta 与 R-1/R-2；depth/dist/slot 只做派生 |
| F25 Phase F 六轮路线 | [`25-fusion-roadmap.html`](25-fusion-roadmap.html) | 42–47 的出口判据；判据轮排在 schema 迁移前 |
| F26 判据地图 | [`26-fusion-criteria-map.html`](26-fusion-criteria-map.html) | 四条机制各由哪条判据证明、挂哪道门、反例怎么造 |

## 目录约定

- `specs/<id>.json` —— 图规格（渲染输入，**不是**登记候选）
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
```

改了 `specs/` 的图必须重渲染：回执里的 sha256 是**那一次**的产物，旧 HTML 会与新规格对不上。
