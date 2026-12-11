| 表头1 | 表头2 |
|-------|-------|
| find_package(CUDAToolkit) | 查找cuda包 |
|  set (CMAKE_CUDA_STANDARD 17) | 设置cuda c++标准 |
|  check_language(CUDA) |  |
|  list (APPEND LIBRARYS cudadevrt cudart_static) |  |
| add_library (cuda_build_configuration INTERFACE)  |  |
| | |

    /*
    * 查找cuda包
    */
    find_package(CUDAToolkit)
    /*
    * 打开cuda
    */
    enable_language (CUDA)
    // 设置cuda c++标准
    set (CMAKE_CUDA_STANDARD 17)
    # CheckLanguage
    include (CheckLanguage)
    check_language(CUDA)
    if (CMAKE_CUDA_COMPILER)
    message (STATUS "CUDA  found")
    else ()
    message (STATUS "CUDA not found")
    endif ()
    list (APPEND COMPILE_DEFINITIONS "GCore_Support_Cuda")
    endif ()

    // cuda库
    list (APPEND LIBRARYS cudadevrt cudart_static)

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

