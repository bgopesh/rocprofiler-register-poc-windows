#pragma once

#include <cstdint>

// Mock HIP dispatch table structure
struct HipDispatchTable
{
    uint64_t size;
    void*    (*hipMalloc)(void** ptr, size_t size);
    int      (*hipMemcpy)(void* dst, const void* src, size_t count, int kind);
    int      (*hipFree)(void* ptr);
};

// Mock HIP API functions
#ifdef _WIN32
#    define HIP_API __declspec(dllexport)
#else
#    define HIP_API __attribute__((visibility("default")))
#endif

extern "C" {
HIP_API int  hipInit(unsigned int flags);
HIP_API void* hipMalloc(void** ptr, size_t size);
HIP_API int  hipMemcpy(void* dst, const void* src, size_t count, int kind);
HIP_API int  hipFree(void* ptr);
}
