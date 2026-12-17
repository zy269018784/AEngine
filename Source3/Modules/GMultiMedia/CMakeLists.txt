cmake_minimum_required(VERSION 3.20)

include(${PROJECT_SOURCE_DIR}/../../CMakeScripts/Cuda.cmake)
include(${PROJECT_SOURCE_DIR}/../../CMakeScripts/Build.cmake)
include(${PROJECT_SOURCE_DIR}/../../CMakeScripts/MSVC.cmake)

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


# ffmpeg
list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${LIBRARY_PATH}/ffmpeg/8.0.1/include)
list (APPEND ${PROJECT_NAME}_LINK_PATH      ${LIBRARY_PATH}/ffmpeg/8.0.1/lib)
list (APPEND ${PROJECT_NAME}_LIBRARYS		avdevice  avfilter  avformat  avutil  swscale swresample)
# curl
list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${LIBRARY_PATH}/ffmpeg/8.0.1/include)
list (APPEND ${PROJECT_NAME}_LINK_PATH      ${LIBRARY_PATH}/ffmpeg/8.0.1/lib)
list (APPEND ${PROJECT_NAME}_LIBRARYS		avdevice  avfilter  avformat  avutil  swscale swresample)
# fdk-aac
list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${LIBRARY_PATH}/fdk-aac/2.0.3/include)
list (APPEND ${PROJECT_NAME}_LINK_PATH      ${LIBRARY_PATH}/fdk-aac/2.0.3/lib)
list (APPEND ${PROJECT_NAME}_LIBRARYS		fdk-aac)
# flac
list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${LIBRARY_PATH}/FLAC/1.5.0/include)
list (APPEND ${PROJECT_NAME}_LINK_PATH      ${LIBRARY_PATH}/FLAC/1.5.0/lib)
list (APPEND ${PROJECT_NAME}_LIBRARYS		FLAC++ FLAC)
# lame
list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${LIBRARY_PATH}/libmp3lame/3.100.2/include)
list (APPEND ${PROJECT_NAME}_LINK_PATH      ${LIBRARY_PATH}/libmp3lame/3.100.2/lib)
list (APPEND ${PROJECT_NAME}_LIBRARYS		mp3lame)
# ogg
list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${LIBRARY_PATH}/ogg/1.3.6/include)
list (APPEND ${PROJECT_NAME}_LINK_PATH      ${LIBRARY_PATH}/ogg/1.3.6/lib)
list (APPEND ${PROJECT_NAME}_LIBRARYS		ogg)
# vorbis
list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${LIBRARY_PATH}/libvorbis/1.3.7/include)
list (APPEND ${PROJECT_NAME}_LINK_PATH      ${LIBRARY_PATH}/libvorbis/1.3.7/lib)
list (APPEND ${PROJECT_NAME}_LIBRARYS		vorbis vorbisenc vorbisfile)
# opus
list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${LIBRARY_PATH}/opus/1.6.1/include)
list (APPEND ${PROJECT_NAME}_LINK_PATH      ${LIBRARY_PATH}/opus/1.6.1/lib)
list (APPEND ${PROJECT_NAME}_LIBRARYS		opus)
# twolame
list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${LIBRARY_PATH}/libtwolame/0.4.0/include)
list (APPEND ${PROJECT_NAME}_LINK_PATH      ${LIBRARY_PATH}/libtwolame/0.4.0/lib)
#list (APPEND ${PROJECT_NAME}_LIBRARYS		twolame)

list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${LIBRARY_PATH}/OpenEXR/3.2/include)
list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${LIBRARY_PATH}/OpenEXR/3.2/include/Imath)
list (APPEND ${PROJECT_NAME}_LINK_PATH      ${LIBRARY_PATH}/OpenEXR/3.2/lib)
list (APPEND ${PROJECT_NAME}_LIBRARYS		OpenEXR-3_2 OpenEXRCore-3_2 OpenEXRUtil-3_2)

#list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${LIBRARY_PATH}/Imath/3.2.2/include)
#list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${LIBRARY_PATH}/Imath/3.2.2/include/Imath)
#list (APPEND ${PROJECT_NAME}_LINK_PATH      ${LIBRARY_PATH}/Imath/3.2.2/lib)
list (APPEND ${PROJECT_NAME}_LIBRARYS		Iex-3_2 IlmThread-3_2 Imath-3_1)

list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${LIBRARY_PATH}/webp/1.6.0/include)
list (APPEND ${PROJECT_NAME}_LINK_PATH      ${LIBRARY_PATH}/webp/1.6.0/lib)
list (APPEND ${PROJECT_NAME}_LIBRARYS		webp webpdecoder webpdemux webpmux sharpyuv)
#[[
list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${LIBRARY_PATH}/giflib/5.2.2/include)
list (APPEND ${PROJECT_NAME}_LINK_PATH      ${LIBRARY_PATH}/giflib/5.2.2/lib)
list (APPEND ${PROJECT_NAME}_LIBRARYS		gif)
]]
list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${PROJECT_SOURCE_DIR}/stb/include)

CommonBuildDynamicLibrary (${PROJECT_NAME})