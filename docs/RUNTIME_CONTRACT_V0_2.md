# Runtime-Contract v0.2（语言运行时契约；supersedes v0.1 value-kernel-only）

## 1. 边界
`matlabc-rt` = **解析 .m 并解释执行的 MATLAB 兼容语言运行时**。v0.1（当前 `rust/matlabc-rt 0.1.0`）仅是其数值 Value Kernel 原型。
## 2. 输入契约
`Runtime::new(RuntimeConfig)`；`eval_str(&str, EvalMode)`；`eval_file(path)`；`load_module(bytes/path)`；`call(name, args, nargout)`；`repl()`。所有入口返回 `Result<Value/OutputList, RtError>`，错误含 identifier/message/file/line/col/stack；Unsupported 不得降级静默。
## 3. 值/对象契约
动态 `Value` 类型族（double/single/int*/uint*/bool/char/string/complex/cell/struct/function_handle/object/exception）；数组列主序+stride+dims；1-based/end；逻辑/线性/切片索引与删除/扩容；类型提升/舍入/溢出表；COW 数组 + generational Handle Heap + tracing GC。
## 4. 执行/作用域契约
脚本共享 caller workspace；函数/匿名/嵌套闭合词法作用域；nargin/nargout/varargin/varargout；多返回 OutputList；end 上下文显式入栈；try/catch/throw 使用异常表+栈回溯；路径解析顺序与缓存依赖失效。
## 5. IO/能力/并发/安全
fs/env/process/net 仅 capability 授权；stdio sink 可注入；中断协作取消（VM 指令 safepoint）；每 Session 独立 context，无全局可变状态；宿主 FFI 边界仅 Result/C-ABI，panic 不跨边界。
## 6. 版本与兼容
contract 0.2.0；runtime semver；字节码 version+verifier；manifest/runtime policy；任何收紧/扩展必须 bump 版本并给出迁移表；KNOWN_LIMITS 只增有复评日的显式登记，不永久豁免。
