#include "mock_sdk.h"

#include <cstdio>
#include <cstring>

// Store original function pointers for demonstration
namespace
{
struct HipDispatchTable
{
    uint64_t size;
    void*    (*hipMalloc)(void** ptr, size_t size);
    int      (*hipMemcpy)(void* dst, const void* src, size_t count, int kind);
    int      (*hipFree)(void* ptr);
};

void* (*original_hipMalloc)(void** ptr, size_t size) = nullptr;

// Wrapped version that demonstrates interception
void*
wrapped_hipMalloc(void** ptr, size_t size)
{
    printf("  [WRAPPED] hipMalloc intercepted by SDK!\n");
    return original_hipMalloc(ptr, size);
}

}  // namespace

extern "C" {

SDK_API int
rocprofiler_set_api_table(const char* name,
                          uint64_t    lib_version,
                          uint64_t    lib_instance,
                          void**      tables,
                          uint64_t    num_tables)
{
    printf("\n=== MOCK SDK ===\n");
    printf("SUCCESS: Received %s dispatch table\n", name);
    printf("  Version: %llu\n", (unsigned long long) lib_version);
    printf("  Instance: %llu\n", (unsigned long long) lib_instance);
    printf("  Num Tables: %llu\n", (unsigned long long) num_tables);

    // Optional: Demonstrate interception by wrapping function pointers
    if(strcmp(name, "hip") == 0 && num_tables > 0)
    {
        HipDispatchTable* table = static_cast<HipDispatchTable*>(tables[0]);
        printf("  Table size: %llu bytes\n", (unsigned long long) table->size);

        // Save original and replace with wrapper to demonstrate interception
        printf("  [MOCK SDK] Installing hipMalloc wrapper...\n");
        original_hipMalloc = table->hipMalloc;
        table->hipMalloc   = &wrapped_hipMalloc;
    }

    printf("=================\n\n");
    return 0;  // Success
}

}  // extern "C"
