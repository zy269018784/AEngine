set (LIBRARY_PATH D:/projects/Library)


function (AddFFmpeg TargetName)
	list (APPEND ${TargetName}_INCLUDE_PATH   ${LIBRARY_PATH}/ffmpeg/8.0.1/include)
	list (APPEND ${TargetName}_LINK_PATH      ${LIBRARY_PATH}/ffmpeg/8.0.1/lib)
	list (APPEND ${TargetName}_LIBRARYS		avdevice  avfilter  avcodec avformat  avutil  swscale swresample)

	set (${TargetName}_INCLUDE_PATH  ${${TargetName}_INCLUDE_PATH} PARENT_SCOPE)
	set (${TargetName}_LINK_PATH  ${${TargetName}_LINK_PATH} PARENT_SCOPE)
	set (${TargetName}_LIBRARYS  ${${TargetName}_LIBRARYS} PARENT_SCOPE)
endfunction ()

function (AddOpenEXR TargetName)
	list (APPEND ${TargetName}_INCLUDE_PATH   ${LIBRARY_PATH}/OpenEXR/3.2/include)
	list (APPEND ${TargetName}_INCLUDE_PATH   ${LIBRARY_PATH}/OpenEXR/3.2/include/OpenEXR)
	list (APPEND ${TargetName}_INCLUDE_PATH   ${LIBRARY_PATH}/OpenEXR/3.2/include/Imath)
	list (APPEND ${TargetName}_LINK_PATH      ${LIBRARY_PATH}/OpenEXR/3.2/lib)
	list (APPEND ${TargetName}_LIBRARYS		   Iex-3_2 IlmThread-3_2 Imath-3_1)
	list (APPEND ${TargetName}_LIBRARYS			OpenEXR-3_2 OpenEXRCore-3_2 OpenEXRUtil-3_2)

	set (${TargetName}_INCLUDE_PATH  ${${TargetName}_INCLUDE_PATH} PARENT_SCOPE)
	set (${TargetName}_LINK_PATH  ${${TargetName}_LINK_PATH} PARENT_SCOPE)
	set (${TargetName}_LIBRARYS  ${${TargetName}_LIBRARYS} PARENT_SCOPE)
endfunction ()


function (AddFdkAac TargetName)
	list (APPEND ${TargetName}_INCLUDE_PATH   ${LIBRARY_PATH}/fdk-aac/2.0.3/include)
	list (APPEND ${TargetName}_LINK_PATH      ${LIBRARY_PATH}/fdk-aac/2.0.3/lib)
	list (APPEND ${TargetName}_LIBRARYS			fdk-aac)

	set (${TargetName}_INCLUDE_PATH  ${${TargetName}_INCLUDE_PATH} PARENT_SCOPE)
	set (${TargetName}_LINK_PATH  ${${TargetName}_LINK_PATH} PARENT_SCOPE)
	set (${TargetName}_LIBRARYS  ${${TargetName}_LIBRARYS} PARENT_SCOPE)
endfunction ()

function (AddFlac TargetName)
	list (APPEND ${TargetName}_INCLUDE_PATH   ${LIBRARY_PATH}/FLAC/1.5.0/include)
	list (APPEND ${TargetName}_LINK_PATH      ${LIBRARY_PATH}/FLAC/1.5.0/lib)
	list (APPEND ${TargetName}_LIBRARYS			FLAC++ FLAC)

	set (${TargetName}_INCLUDE_PATH  ${${TargetName}_INCLUDE_PATH} PARENT_SCOPE)
	set (${TargetName}_LINK_PATH  ${${TargetName}_LINK_PATH} PARENT_SCOPE)
	set (${TargetName}_LIBRARYS  ${${TargetName}_LIBRARYS} PARENT_SCOPE)
endfunction ()

function (AddOgg TargetName)
	list (APPEND ${TargetName}_INCLUDE_PATH   ${LIBRARY_PATH}/ogg/1.3.6/include)
	list (APPEND ${TargetName}_LINK_PATH      ${LIBRARY_PATH}/ogg/1.3.6/lib)
	list (APPEND ${TargetName}_LIBRARYS		ogg)

	set (${TargetName}_INCLUDE_PATH  ${${TargetName}_INCLUDE_PATH} PARENT_SCOPE)
	set (${TargetName}_LINK_PATH  ${${TargetName}_LINK_PATH} PARENT_SCOPE)
	set (${TargetName}_LIBRARYS  ${${TargetName}_LIBRARYS} PARENT_SCOPE)
