cmake_minimum_required(VERSION 3.20)

include(${PROJECT_SOURCE_DIR}/../../CMakeScripts/Cuda.cmake)
include(${PROJECT_SOURCE_DIR}/../../CMakeScripts/Build.cmake)
include(${PROJECT_SOURCE_DIR}/../../CMakeScripts/MSVC.cmake)

# 必须设置
SetMSVC_MD()

set(CMAKE_CUDA_ARCHITECTURES 120)

project (GMathTest)

# CUDA
set (USE_CUDA true)
if (${USE_CUDA})
    InitCuda()
endif ()

if (${USE_CUDA})
    list (APPEND ${PROJECT_NAME}_COMPILE_DEFINITIONS "Module_Support_Cuda")
endif ()

#[[
if(NOT TARGET GMath)
    add_subdirectory(${PROJECT_SOURCE_DIR}/../../Modules/GMath ${CMAKE_CURRENT_BINARY_DIR}/Modules/GMath)
endif ()
]]

list (APPEND ${PROJECT_NAME}_LIBRARYS
        cudadevrt
        cudart_static
        GMath
        GCore
        cuda_build_configuration
)

set_source_files_properties (
        ${PROJECT_SOURCE_DIR}/Cuda.cpp
        PROPERTIES LANGUAGE CUDA
)

add_cuda_build_configuration ()

CommonBuildExecutable (${PROJECT_NAME})

enable_cuda_rdc (${PROJECT_NAME})

#[[
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "$<$<CONFIG:Release>:$<TARGET_FILE:GCore>>"
    "$<$<CONFIG:Release>:${CMAKE_CURRENT_BINARY_DIR}/Release/$<TARGET_FILE_NAME:GCore>>"
    COMMENT "正在将 GCore.dll 复制到 Release 目录 (仅 Release 配置)"
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "$<$<CONFIG:Release>:$<TARGET_FILE:GMath>>"
    "$<$<CONFIG:Release>:${CMAKE_CURRENT_BINARY_DIR}/Release/$<TARGET_FILE_NAME:GMath>>"
    COMMENT "正在将 GMath.dll 复制到 Release 目录 (仅 Release 配置)"
)
]]


target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<COMPILE_LANGUAGE:CUDA>:--std=c++17>
)

set_target_properties(GMathTest PROPERTIES
        CUDA_RUNTIME_LIBRARY Static
)