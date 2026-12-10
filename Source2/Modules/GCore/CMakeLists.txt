cmake_minimum_required(VERSION 3.20)
project (GCore)

include(${PROJECT_SOURCE_DIR}/../Build.cmake)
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


message (STATUS "---------------- ${${PROJECT_NAME}_COMPILE_DEFINITIONS} ")
if (HAVE__ALIGNED_MALLOC)
    list (APPEND ${PROJECT_NAME}_COMPILE_DEFINITIONS "GCore_HAVE__ALIGNED_MALLOC")
    message (STATUS "GCore_HAVE__ALIGNED_MALLOC")
elseif (HAVE_POSIX_MEMALIGN)
    list (APPEND ${PROJECT_NAME}_COMPILE_DEFINITIONS "GCore_HAVE_POSIX_MEMALIGN")
    message (STATUS "GCore_HAVE_POSIX_MEMALIGN")
else ()
    message (SEND_ERROR "Unable to find a way to allocate aligned memory")
endif ()

CommonBuild (${PROJECT_NAME})
