cmake_minimum_required(VERSION 3.20)
project (ModulesTest)

#[[
	语言
#]]
enable_language(C)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

enable_language(CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB SUBDIRS LIST_DIRECTORIES true "${PROJECT_SOURCE_DIR}/*")

foreach(subdir ${SUBDIRS})
    if(NOT IS_DIRECTORY "${subdir}")
        continue()
    endif()
    message(STATUS "全部动态库: ${subdir}")

    add_subdirectory(${subdir})
endforeach()

