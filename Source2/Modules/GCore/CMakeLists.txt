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

project (GCore)


include(${PROJECT_SOURCE_DIR}/../../CMake/Build.cmake)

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

CommonBuildDynamicLibrary (${PROJECT_NAME})

target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<COMPILE_LANGUAGE:CUDA>:--std=c++17>
)

# 强制 CUDA 主机部分也用 /MD，避免 LIBCMT 冲突（LNK4098）
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE
            $<$<COMPILE_LANGUAGE:CUDA>:-Xcompiler=/MD>
    )
endif()