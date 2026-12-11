cmake_minimum_required(VERSION 3.20)
project (GMathTest)

include(${PROJECT_SOURCE_DIR}/../../CMake/Build.cmake)

#list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${PROJECT_SOURCE_DIR}/../../../Modules)
#message (STATUS "${PROJECT_NAME}_INCLUDE_PATH ======  ${${PROJECT_NAME}_INCLUDE_PATH} ")

add_cuda_build_configuration ()

CommonBuildExecutable (${PROJECT_NAME})

enable_cuda_rdc (${PROJECT_NAME})