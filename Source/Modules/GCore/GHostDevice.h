#pragma once
#if GCore_Support_Cuda
    #include "cuda.h"
    #include "cuda_runtime.h"
    #include "device_launch_parameters.h"
    #define G_HOST_DEVICE		__host__ __device__
    #define G_HOST_DEVICE_CONST	__device__ const
    #define G_HOST
    #define G_DEVICE __device__
    #define G_DEVICE_GLOBAL  __global__
#else
    #define G_HOST_DEVICE
    #define G_HOST_DEVICE_CONST	const
    #define G_HOST
    #define G_DEVICE
    #define G_DEVICE_GLOBAL
#endif