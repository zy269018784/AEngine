function(EnableLangue)
    enable_language(C)
    set(CMAKE_C_STANDARD 11)
    set(CMAKE_C_STANDARD_REQUIRED ON)

    enable_language(CXX)
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)

    message(STATUS "CMAKE_CXX_STANDARD = ${CMAKE_CXX_STANDARD}")
endfunction()

function (AddStaticLibrary TargetName)
    add_library(${TargetName}	 STATIC ${${TargetName}_SRC_LIST})
    target_include_directories (${TargetName}	PUBLIC ${${TargetName}_INCLUDE_PATH})
    target_link_directories (${TargetName}	PUBLIC ${${TargetName}_LINK_PATH})
    target_link_libraries (${TargetName}      PUBLIC ${${TargetName}_LIBRARYS})
    message (STATUS "${TargetName}_INCLUDE_PATH     ${${TargetName}_INCLUDE_PATH}")
    message (STATUS "${TargetName}_LINK_PATH     ${${TargetName}_LINK_PATH}")
    message (STATUS "${TargetName}_LIBRARYS     ${${TargetName}_LIBRARYS}")
endfunction ()

function (AddDynamicLibrary TargetName)
    add_library(${TargetName}	 SHARED ${${TargetName}_SRC_LIST})
    target_include_directories (${TargetName}	PUBLIC ${${TargetName}_INCLUDE_PATH})
    target_link_directories (${TargetName}	PUBLIC ${${TargetName}_LINK_PATH})
    target_link_libraries (${TargetName}      PUBLIC ${${TargetName}_LIBRARYS})
    message (STATUS "${TargetName}_INCLUDE_PATH     ${${TargetName}_INCLUDE_PATH}")
    message (STATUS "${TargetName}_LINK_PATH     ${${TargetName}_LINK_PATH}")
    message (STATUS "${TargetName}_LIBRARYS     ${${TargetName}_LIBRARYS}")
endfunction ()

function (AddExecutable TargetName)
    add_executable(${TargetName} ${${TargetName}_SRC_LIST})
    target_include_directories (${TargetName}	PUBLIC ${${TargetName}_INCLUDE_PATH})
    target_link_directories (${TargetName}	PUBLIC ${${TargetName}_LINK_PATH})
    target_link_libraries (${TargetName}      PUBLIC ${${TargetName}_LIBRARYS})
    message (STATUS "${TargetName}_INCLUDE_PATH     ${${TargetName}_INCLUDE_PATH}")
    message (STATUS "${TargetName}_LINK_PATH     ${${TargetName}_LINK_PATH}")
    message (STATUS "${TargetName}_LIBRARYS     ${${TargetName}_LIBRARYS}")
endfunction ()

function (Setup_SRC_INCLUDE_LINK TargetName)
    # 头文件路径
    set (INCLUDE_PATH "")
    list (APPEND INCLUDE_PATH ${PROJECT_SOURCE_DIR}/../../Modules)

    # 源码文件
    set (SRC_LIST "")
    file(GLOB_RECURSE SRC_LIST      ${PROJECT_SOURCE_DIR}/*.cpp
                                    ${PROJECT_SOURCE_DIR}/*.c
                                    ${PROJECT_SOURCE_DIR}/*.h)

    message (STATUS "PROJECT_SOURCE_DIR ${PROJECT_SOURCE_DIR}")

    # 回传给调用者作用域
    message (STATUS "AAAA ${TargetName}_INCLUDE_PATH  ${${TargetName}_INCLUDE_PATH}")
   # set ((${TargetName}_INCLUDE_PATH  ${INCLUDE_PATH} PARENT_SCOPE)
    list (APPEND ${TargetName}_INCLUDE_PATH  ${INCLUDE_PATH})
    set (${TargetName}_INCLUDE_PATH  ${${TargetName}_INCLUDE_PATH} PARENT_SCOPE)
    message (STATUS "BBBB ${TargetName}_INCLUDE_PATH  ${${TargetName}_INCLUDE_PATH}")
    set(${TargetName}_SRC_LIST      ${SRC_LIST} PARENT_SCOPE)
endfunction ()

function (CommonBuildDynamicLibrary TargetName)
    #[[
        语言
    #]]
    EnableLangue()

    # 设置源码, 头文件路径, 链接路径
    Setup_SRC_INCLUDE_LINK(${TargetName})
    message (STATUS "CCC ${TargetName}_INCLUDE_PATH     ${${TargetName}_INCLUDE_PATH}")
    # 动态库
    AddDynamicLibrary (${TargetName})

    # 增加编译选项
    target_compile_definitions (${TargetName} PUBLIC ${${TargetName}_COMPILE_DEFINITIONS})
endfunction ()


function (CommonBuildStaticLibrary TargetName)
    #[[
        语言
    #]]
    EnableLangue()

    # 设置源码, 头文件路径, 链接路径
    Setup_SRC_INCLUDE_LINK(${TargetName})

    # 动态库
    AddStaticLibrary (${TargetName})

    # 增加编译选项
    target_compile_definitions (${TargetName} PUBLIC ${${TargetName}_COMPILE_DEFINITIONS})
endfunction ()

function (CommonBuildExecutable TargetName)
    #[[
        语言
    #]]
    EnableLangue()

    # 设置源码, 头文件路径, 链接路径
    Setup_SRC_INCLUDE_LINK(${TargetName})

    # 可执行文件
    AddExecutable (${TargetName})

    # 增加编译选项
    target_compile_definitions (${TargetName} PUBLIC ${${TargetName}_COMPILE_DEFINITIONS})
endfunction ()