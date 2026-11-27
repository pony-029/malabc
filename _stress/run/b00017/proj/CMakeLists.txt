cmake_minimum_required(VERSION 3.10)
project(b00017 C)
set(CMAKE_C_STANDARD 99)

# mlc 运行时的位置：-DMLC_RUNTIME=... > 环境变量 > 按常见相对位置猜。
# 少了它，第一次 cmake 就会失败，而错误信息通常只说找不到 mlc.h。
if(NOT DEFINED MLC_RUNTIME AND DEFINED ENV{MLC_RUNTIME})
  set(MLC_RUNTIME "$ENV{MLC_RUNTIME}")
endif()
if(NOT DEFINED MLC_RUNTIME)
  foreach(_cand "${CMAKE_CURRENT_SOURCE_DIR}/../../c_runtime"
                "${CMAKE_CURRENT_SOURCE_DIR}/../c_runtime"
                "${CMAKE_CURRENT_SOURCE_DIR}/c_runtime")
    if(EXISTS "${_cand}/include/mlc.h")
      set(MLC_RUNTIME "${_cand}")
      break()
    endif()
  endforeach()
endif()
if(NOT DEFINED MLC_RUNTIME)
  message(FATAL_ERROR "找不到 mlc 运行时：请用 -DMLC_RUNTIME=<c_runtime 路径> 指定")
endif()

add_library(m2c_gen STATIC src/gen.c
        ${MLC_RUNTIME}/src/mlc_runtime.c
        ${MLC_RUNTIME}/src/mlc_ops.c)
target_include_directories(m2c_gen PUBLIC include)
target_include_directories(m2c_gen PUBLIC ${MLC_RUNTIME}/include)

add_executable(demo src/main.c)
target_link_libraries(demo PRIVATE m2c_gen)

# 生成物自带测试：不依赖 Python，`ctest` 就能验默认输入下的数值。
enable_testing()
add_executable(m2c_selftest src/selftest.c)
target_link_libraries(m2c_selftest PRIVATE m2c_gen)
add_test(NAME default_case COMMAND m2c_selftest)
