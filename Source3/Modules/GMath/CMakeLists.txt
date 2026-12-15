cmake_minimum_required(VERSION 3.20)

include(${PROJECT_SOURCE_DIR}/../../CMakeScripts/Cuda.cmake)
include(${PROJECT_SOURCE_DIR}/../../CMakeScripts/Build.cmake)
include(${PROJECT_SOURCE_DIR}/../../CMakeScripts/MSVC.cmake)

# 必须设置
SetMSVC_MD()

set(CMAKE_CUDA_ARCHITECTURES 120)

project (GMath)

set_property(GLOBAL PROPERTY ${PROJECT_NAME}_INCLUDE_PATH "")
set_property(GLOBAL PROPERTY ${PROJECT_NAME}_LINK_PATH "")
set_property(GLOBAL PROPERTY ${PROJECT_NAME}_LIBRARYS "")

# 链接GCore库
if(NOT TARGET GCore)
    add_subdirectory(${PROJECT_SOURCE_DIR}/../GCore ${CMAKE_CURRENT_BINARY_DIR}/Modules/GCore)
endif ()

# 依赖GCore库
list (APPEND ${PROJECT_NAME}_LIBRARYS GCore)

# 依赖cuda库
#list (APPEND ${PROJECT_NAME}_LIBRARYS cudadevrt cudart_static)

# CUDA
set (USE_CUDA true)
if (${USE_CUDA})
    InitCuda()
endif ()

if (${USE_CUDA})
    list (APPEND ${PROJECT_NAME}_COMPILE_DEFINITIONS "Module_Support_Cuda")
endif ()

set (SRC_LIST "")
file(GLOB_RECURSE SRC_LIST      ${PROJECT_SOURCE_DIR}/*.cpp
        ${PROJECT_SOURCE_DIR}/*.c
        ${PROJECT_SOURCE_DIR}/*.h)

set_source_files_properties(
        ${SRC_LIST}
        PROPERTIES LANGUAGE CUDA
)

# 支持cuda则编译成静态库, 否则动态库.
if (${USE_CUDA})
    # cuda只支持静态库
    CommonBuildStaticLibrary (${PROJECT_NAME})
else ()
    CommonBuildDynamicLibrary (${PROJECT_NAME})
endif ()

# 强制 CUDA 主机部分也用 /MD，避免 LIBCMT 冲突（LNK4098）
if(MSVC)
    SetCuda_MD()
endif()

target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<COMPILE_LANGUAGE:CUDA>:--std=c++17>
)

enable_cuda_rdc (${PROJECT_NAME})