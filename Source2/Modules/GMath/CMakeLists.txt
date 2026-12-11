cmake_minimum_required(VERSION 3.20)
project (GMath)

include(${PROJECT_SOURCE_DIR}/../../CMake/Cuda.cmake)
include(${PROJECT_SOURCE_DIR}/../../CMake/Build.cmake)

if(POLICY CMP0091)
    cmake_policy(SET CMP0091 NEW)
endif()
if(MSVC)
    # Release 用 /MD，Debug 用 /MDd
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
endif()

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

CommonBuildDynamicLibrary (${PROJECT_NAME})

enable_cuda_rdc (${PROJECT_NAME})

target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<COMPILE_LANGUAGE:CUDA>:--std=c++17>
)