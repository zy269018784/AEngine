cmake_minimum_required(VERSION 3.20)
project (GCore)

#[[
	语言
#]]
enable_language(C)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

enable_language(CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# CUDA
set (USE_CUDA true)
if (${USE_CUDA})
    find_package(CUDAToolkit)
    enable_language (CUDA)
    set (CMAKE_CUDA_STANDARD 17)
    # CheckLanguage
    include (CheckLanguage)
    check_language(CUDA)
    if (CMAKE_CUDA_COMPILER)
        message (STATUS "CUDA  found")
    else ()
        message (STATUS "CUDA not found")
    endif ()
    list (APPEND COMPILE_DEFINITIONS "Module_Support_Cuda")
endif ()

# 检查编译选项
include (CheckIncludeFiles)

include (CheckCXXSourceCompiles)
check_cxx_source_compiles ( "
#include <malloc.h>
int main() { void * ptr = _aligned_malloc(1024, 32); }
" HAVE__ALIGNED_MALLOC )

check_cxx_source_compiles ( "
#include <stdlib.h>
int main() {
  void *ptr;
  posix_memalign(&ptr, 32, 1024);
} " HAVE_POSIX_MEMALIGN )

if (HAVE__ALIGNED_MALLOC)
    list (APPEND COMPILE_DEFINITIONS "RENDER_HAVE__ALIGNED_MALLOC")
elseif (HAVE_POSIX_MEMALIGN)
    list (APPEND COMPILE_DEFINITIONS "RENDER_HAVE_POSIX_MEMALIGN")
else ()
    message (SEND_ERROR "Unable to find a way to allocate aligned memory")
endif ()

# 清空SRC_LIST, INCLUDE_PATH
set (SRC_LIST "")
set (INCLUDE_PATH "")

# 头文件路径
list (APPEND INCLUDE_PATH ${PROJECT_SOURCE_DIR}/..)

# 源码文件
file(GLOB_RECURSE MODULE_SRC_LIST       ${PROJECT_SOURCE_DIR}/*.cpp
        ${PROJECT_SOURCE_DIR}/*.c
        ${PROJECT_SOURCE_DIR}/*.h)
list (APPEND SRC_LIST ${MODULE_SRC_LIST})

if (${USE_CUDA})
    message(STATUS "CUDA_PATH=${CUDA_PATH}")
    message(STATUS "CUDA_TOOLKIT_ROOT_DIR=${CUDA_TOOLKIT_ROOT_DIR}")
    list (APPEND LIBRARYS
            cudadevrt
            cudart_static
    )
endif()

if (${USE_CUDA})
    if(NOT TARGET cuda_build_configuration)
        add_library (cuda_build_configuration INTERFACE)
        target_compile_options (
                cuda_build_configuration
                INTERFACE
                "$<$<COMPILE_LANGUAGE:CUDA>:--use_fast_math;--expt-relaxed-constexpr;--extended-lambda;--forward-unknown-to-host-compiler>"
                "$<$<COMPILE_LANGUAGE:CUDA>:$<IF:$<AND:$<CONFIG:Debug>,$<NOT:$<BOOL:$<TARGET_PROPERTY:CUDA_PTX_COMPILATION>>>>,-G;-g,-lineinfo;-maxrregcount;128>>"
        )

        get_target_property (v1 cuda_build_configuration INTERFACE_COMPILE_OPTIONS)
        message (STATUS "cuda_build_configuration ${v1}")
    endif()
endif ()

# 动态库
add_library(${PROJECT_NAME}	 SHARED ${SRC_LIST})
target_include_directories (${PROJECT_NAME}	PUBLIC ${INCLUDE_PATH})
target_link_directories (${PROJECT_NAME}	PUBLIC ${LINK_PATH})
#target_link_libraries (${PROJECT_NAME} PUBLIC ${LIBRARYS})

if (false)
    add_library(${PROJECT_NAME}-Static	 ${SRC_LIST})
    target_include_directories (${PROJECT_NAME}-Static	PUBLIC ${INCLUDE_PATH})
    target_link_directories (${PROJECT_NAME}-Static	PUBLIC ${LINK_PATH})
    target_link_libraries (${PROJECT_NAME}-Static PUBLIC ${LIBRARYS})
endif ()

if (${USE_CUDA})
    target_link_libraries(${PROJECT_NAME} ${LIBRARYS} $<$<BOOL:PBRT_CUDA_ENABLED>:cuda_build_configuration>)
    set_property(TARGET ${PROJECT_NAME} PROPERTY CUDA_SEPARABLE_COMPILATION ON)
    set_target_properties(${PROJECT_NAME} PROPERTIES CUDA_RESOLVE_DEVICE_SYMBOLS ON)
endif ()

# 增加编译选项
target_compile_definitions (${PROJECT_NAME} PUBLIC ${COMPILE_DEFINITIONS})
