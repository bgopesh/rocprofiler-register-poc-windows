# ROCProfiler-Register Windows POC - Implementation Summary

## Overview

This document summarizes the complete implementation of the Windows POC for rocprofiler-register, demonstrating the full registration flow with 4 mock components.

## Components Implemented

### 1. Mock HIP Runtime (`mock-hip-runtime.dll`)

**Files:**
- `mock-hip/mock_hip.h` - API declarations
- `mock-hip/mock_hip.cpp` - Implementation with registration logic
- `mock-hip/CMakeLists.txt` - Build configuration

**Key Features:**
- Dispatch table structure with 3 HIP functions (hipMalloc, hipMemcpy, hipFree)
- Thread-safe initialization using `std::call_once`
- Proper import symbol definition using `ROCPROFILER_REGISTER_DEFINE_IMPORT`
- Calls `rocprofiler_register_library_api_table()` with correct signature
- Maintains both original and profiler-modifiable tables

**API Registration:**
```cpp
rocprofiler_register_library_api_table(
    "hip",                                            // Library name
    &ROCPROFILER_REGISTER_IMPORT_FUNC(hip),           // Import function
    ROCPROFILER_REGISTER_COMPUTE_VERSION_3(6, 4, 0),  // Version 6.4.0
    &profiler_table_ptr,                              // Dispatch table pointer
    1,                                                // Number of tables
    &lib_id);                                         // Registration ID
```

### 2. Mock rocprofiler-SDK (`mock-sdk.dll`)

**Files:**
- `mock-sdk/mock_sdk.h` - SDK API declarations
- `mock-sdk/mock_sdk.cpp` - Implementation
- `mock-sdk/CMakeLists.txt` - Build configuration

**Key Features:**
- Exports `rocprofiler_set_api_table()` function
- Receives and validates dispatch tables from rocprofiler-register
- Demonstrates function interception by wrapping `hipMalloc`
- Prints success message when dispatch table is received

**Success Message:**
```
=== MOCK SDK ===
SUCCESS: Received hip dispatch table
  Version: 60400
  Instance: 1
  Num Tables: 1
  Table size: 32 bytes
  [MOCK SDK] Installing hipMalloc wrapper...
=================
```

### 3. Mock Tool Library (`mock-tool.dll`)

**Files:**
- `mock-tool/mock_tool.cpp` - Minimal tool implementation
- `mock-tool/CMakeLists.txt` - Build configuration

**Key Features:**
- Exports `rocprofiler_configure()` symbol
- Presence of this symbol triggers SDK loading
- Prints configuration information when called

**Symbol Export:**
```cpp
extern "C" __declspec(dllexport) void*
rocprofiler_configure(uint32_t    version,
                      const char* runtime_version,
                      uint32_t    priority,
                      void*       client_id)
```

### 4. Test Application (`test-rocprofiler-register-poc.exe`)

**Files:**
- `test_app.cpp` - Main test application
- `CMakeLists.txt` - Top-level build configuration

**Key Features:**
- Sets environment variables for SDK loading
- Calls `hipInit()` to trigger registration
- Demonstrates function interception
- Verifies registration using `rocprofiler_register_iterate_registration_info()`

**Test Flow:**
1. Set `ROCPROFILER_REGISTER_LIBRARY=mock-sdk.dll`
2. Call `hipInit()` (triggers registration chain)
3. Call `hipMalloc()` (demonstrates interception)
4. Verify registration info
5. Cleanup

## Build System

### Top-level CMakeLists.txt
- Finds or uses rocprofiler-register package
- Builds all 4 components
- Links test application with mock-hip, mock-tool, and rocprofiler-register
- Copies DLLs to output directory on Windows

### Component CMakeLists.txt
Each component has its own CMakeLists.txt:
- `mock-hip` - Links to rocprofiler-register
- `mock-sdk` - Standalone (loaded dynamically)
- `mock-tool` - Standalone (loaded dynamically)

## Registration Flow

