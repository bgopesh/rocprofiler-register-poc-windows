#pragma once

#include <cstdint>

#ifdef _WIN32
#    define SDK_API __declspec(dllexport)
#else
#    define SDK_API __attribute__((visibility("default")))
#endif

extern "C" {

// This is the key function that rocprofiler-register will call
SDK_API int rocprofiler_set_api_table(const char* name,
                                       uint64_t    lib_version,
                                       uint64_t    lib_instance,
                                       void**      tables,
                                       uint64_t    num_tables);
}
