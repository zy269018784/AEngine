cmake_minimum_required(VERSION 3.20)

include(${PROJECT_SOURCE_DIR}/../../CMakeScripts/Cuda.cmake)
include(${PROJECT_SOURCE_DIR}/../../CMakeScripts/Build.cmake)
include(${PROJECT_SOURCE_DIR}/../../CMakeScripts/MSVC.cmake)
include(${PROJECT_SOURCE_DIR}/../../CMakeScripts/Librarys.cmake)

# 必须设置
SetMSVC_MD()

project (GMultiMedia)

# 链接GCore库
if(NOT TARGET GCore)
    add_subdirectory(${PROJECT_SOURCE_DIR}/../GCore ${CMAKE_CURRENT_BINARY_DIR}/Modules/GCore)
endif ()

if(NOT TARGET GMath)
    add_subdirectory(${PROJECT_SOURCE_DIR}/../GMath ${CMAKE_CURRENT_BINARY_DIR}/Modules/GMath)
endif ()

# 依赖GCore库
list (APPEND ${PROJECT_NAME}_LIBRARYS GCore GMath)

set (LIBRARY_PATH D:/projects/Library)
set_property(GLOBAL PROPERTY ${PROJECT_NAME}_INCLUDE_PATH "")
set_property(GLOBAL PROPERTY ${PROJECT_NAME}_LINK_PATH "")
set_property(GLOBAL PROPERTY ${PROJECT_NAME}_LIBRARYS "")

AddFFmpeg   (${PROJECT_NAME})
AddOpenEXR   (${PROJECT_NAME})
AddFdkAac   (${PROJECT_NAME})
AddFlac     (${PROJECT_NAME})
AddMp3lame  (${PROJECT_NAME})
AddOgg      (${PROJECT_NAME})
AddVorbis   (${PROJECT_NAME})
AddOpus     (${PROJECT_NAME})
#AddTwolame  (${PROJECT_NAME})
AddWebp  (${PROJECT_NAME})

list (APPEND ${PROJECT_NAME}_INCLUDE_PATH ${PROJECT_SOURCE_DIR}/stb/include)

CommonBuildDynamicLibrary (${PROJECT_NAME})
