function (SetMSVC_MT)
    # 必须打开 否则CMAKE_MSVC_RUNTIME_LIBRARY不生效
    if(POLICY CMP0091)
        cmake_policy(SET CMP0091 NEW)
    endif()

    if(MSVC)
        # Release: /MD, Debug: /MDd
        set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    endif()
endfunction()

function (SetMSVC_MD)
    # 必须打开 否则CMAKE_MSVC_RUNTIME_LIBRARY不生效
    if(POLICY CMP0091)
        cmake_policy(SET CMP0091 NEW)
    endif()

    if(MSVC)
        # Release: /MT, Debug: /MTd
        set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
    endif()
endfunction()