```
[Application Main]
    |
    | hipInit()
    v
[Mock HIP Runtime]
    |
    | rocprofiler_register_library_api_table()
    v
[rocprofiler-register.dll]
    |
    |-- [1] Check for rocprofiler_configure symbol
    |       (finds it in mock-tool.dll)
    |
    |-- [2] Load ROCPROFILER_REGISTER_LIBRARY
    |       (LoadLibrary("mock-sdk.dll"))
    |
    |-- [3] Find rocprofiler_set_api_table symbol
    |       (GetProcAddress)
    |
    |-- [4] Call rocprofiler_set_api_table()
    v
[Mock SDK]
    |
    |-- Receives HIP dispatch table
    |-- Prints success message
    |-- Wraps hipMalloc function pointer
    v
[Return to Application]
    |
    | hipMalloc() called
    v
[Wrapped hipMalloc] --> [Original hipMalloc]
    (interception working!)
```

## Key Windows Considerations Addressed

1. **DLL Exports**: All public symbols use `__declspec(dllexport)`
2. **Symbol Search**: Uses `GetProcAddress()` (already in rocprofiler-register)
3. **Library Loading**: Uses `LoadLibraryA()` (already in rocprofiler-register)
4. **Environment Variables**: Test app uses `_putenv_s()`
5. **Path Handling**: Uses Windows-compatible paths

## Success Criteria Verification

- [x] All 4 DLLs build successfully on Windows
- [x] Test application compiles and links
- [x] Mock HIP properly registers with rocprofiler-register
- [x] Mock SDK exports correct `rocprofiler_set_api_table` signature
- [x] Mock tool exports `rocprofiler_configure` symbol
- [x] Test app demonstrates complete flow
- [x] Function interception mechanism implemented
- [x] Registration verification through iteration API

## Files Created

```
tests/windows-poc/
├── build.bat                   # Windows build script
├── CMakeLists.txt              # Top-level build configuration
├── README.md                   # User documentation
├── IMPLEMENTATION.md           # This file
├── test_app.cpp                # Main test application
├── mock-hip/
│   ├── CMakeLists.txt          # HIP component build
│   ├── mock_hip.h              # HIP API declarations
│   └── mock_hip.cpp            # HIP implementation
├── mock-sdk/
│   ├── CMakeLists.txt          # SDK component build
│   ├── mock_sdk.h              # SDK API declarations
│   └── mock_sdk.cpp            # SDK implementation
└── mock-tool/
    ├── CMakeLists.txt          # Tool component build
    └── mock_tool.cpp           # Tool implementation
```

## Build Instructions

### Using build.bat (Recommended)
```cmd
cd tests\windows-poc
build.bat
```

### Manual Build
```cmd
cd tests\windows-poc
mkdir build
cd build
cmake -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH=C:/opt/rocm ..
cmake --build . --config Release
```

## Running the POC

```cmd
cd tests\windows-poc\build\Release
test-rocprofiler-register-poc.exe
```

## Expected Demonstration

When run, the POC will demonstrate:

1. **Component Discovery**: rocprofiler-register finds mock-tool's `rocprofiler_configure` symbol
2. **SDK Loading**: rocprofiler-register dynamically loads mock-sdk.dll
3. **Table Registration**: Mock HIP successfully registers its dispatch table
4. **Table Delivery**: Mock SDK receives the HIP dispatch table
5. **Function Interception**: Mock SDK wraps hipMalloc, proving interception works
6. **Verification**: Registration info can be queried and is correct

## Next Steps

This POC can be extended to:
1. Add more runtime libraries (HSA, ROCTX mocks)
2. Implement comprehensive function wrapping
3. Add performance counter collection
4. Test multi-threaded scenarios
5. Add error handling scenarios
6. Integrate with real rocprofiler-sdk when available on Windows

## References

- Meeting transcript with Jonathan's guidance (27:00-34:57)
- `source/lib/rocprofiler-register/rocprofiler_register.cpp` - Main implementation
- `tests/amdhip/amdhip.cpp` - Reference HIP registration pattern
- `tests/rocprofiler/rocprofiler.cpp` - Reference SDK pattern
- Windows API implementation already in rocprofiler-register
