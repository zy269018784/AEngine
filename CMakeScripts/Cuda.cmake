function(InitCuda)
    # 查找Toolkit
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
    message (STATUS "CMAKE_CUDA_FLAGS               ${CMAKE_CUDA_FLAGS}")
    message (STATUS "CMAKE_CUDA_ARCHITECTURES       ${CMAKE_CUDA_ARCHITECTURES}")
endfunction()

function(add_cuda_build_configuration)

    if(TARGET cuda_build_configuration)
        return()
    endif()

    add_library(cuda_build_configuration INTERFACE)

    target_compile_options (
            cuda_build_configuration
            INTERFACE
            "$<$<COMPILE_LANGUAGE:CUDA>:--use_fast_math;--expt-relaxed-constexpr;--extended-lambda;--forward-unknown-to-host-compiler>"
            "$<$<COMPILE_LANGUAGE:CUDA>:$<IF:$<AND:$<CONFIG:Debug>,$<NOT:$<BOOL:$<TARGET_PROPERTY:CUDA_PTX_COMPILATION>>>>,-G;-g,-lineinfo;-maxrregcount;128>>"
    )

endfunction()


function (enable_cuda_rdc TargetName)
    if(NOT TARGET ${TargetName})
        message(FATAL_ERROR "enable_cuda_rdc: 目标 '${TargetName}' 不存在")
        reeturn ()
    endif ()

    #set_property(TARGET ${TargetName} PROPERTY CUDA_SEPARABLE_COMPILATION ON)
    #set_property(TARGET ${TargetName} PROPERTY CUDA_RESOLVE_DEVICE_SYMBOLS ON)

    set_target_properties(${TargetName} PROPERTIES CUDA_SEPARABLE_COMPILATION ON)
    set_target_properties(${TargetName} PROPERTIES CUDA_RESOLVE_DEVICE_SYMBOLS ON)

    set_target_properties(${TargetName} PROPERTIES
            CUDA_RUNTIME_LIBRARY Static
    )
endfunction ()

function (SetCuda_MT)
    target_compile_options(${PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:CUDA>:-Xcompiler=/MT>)
endfunction()

function (SetCuda_MD)
    target_compile_options(${PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:CUDA>:-Xcompiler=/MD>)
endfunction()