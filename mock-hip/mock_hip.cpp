#include "mock_hip.h"

#include <rocprofiler-register/rocprofiler-register.h>

#include <cstdio>
#include <cstring>
#include <mutex>

// Define the import symbol for rocprofiler-register
// This must be defined before using ROCPROFILER_REGISTER_IMPORT_FUNC macro
ROCPROFILER_REGISTER_DEFINE_IMPORT(hip, ROCPROFILER_REGISTER_COMPUTE_VERSION_3(6, 4, 0))

namespace
{
// Original dispatch table (unmodified)
HipDispatchTable original_table = {};

// Profiler-modifiable dispatch table (what the application uses)
HipDispatchTable profiler_table = {};

// Thread-safe initialization
std::once_flag init_flag;

// Mock HIP function implementations
void*
mock_hipMalloc_impl(void** ptr, size_t size)
{
    printf("  [MOCK HIP] hipMalloc(%zu bytes)\n", size);
    *ptr = malloc(size);
    return *ptr;
}

int
mock_hipMemcpy_impl(void* dst, const void* src, size_t count, int kind)
{
    printf("  [MOCK HIP] hipMemcpy(%zu bytes, kind=%d)\n", count, kind);
    memcpy(dst, src, count);
    return 0;
}

int
mock_hipFree_impl(void* ptr)
{
    printf("  [MOCK HIP] hipFree(%p)\n", ptr);
    free(ptr);
    return 0;
}

void
construct_dispatch_table()
{
    printf("  [MOCK HIP] Constructing dispatch table...\n");

    original_table.size      = sizeof(HipDispatchTable);
    original_table.hipMalloc = &mock_hipMalloc_impl;
    original_table.hipMemcpy = &mock_hipMemcpy_impl;
    original_table.hipFree   = &mock_hipFree_impl;

    // Copy to profiler table (profilers can modify this)
    profiler_table = original_table;
}

void
register_with_rocprofiler()
{
    printf("  [MOCK HIP] Registering with rocprofiler-register...\n");

    // Construct dispatch table
    construct_dispatch_table();

    // Get the table pointer as void* (profiler can modify this)
    void* profiler_table_ptr = static_cast<void*>(&profiler_table);

    // Register with rocprofiler-register
    // The library name "hip" and version match the DEFINE_IMPORT below
    auto lib_id = rocprofiler_register_library_indentifier_t{};
    auto result = rocprofiler_register_library_api_table(
        "hip",                                            // Library name
        &ROCPROFILER_REGISTER_IMPORT_FUNC(hip),           // Import function
        ROCPROFILER_REGISTER_COMPUTE_VERSION_3(6, 4, 0),  // Version
        &profiler_table_ptr,                              // Dispatch table pointer
        1,                                                // Number of tables
        &lib_id);                                         // Registration ID

    if(result == ROCP_REG_SUCCESS)
    {
        printf("  [MOCK HIP] Registration successful! ID: %llu\n",
               (unsigned long long) lib_id.handle);
    }
    else
    {
        printf("  [MOCK HIP] Registration returned code: %d\n", result);
    }
}

void
initialize_hip()
{
    printf("  [MOCK HIP] Initializing...\n");
    register_with_rocprofiler();
}

}  // namespace

// Mock HIP API implementations
extern "C" {

HIP_API int
hipInit(unsigned int flags)
{
    (void) flags;
    std::call_once(init_flag, initialize_hip);
    return 0;
}

HIP_API void*
hipMalloc(void** ptr, size_t size)
{
    // Call through the profiler table (which may have been wrapped)
    return profiler_table.hipMalloc(ptr, size);
}

HIP_API int
hipMemcpy(void* dst, const void* src, size_t count, int kind)
{
    return profiler_table.hipMemcpy(dst, src, count, kind);
}

HIP_API int
hipFree(void* ptr)
{
    return profiler_table.hipFree(ptr);
}

}  // extern "C"
