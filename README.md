# ROCProfiler-Register Windows Proof-of-Concept

This POC demonstrates the complete rocprofiler-register registration flow on Windows with 4 mock components.

## Components

1. **mock-hip-runtime.dll** - Mock HIP library that registers with rocprofiler-register
2. **mock-sdk.dll** - Mock rocprofiler-sdk that receives dispatch tables
3. **mock-tool.dll** - Mock profiler tool with `rocprofiler_configure` symbol
4. **test-rocprofiler-register-poc.exe** - Test application demonstrating the flow

## Architecture

```
[Application]
    |
    v
[Mock HIP] --> rocprofiler_register_library_api_table()
    |                           |
    v                           v
[rocprofiler-register.dll]  dlsym(rocprofiler_configure)
    |                           |
    |                           v
    |                    [Mock Tool Library]
    |
    v
LoadLibrary("mock-sdk.dll")
    |
    v
[Mock SDK] --> rocprofiler_set_api_table()
    |
    v
"SUCCESS: Received HIP dispatch table" ✓
```

## Building

### Prerequisites

- Visual Studio 2022 (or compatible)
- CMake 3.16 or later
- rocprofiler-register built and installed

### Build Steps

#### Option 1: Standalone Build

```cmd
cd C:\Users\gobhardw\workarea\rocm-systems\projects\rocprofiler-register\tests\windows-poc
mkdir build
cd build

cmake -G "Visual Studio 17 2022" -A x64 ^
      -DCMAKE_PREFIX_PATH=C:/opt/rocm ^
      ..

cmake --build . --config Release
```

#### Option 2: Build as Part of Main Project

Add to the main rocprofiler-register CMakeLists.txt:

```cmake
if(WIN32)
    add_subdirectory(tests/windows-poc)
endif()
```

Then build normally:

```cmd
cd C:\Users\gobhardw\workarea\rocm-systems\projects\rocprofiler-register
mkdir build
cd build

cmake -G "Visual Studio 17 2022" -A x64 ..
cmake --build . --config Release
```

## Running

```cmd
cd build\Release  # or tests\windows-poc\Release if standalone

# The executable will set these automatically, but you can override:
set ROCPROFILER_REGISTER_LIBRARY=mock-sdk.dll
set ROCPROFILER_REGISTER_VERBOSE=3

test-rocprofiler-register-poc.exe
```

## Expected Output

```
=== ROCProfiler-Register Windows POC ===

[0] Setting environment variables...
  ROCPROFILER_REGISTER_LIBRARY=mock-sdk.dll
  ROCPROFILER_REGISTER_VERBOSE=3

[1] Calling hipInit()...
  [MOCK HIP] Initializing...
  [MOCK HIP] Constructing dispatch table...
  [MOCK HIP] Registering with rocprofiler-register...

=== MOCK TOOL ===
Tool library configured!
  Version: ...
  Runtime: ...
  Priority: ...
=================

=== MOCK SDK ===
SUCCESS: Received hip dispatch table
  Version: 60400
  Instance: 1
  Num Tables: 1
  Table size: 32 bytes
  [MOCK SDK] Installing hipMalloc wrapper...
=================

[2] Calling hipMalloc()...
  [WRAPPED] hipMalloc intercepted by SDK!
  [MOCK HIP] hipMalloc(1024 bytes)

[3] Verifying registration...
  Registered: hip v60400 (instance 1)

[4] Cleaning up...
  [MOCK HIP] hipFree(0x...)

=== POC Complete ===

SUCCESS: All components worked together!
- Mock HIP registered with rocprofiler-register
- Mock Tool library was discovered
- Mock SDK received and wrapped the dispatch table
- Function interception is working
```

## Success Criteria

- ✅ All 4 DLLs build successfully on Windows
- ✅ Test application runs without crashes
- ✅ Mock SDK receives HIP dispatch table
- ✅ Verification message prints confirming registration
- ✅ Function interception works (wrapped hipMalloc is called)

## Files

```
tests/windows-poc/
├── CMakeLists.txt              # Top-level build file
├── README.md                   # This file
├── test_app.cpp                # Main test application
├── mock-hip/
│   ├── CMakeLists.txt
│   ├── mock_hip.h
│   └── mock_hip.cpp
├── mock-sdk/
│   ├── CMakeLists.txt
│   ├── mock_sdk.h
│   └── mock_sdk.cpp
└── mock-tool/
    ├── CMakeLists.txt
    └── mock_tool.cpp
```

## Troubleshooting

### DLL Not Found Errors

Ensure all DLLs are in the same directory as the executable:
- test-rocprofiler-register-poc.exe
- mock-hip-runtime.dll
- mock-sdk.dll
- mock-tool.dll
- rocprofiler-register.dll

### SDK Not Loaded

Check that `ROCPROFILER_REGISTER_LIBRARY` points to `mock-sdk.dll` and that it's in the same directory.

### No Registration Output

Increase verbosity: `set ROCPROFILER_REGISTER_VERBOSE=5`

## Next Steps

After POC success, this can be extended to:
1. Add more HIP API functions to dispatch table
2. Implement actual function wrapping in SDK
3. Add tracing/logging capabilities
4. Test with multiple runtime libraries (HSA mock, ROCTX mock)
5. Add performance counters
6. Integrate with real rocprofiler-sdk when available on Windows
