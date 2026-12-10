cmake_minimum_required(VERSION 3.20)
project (GCore)

include(${PROJECT_SOURCE_DIR}/../Cuda.cmake)
include(${PROJECT_SOURCE_DIR}/../Build.cmake)

#[[
	语言
#]]
EnableLangue()

# 设置源码, 头文件路径, 链接路径
Setup_SRC_INCLUDE_LINK(${PROJECT_NAME})
message (STATUS "${PROJECT_NAME}_INCLUDE_PATH     ${${PROJECT_NAME}_INCLUDE_PATH}")
message (STATUS "${PROJECT_NAME}_SRC_LIST         ${${PROJECT_NAME}_SRC_LIST}")

# 动态库
AddDynamicLibrary (${PROJECT_NAME})

# 增加编译选项
target_compile_definitions (${PROJECT_NAME} PUBLIC ${COMPILE_DEFINITIONS})
