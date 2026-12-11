cmake_minimum_required(VERSION 3.20)
project (GameTest)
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
    set(CMAKE_CUDA_ARCHITECTURES 75)
endif ()

file(GLOB_RECURSE SRC_LIST  ${PROJECT_SOURCE_DIR}/Source/*.cpp
                            ${PROJECT_SOURCE_DIR}/Source/*.c
                            ${PROJECT_SOURCE_DIR}/Source/*.cc
                            ${PROJECT_SOURCE_DIR}/Source/*.h)

message (STATUS "GameTest CMAKE_SOURCE_DIR            ${CMAKE_SOURCE_DIR}")
message (STATUS "GameTest PROJECT_SOURCE_DIR          ${PROJECT_SOURCE_DIR}")
message (STATUS "GameTest CMAKE_CURRENT_SOURCE_DIR 	  ${CMAKE_CURRENT_SOURCE_DIR}")
message (STATUS "GameTest CMAKE_CURRENT_BINARY_DIR    ${CMAKE_CURRENT_BINARY_DIR}")
message (STATUS "GameTest LIBRARY_PATH                ${LIBRARY_PATH}")

if (${USE_CUDA})
    message(STATUS "CUDA_PATH=${CUDA_PATH}")
    message(STATUS "CUDA_TOOLKIT_ROOT_DIR=${CUDA_TOOLKIT_ROOT_DIR}")
    list (APPEND LIBRARYS
            cudadevrt
            cudart_static
    )
endif()

if (${USE_CUDA})
    set_source_files_properties (
            ${PROJECT_SOURCE_DIR}/Source/TestCuda.cpp
            PROPERTIES LANGUAGE CUDA
    )
endif ()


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


if (true)
# 库
if(NOT TARGET GArch)
    add_subdirectory(${PROJECT_SOURCE_DIR}/../../Modules/GArch ${CMAKE_CURRENT_BINARY_DIR}/Modules/GArch)
endif ()

if(NOT TARGET GCG)
    add_subdirectory(${PROJECT_SOURCE_DIR}/../../Modules/GCG ${CMAKE_CURRENT_BINARY_DIR}/Modules/GCG)
endif ()

if(NOT TARGET GDeviceDriver)
   add_subdirectory(${PROJECT_SOURCE_DIR}/../../Modules/GDeviceDriver ${CMAKE_CURRENT_BINARY_DIR}/Modules/GDeviceDriver)
endif ()

if(NOT TARGET GMath)
    add_subdirectory(${PROJECT_SOURCE_DIR}/../../Modules/GMath ${CMAKE_CURRENT_BINARY_DIR}/Modules/GMath)
endif ()

if(NOT TARGET GGame)
    add_subdirectory(${PROJECT_SOURCE_DIR}/../../Modules/GGame ${CMAKE_CURRENT_BINARY_DIR}/Modules/GGame)
endif ()

#if(NOT TARGET GRHI)
#    add_subdirectory(${PROJECT_SOURCE_DIR}/../../Modules/GRHI ${CMAKE_CURRENT_BINARY_DIR}/Modules/GRHI)
#endif ()

if(NOT TARGET GWindow)
    add_subdirectory(${PROJECT_SOURCE_DIR}/../../Modules/GWindow ${CMAKE_CURRENT_BINARY_DIR}/Modules/GWindow)
endif ()

if(NOT TARGET GDatabase)
    add_subdirectory(${PROJECT_SOURCE_DIR}/../../Modules/GDatabase ${CMAKE_CURRENT_BINARY_DIR}/Modules/GDatabase)
endif ()

if(NOT TARGET GProgramming)
    add_subdirectory(${PROJECT_SOURCE_DIR}/../../Modules/GProgramming ${CMAKE_CURRENT_BINARY_DIR}/Modules/GProgramming)
endif ()

if(NOT TARGET GMultimedia)
    add_subdirectory(${PROJECT_SOURCE_DIR}/../../Modules/GMultimedia ${CMAKE_CURRENT_BINARY_DIR}/Modules/GMultimedia)
endif ()

if(NOT TARGET GRenderDependencyGraph)
    add_subdirectory(${PROJECT_SOURCE_DIR}/../../Modules/GRenderDependencyGraph ${CMAKE_CURRENT_BINARY_DIR}/Modules/GRenderDependencyGraph)
endif ()
endif ()
# 头文件路径
#set (INCLUDE_PATH "")
list (APPEND INCLUDE_PATH   ${PROJECT_SOURCE_DIR}/Source)
list (APPEND INCLUDE_PATH   ${PROJECT_SOURCE_DIR}/../../Modules)



set(CMAKE_AUTOMOC ON)                         # 自动处理信号槽等元对象编译[citation:9]
set(CMAKE_AUTORCC ON)                         # 自动处理 .qrc 资源文件[citation:9]
set(CMAKE_AUTOUIC ON)
find_package(Qt6 REQUIRED COMPONENTS Widgets)


# 链接库
set (LIBRARYS "")
list (APPEND LIBRARYS
        GArch
        GCG
        GMath
        GWindow
        GGame
        GDeviceDriver
        GMultimedia
        cuda_build_configuration
)
list (APPEND LIBRARYS		Qt6::Widgets)

message (STATUS "GameTest LIBRARYS ${LIBRARYS}")

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")

add_executable(${PROJECT_NAME} ${SRC_LIST})
target_include_directories (${PROJECT_NAME}	PUBLIC ${INCLUDE_PATH})
target_link_directories (${PROJECT_NAME}	PUBLIC ${LINK_PATH})
target_link_libraries (${PROJECT_NAME} PUBLIC ${LIBRARYS})
#target_compile_options(${PROJECT_NAME} PRIVATE /permissive-)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<$<CONFIG:Release>:$<TARGET_FILE:GArch>>"
        "$<$<CONFIG:Release>:${CMAKE_CURRENT_BINARY_DIR}/Release/$<TARGET_FILE_NAME:GArch>>"
        COMMENT "正在将 GRHI.dll 复制到 Release 目录 (仅 Release 配置)"
)

#add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
#        COMMAND ${CMAKE_COMMAND} -E copy_if_different
#        "$<$<CONFIG:Release>:$<TARGET_FILE:GNetwork>>"
#        "$<$<CONFIG:Release>:${CMAKE_CURRENT_BINARY_DIR}/Release/$<TARGET_FILE_NAME:GNetwork>>"
#        COMMENT "正在将 GNetwork.dll 复制到 Release 目录 (仅 Release 配置)"
#)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<$<CONFIG:Release>:$<TARGET_FILE:GCG>>"
        "$<$<CONFIG:Release>:${CMAKE_CURRENT_BINARY_DIR}/Release/$<TARGET_FILE_NAME:GCG>>"
        COMMENT "正在将 GGame.dll 复制到 Release 目录 (仅 Release 配置)"
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<$<CONFIG:Release>:$<TARGET_FILE:GGame>>"
        "$<$<CONFIG:Release>:${CMAKE_CURRENT_BINARY_DIR}/Release/$<TARGET_FILE_NAME:GGame>>"
        COMMENT "正在将 GGame.dll 复制到 Release 目录 (仅 Release 配置)"
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<$<CONFIG:Release>:$<TARGET_FILE:GDeviceDriver>>"
        "$<$<CONFIG:Release>:${CMAKE_CURRENT_BINARY_DIR}/Release/$<TARGET_FILE_NAME:GDeviceDriver>>"
        COMMENT "正在将 GDeviceDriver.dll 复制到 Release 目录 (仅 Release 配置)"
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<$<CONFIG:Release>:$<TARGET_FILE:GWindow>>"
        "$<$<CONFIG:Release>:${CMAKE_CURRENT_BINARY_DIR}/Release/$<TARGET_FILE_NAME:GWindow>>"
        COMMENT "正在将 GWindow.dll 复制到 Release 目录 (仅 Release 配置)"
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<$<CONFIG:Release>:$<TARGET_FILE:GMultimedia>>"
        "$<$<CONFIG:Release>:${CMAKE_CURRENT_BINARY_DIR}/Release/$<TARGET_FILE_NAME:GMultimedia>>"
        COMMENT "正在将 GMultimedia.dll 复制到 Release 目录 (仅 Release 配置)"
)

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
        COMMENT "正在将 GCore.dll 复制到 Release 目录 (仅 Release 配置)"
)

if (false)
target_compile_definitions(${PROJECT_NAME}  PRIVATE
        __STDC_CONSTANT_MACROS
        __STDC_FORMAT_MACROS
        __STDC_LIMIT_MACROS
)

target_compile_options(${PROJECT_NAME}  PRIVATE
        -fPIC
        -Wall
        -Wno-self-move
)
endif ()

if (CMAKE_SYSTEM_NAME STREQUAL "Windows")
    target_compile_definitions (${PROJECT_NAME} PUBLIC OS_IS_WINDOWS=1)
elseif (CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_compile_definitions (${PROJECT_NAME} PUBLIC OS_IS_LINUX=1)
elseif (CMAKE_SYSTEM_NAME STREQUAL "Android")
    target_compile_definitions (${PROJECT_NAME} PUBLIC OS_IS_ANDROIS=1)
elseif (CMAKE_SYSTEM_NAME STREQUAL "iOS")

elseif (CMAKE_SYSTEM_NAME STREQUAL "Darwin")

elseif (CMAKE_SYSTEM_NAME STREQUAL "QNX")

elseif (CMAKE_SYSTEM_NAME STREQUAL "NintendoSwitch")

elseif (CMAKE_SYSTEM_NAME STREQUAL "Fuchsia")

elseif (CMAKE_SYSTEM_NAME STREQUAL "GGP")

elseif (CMAKE_SYSTEM_NAME STREQUAL "OHOS")

endif ()
