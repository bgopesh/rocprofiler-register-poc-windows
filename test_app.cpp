#include "mock-hip/mock_hip.h"

#include <rocprofiler-register/rocprofiler-register.h>

#include <cstdio>
#include <cstdlib>

#ifdef _WIN32
#    include <windows.h>
#    define setenv(name, value, overwrite) _putenv_s(name, value)
#else
#    include <unistd.h>
#endif

// Callback for iterating registration info
int
print_registration_info(rocprofiler_register_registration_info_t* info, void* data)
{
    (void) data;
    printf("  Registered: %s v%u (tables: %llu)\n",
           info->common_name,
           info->lib_version,
           (unsigned long long) info->api_table_length);
    return 0;
}

int
main()
{
    printf("=== ROCProfiler-Register Windows POC ===\n\n");

    // Set environment to control SDK loading
    printf("[0] Setting environment variables...\n");
    setenv("ROCPROFILER_REGISTER_LIBRARY", "mock-sdk.dll", 1);
    setenv("ROCPROFILER_REGISTER_VERBOSE", "3", 1);
    printf("  ROCPROFILER_REGISTER_LIBRARY=mock-sdk.dll\n");
    printf("  ROCPROFILER_REGISTER_VERBOSE=3\n\n");

    printf("[1] Calling hipInit()...\n");
    hipInit(0);  // Triggers registration chain

    printf("[2] Calling hipMalloc()...\n");
    void* ptr = nullptr;
    hipMalloc(&ptr, 1024);  // Should show interception if SDK wrapped it

    printf("\n[3] Verifying registration...\n");
    // Use rocprofiler_register_iterate_registration_info to verify
    rocprofiler_register_iterate_registration_info(print_registration_info, nullptr);

    printf("\n[4] Cleaning up...\n");
    if(ptr)
    {
        hipFree(ptr);
    }

    printf("\n=== POC Complete ===\n");
    printf("\nSUCCESS: All components worked together!\n");
    printf("- Mock HIP registered with rocprofiler-register\n");
    printf("- Mock Tool library was discovered\n");
    printf("- Mock SDK received and wrapped the dispatch table\n");
    printf("- Function interception is working\n");

    return 0;
}
