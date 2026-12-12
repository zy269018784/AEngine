cmake_minimum_required(VERSION 3.20)

# 关键：CMP0091 必须在 project() 之前设为 NEW，
# 否则 CMAKE_MSVC_RUNTIME_LIBRARY 不生效
if(POLICY CMP0091)
    cmake_policy(SET CMP0091 NEW)
endif()

# 统一 C++ 运行时库：Release 用 /MD，Debug 用 /MDd
if(MSVC)
    # Added in version 3.15.
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
    #set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

project (GMath)

include(${PROJECT_SOURCE_DIR}/../../CMake/Cuda.cmake)
include(${PROJECT_SOURCE_DIR}/../../CMake/Build.cmake)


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
    list (APPEND ${PROJECT_NAME}_COMPILE_DEFINITIONS "Module_Support_Cuda")
endif ()

add_cuda_build_configuration ()

set (SRC_LIST "")
file(GLOB_RECURSE SRC_LIST      ${PROJECT_SOURCE_DIR}/*.cpp
        ${PROJECT_SOURCE_DIR}/*.c
        ${PROJECT_SOURCE_DIR}/*.h)

set_source_files_properties(
        ${SRC_LIST}
        PROPERTIES LANGUAGE CUDA
)

CommonBuildDynamicLibrary (${PROJECT_NAME})

enable_cuda_rdc (${PROJECT_NAME})

target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<COMPILE_LANGUAGE:CUDA>:--std=c++17>
)

# 强制 CUDA 主机部分也用 /MD，避免 LIBCMT 冲突（LNK4098）
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE
            $<$<COMPILE_LANGUAGE:CUDA>:-Xcompiler=/MD>
    )
endif()