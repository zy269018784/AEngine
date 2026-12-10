cmake_minimum_required(VERSION 3.20)
project (GMath)

include(${PROJECT_SOURCE_DIR}/../Cuda.cmake)
include(${PROJECT_SOURCE_DIR}/../Build.cmake)


# 链接GCore库
if(NOT TARGET GCore)
    add_subdirectory(${PROJECT_SOURCE_DIR}/../GCore ${CMAKE_CURRENT_BINARY_DIR}/Modules/GCore)
endif ()

# 依赖GCore库
list (APPEND GMath_LIBRARYS GCore)

# 依赖cuda库
list (APPEND GMath_LIBRARYS cudadevrt cudart_static)


# CUDA
set (USE_CUDA true)
if (${USE_CUDA})
    InitCuda()
endif ()

if (${USE_CUDA})
    list (APPEND COMPILE_DEFINITIONS "${PROJECT_NAME}_Support_Cuda")
endif ()
add_cuda_build_configuration ()
#[[
	语言
#]]
EnableLangue()

# 设置源码, 头文件路径, 链接路径
Setup_SRC_INCLUDE_LINK(${PROJECT_NAME})
message (STATUS "${PROJECT_NAME}_INCLUDE_PATH     ${${PROJECT_NAME}_INCLUDE_PATH}")
message (STATUS "${PROJECT_NAME}_SRC_LIST         ${${PROJECT_NAME}_SRC_LIST}")

# 动态库
AddDynamicLibrary (${PROJECT_NAME})

# 增加编译选项
target_compile_definitions (${PROJECT_NAME} PUBLIC ${COMPILE_DEFINITIONS})

enable_cuda_rdc (${PROJECT_NAME})
