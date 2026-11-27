# b00044（由 m2c 生成）

## 构建与自测

```bash
# mlc 运行时：不传会自动按 ../../c_runtime 等位置猜
cmake -S . -B build -DMLC_RUNTIME=<path-to>/c_runtime
cmake --build build
ctest --test-dir build --output-on-failure
```

### 找不到 c_runtime 时

```bash
# 在 matlabc 仓库里找它的位置
find .. -maxdepth 4 -name c_runtime -type d 2>/dev/null | head -1
# Windows PowerShell: Get-ChildItem -Recurse -Directory -Filter c_runtime
```

也可以用环境变量：`MLC_RUNTIME=/path/to/c_runtime cmake -S . -B build`

### 不用 CMake 时（直接 gcc/clang）

**先看 `src/sources.txt`** —— 它列出了编译单位，分三组：

| 组 | 含义 |
| --- | --- |
| `[lib]` | 库：只有 `src/gen.c`（unity 文件） |
| `[app]` | 演示入口 `src/main.c` |
| `[test]` | 自测入口 `src/selftest.c`（与 `[app]` **二选一**） |

两条铁律：

1. `src/gen/*.c` **不要单独编译** —— 它们已被 `src/gen.c` 以 `#include` 引入，再编一次就是 `multiple definition`。
2. `main.c` 与 `selftest.c` **不能同时链接** —— 两个都定义 `main()`。

```bash
# 只编 [lib] + [app]
gcc -std=c99 -O1 -I include -I <path-to>/c_runtime/include \
    src/gen.c src/main.c \
    <path-to>/c_runtime/src/mlc_runtime.c \
    <path-to>/c_runtime/src/mlc_ops.c -o demo
```

## 跑一遍看数值

```bash
./build/demo                 # 默认输入（a[i] = i+1）
./build/demo fixture.txt     # 夹具输入：按参数名给值
```

夹具样例就在本目录：`fixture.example.txt`（复制改名即可）。

夹具格式（每行一个参数）：

```text
x = 10 20 30
i = 3
```

## 这些文件是生成的

| 文件 | 来源 |
| --- | --- |
| `src/gen.c` / `include/*.h` | MIR 发射 |
| `src/main.c` / `src/selftest.c` | 演示入口与自测 |
| `CMakeLists.txt` | 构建脚本 |

**勿手改**：改 `.m` 再重新生成，否则下次生成会覆盖。