endfunction ()

function (AddVorbis TargetName)
	list (APPEND ${TargetName}_INCLUDE_PATH   ${LIBRARY_PATH}/libvorbis/1.3.7/include)
	list (APPEND ${TargetName}_LINK_PATH      ${LIBRARY_PATH}/libvorbis/1.3.7/lib)
	list (APPEND ${TargetName}_LIBRARYS		vorbis vorbisenc vorbisfile)

	set (${TargetName}_INCLUDE_PATH  ${${TargetName}_INCLUDE_PATH} PARENT_SCOPE)
	set (${TargetName}_LINK_PATH  ${${TargetName}_LINK_PATH} PARENT_SCOPE)
	set (${TargetName}_LIBRARYS  ${${TargetName}_LIBRARYS} PARENT_SCOPE)
endfunction ()

function (AddOpus TargetName)
	list (APPEND ${TargetName}_INCLUDE_PATH   ${LIBRARY_PATH}/opus/1.6.1/include)
	list (APPEND ${TargetName}_LINK_PATH      ${LIBRARY_PATH}/opus/1.6.1/lib)
	list (APPEND ${TargetName}_LIBRARYS		opus)

	set (${TargetName}_INCLUDE_PATH  ${${TargetName}_INCLUDE_PATH} PARENT_SCOPE)
	set (${TargetName}_LINK_PATH  ${${TargetName}_LINK_PATH} PARENT_SCOPE)
	set (${TargetName}_LIBRARYS  ${${TargetName}_LIBRARYS} PARENT_SCOPE)
endfunction ()

function (AddWebp TargetName)
	list (APPEND ${TargetName}_INCLUDE_PATH   ${LIBRARY_PATH}/webp/1.6.0/include)
	list (APPEND ${TargetName}_LINK_PATH      ${LIBRARY_PATH}/webp/1.6.0/lib)
	list (APPEND ${TargetName}_LIBRARYS		webp webpdecoder webpdemux webpmux sharpyuv)

	set (${TargetName}_INCLUDE_PATH  ${${TargetName}_INCLUDE_PATH} PARENT_SCOPE)
	set (${TargetName}_LINK_PATH  ${${TargetName}_LINK_PATH} PARENT_SCOPE)
	set (${TargetName}_LIBRARYS  ${${TargetName}_LIBRARYS} PARENT_SCOPE)
endfunction ()

function (AddMp3lame TargetName)
	list (APPEND ${TargetName}_INCLUDE_PATH   ${LIBRARY_PATH}/libmp3lame/3.100.2/include)
	list (APPEND ${TargetName}_LINK_PATH      ${LIBRARY_PATH}/libmp3lame/3.100.2/lib)
	list (APPEND ${TargetName}_LIBRARYS		mp3lame)

	set (${TargetName}_INCLUDE_PATH  ${${TargetName}_INCLUDE_PATH} PARENT_SCOPE)
	set (${TargetName}_LINK_PATH  ${${TargetName}_LINK_PATH} PARENT_SCOPE)
	set (${TargetName}_LIBRARYS  ${${TargetName}_LIBRARYS} PARENT_SCOPE)
endfunction ()

function (AddTwolame TargetName)
	list (APPEND ${PROJECT_NAME}_INCLUDE_PATH   ${LIBRARY_PATH}/libtwolame/0.4.0/include)
	list (APPEND ${PROJECT_NAME}_LINK_PATH      ${LIBRARY_PATH}/libtwolame/0.4.0/lib)
	list (APPEND ${PROJECT_NAME}_LIBRARYS		twolame)

	set (${TargetName}_INCLUDE_PATH  ${${TargetName}_INCLUDE_PATH} PARENT_SCOPE)
	set (${TargetName}_LINK_PATH  ${${TargetName}_LINK_PATH} PARENT_SCOPE)
	set (${TargetName}_LIBRARYS  ${${TargetName}_LIBRARYS} PARENT_SCOPE)
endfunction ()

