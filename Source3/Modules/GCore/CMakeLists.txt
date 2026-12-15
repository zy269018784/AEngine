cmake_minimum_required(VERSION 3.20)

include(${PROJECT_SOURCE_DIR}/../../CMakeScripts/Cuda.cmake)
include(${PROJECT_SOURCE_DIR}/../../CMakeScripts/Build.cmake)
include(${PROJECT_SOURCE_DIR}/../../CMakeScripts/MSVC.cmake)

# 必须设置
SetMSVC_MD()

project (GCore)

set_property(GLOBAL PROPERTY ${PROJECT_NAME}_INCLUDE_PATH "")
set_property(GLOBAL PROPERTY ${PROJECT_NAME}_LINK_PATH "")
set_property(GLOBAL PROPERTY ${PROJECT_NAME}_LIBRARYS "")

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
    list (APPEND ${PROJECT_NAME}_COMPILE_DEFINITIONS "GCore_HAVE__ALIGNED_MALLOC")
elseif (HAVE_POSIX_MEMALIGN)
    list (APPEND ${PROJECT_NAME}_COMPILE_DEFINITIONS "GCore_HAVE_POSIX_MEMALIGN")
else ()
    message (SEND_ERROR "Unable to find a way to allocate aligned memory")
endif ()

# CUDA
set (USE_CUDA true)
if (${USE_CUDA})
    InitCuda()
endif ()

if (${USE_CUDA})
    list (APPEND ${PROJECT_NAME}_COMPILE_DEFINITIONS "Module_Support_Cuda")
endif ()

# 依赖cuda库
list (APPEND ${PROJECT_NAME}_LIBRARYS  cudart)

CommonBuildDynamicLibrary (${PROJECT_NAME})

target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<COMPILE_LANGUAGE:CUDA>:--std=c++17>
)

# 强制 CUDA 主机部分也用 /MD，避免 LIBCMT 冲突（LNK4098）
if(MSVC)
    SetCuda_MD()
endif()