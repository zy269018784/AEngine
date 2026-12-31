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

set(CMAKE_CUDA_ARCHITECTURES 120)

project(CudaTest LANGUAGES CXX CUDA)

# 全局 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# CUDA 标准（.cu 文件用 C++17）
set(CMAKE_CUDA_STANDARD 17)
set(CMAKE_CUDA_STANDARD_REQUIRED ON)

if(NOT TARGET GCore)
    add_subdirectory(${PROJECT_SOURCE_DIR}/../../Modules/GCore ${CMAKE_CURRENT_BINARY_DIR}/Modules/GCore)
endif ()

if(NOT TARGET GMath)
    add_subdirectory(${PROJECT_SOURCE_DIR}/../../Modules/GMath ${CMAKE_CURRENT_BINARY_DIR}/Modules/GMath)
endif ()

if(NOT TARGET GMultiMedia)
    add_subdirectory(${PROJECT_SOURCE_DIR}/../../Modules/GMath ${CMAKE_CURRENT_BINARY_DIR}/Modules/GMultiMedia)
endif ()


find_package(CUDAToolkit)
# 打开CUDA
enable_language (CUDA)
# 设置cuda标准
set (CMAKE_CUDA_STANDARD 17)
set (CMAKE_CUDA_FLAGS "${CMAKE_CUDA_FLAGS} --std=c++17")
# CheckLanguage
include (CheckLanguage)
check_language(CUDA)
if (CMAKE_CUDA_COMPILER)
    message (STATUS "CUDA  found")
else ()
    message (STATUS "CUDA not found")
endif ()
message (STATUS "CMAKE_CUDA_COMPILER            ${CMAKE_CUDA_COMPILER}")
message (STATUS "CMAKE_CUDA_COMPILER_VERSION    ${CMAKE_CUDA_COMPILER_VERSION}")
message (STATUS "CMAKE_CUDA_HOST_COMPILER       ${CMAKE_CUDA_HOST_COMPILER}")
message (STATUS "CMAKE_CUDA_COMPILER_ID         ${CMAKE_CUDA_COMPILER_ID}")
message (STATUS "CMAKE_CUDA_ARCHITECTURES       ${CMAKE_CUDA_ARCHITECTURES}")
message (STATUS "CMAKE_CUDA_STANDARD            ${CMAKE_CUDA_STANDARD}")
message (STATUS "CMAKE_CUDA_EXTENSIONS          ${CMAKE_CUDA_EXTENSIONS}")
message (STATUS "CMAKE_CUDA_RUNTIME_LIBRARY     ${CMAKE_CUDA_RUNTIME_LIBRARY}")


set_source_files_properties (
        ${PROJECT_SOURCE_DIR}/Cuda.cpp
        PROPERTIES LANGUAGE CUDA
)

add_executable(${PROJECT_NAME}
        ${PROJECT_SOURCE_DIR}/Main.cpp
        ${PROJECT_SOURCE_DIR}/Cuda.cpp
        ${PROJECT_SOURCE_DIR}/Mux.cpp
        ${PROJECT_SOURCE_DIR}/FFmpegDemuxDecode.cpp
        ${PROJECT_SOURCE_DIR}/FFmpegDemuxDecode2.cpp
        ${PROJECT_SOURCE_DIR}/DemuxMux.cpp
        ${PROJECT_SOURCE_DIR}/Remux.cpp
        ${PROJECT_SOURCE_DIR}/FFmpegRemux.cpp
        ${PROJECT_SOURCE_DIR}/FFmpegTranscode.cpp
        ${PROJECT_SOURCE_DIR}/FFmpegTranscode2.cpp
        ${PROJECT_SOURCE_DIR}/GMultiMediaTranscode.cpp
        ${PROJECT_SOURCE_DIR}/FFmpegMux.cpp
        ${PROJECT_SOURCE_DIR}/DemuxDecode.cpp
        ${PROJECT_SOURCE_DIR}/DemuxDecodeEncodeMux.cpp
)

target_link_libraries (${PROJECT_NAME} PUBLIC GCore GMath GMultiMedia)

message (STATUS "Source   ${PROJECT_SOURCE_DIR}/Main.cpp")

set_target_properties(${PROJECT_NAME} PROPERTIES
        CUDA_SEPARABLE_COMPILATION ON
)
# 目标级属性
set_target_properties(${PROJECT_NAME} PROPERTIES
        CUDA_STANDARD 17
        CUDA_STANDARD_REQUIRED ON
)

# 强制 CUDA 主机部分也用 /MD，避免 LIBCMT 冲突（LNK4098）
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE
            $<$<COMPILE_LANGUAGE:CUDA>:-Xcompiler=/MD>
    )
endif()

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<$<CONFIG:Release>:$<TARGET_FILE:GCore>>"
        "$<$<CONFIG:Release>:${CMAKE_CURRENT_BINARY_DIR}/Release/$<TARGET_FILE_NAME:GCore>>"
        COMMENT "正在将 GCore.dll 复制到 Release 目录 (仅 Release 配置)"
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<$<CONFIG:Release>:$<TARGET_FILE:GMultiMedia>>"
        "$<$<CONFIG:Release>:${CMAKE_CURRENT_BINARY_DIR}/Release/$<TARGET_FILE_NAME:GMultiMedia>>"
        COMMENT "正在将 GMultiMedia.dll 复制到 Release 目录 (仅 Release 配置)"
)


add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<$<CONFIG:Release>:$<TARGET_FILE:GMath>>"
        "$<$<CONFIG:Release>:${CMAKE_CURRENT_BINARY_DIR}/Release/$<TARGET_FILE_NAME:GMath>>"
        COMMENT "正在将 GMath.dll 复制到 Release 目录 (仅 Release 配置)"
)
