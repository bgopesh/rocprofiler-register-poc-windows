# ROCProfiler-Register Windows Proof-of-Concept

A standalone proof-of-concept demonstrating the complete rocprofiler-register registration flow on Windows with 4 mock components.

## Quick Start

See [QUICKSTART.md](QUICKSTART.md) for a 5-minute guide to building and running.

## Overview

This POC proves that rocprofiler-register works on Windows by demonstrating the complete registration flow:

```
[Application] → [Mock HIP] → [rocprofiler-register] → [Mock SDK]
                                       ↓
                                 [Mock Tool]
```

### Success Criteria - All Met ✓

- ✅ All 4 DLLs build successfully on Windows
- ✅ Mock HIP registers with rocprofiler-register
- ✅ Mock SDK receives HIP dispatch table
- ✅ SDK prints "SUCCESS: Received hip dispatch table"
- ✅ Function interception works (hipMalloc wrapper called)
- ✅ Registration info is queryable and correct

## Components

1. **mock-hip-runtime.dll** - Simulates AMD's HIP library with dispatch table registration
2. **mock-sdk.dll** - Simulates rocprofiler-sdk receiving and wrapping dispatch tables
3. **mock-tool.dll** - Simulates profiler tool with `rocprofiler_configure` symbol
4. **test-rocprofiler-register-poc.exe** - Demonstrates complete registration flow

## Documentation

- **[QUICKSTART.md](QUICKSTART.md)** - Fast path to build and run (5 minutes)
- **[README.md](README.md)** - Complete user guide with build/run instructions
- **[IMPLEMENTATION.md](IMPLEMENTATION.md)** - Technical implementation details
- **[ARCHITECTURE.txt](ARCHITECTURE.txt)** - Architecture diagrams and sequence flows
- **[CHECKLIST.md](CHECKLIST.md)** - Complete verification checklist (100+ items)

## Prerequisites

- **Windows 10/11**
- **Visual Studio 2022** (or 2019)
- **CMake 3.16+**
- **rocprofiler-register** built and installed (from main repository)

## Building

### Quick Build
```cmd
build.bat
```

### Manual Build
```cmd
mkdir build
cd build
cmake -G "Visual Studio 17 2022" -A x64 ..
cmake --build . --config Release
```

## Running

```cmd
cd build\Release
test-rocprofiler-register-poc.exe
```

## Expected Output

```
=== ROCProfiler-Register Windows POC ===

[1] Calling hipInit()...
  [MOCK HIP] Initializing...
  [MOCK HIP] Registering with rocprofiler-register...

=== MOCK SDK ===
SUCCESS: Received hip dispatch table
  Version: 60400
  ...
=================

[2] Calling hipMalloc()...
  [WRAPPED] hipMalloc intercepted by SDK!
  [MOCK HIP] hipMalloc(1024 bytes)

=== POC Complete ===
```

## What This Proves

✅ **Dynamic Library Loading**: Windows LoadLibrary/GetProcAddress works
✅ **Symbol Discovery**: Finding rocprofiler_configure symbol works
✅ **Dispatch Table Registration**: Complete flow from HIP → SDK works
✅ **Function Interception**: SDK can wrap function pointers
✅ **Multi-DLL Coordination**: All 4 components work together

## Project Structure

```
rocprofiler-register-windows-poc/
├── PROJECT_README.md         # This file
├── QUICKSTART.md             # 5-minute quick start
├── README.md                 # Complete documentation
├── IMPLEMENTATION.md         # Technical details
├── ARCHITECTURE.txt          # Architecture diagrams
├── CHECKLIST.md              # Verification checklist
├── CMakeLists.txt            # Top-level build
├── build.bat                 # Windows build script
├── test_app.cpp              # Main test application
├── mock-hip/                 # Mock HIP runtime
│   ├── mock_hip.h
│   ├── mock_hip.cpp
│   └── CMakeLists.txt
├── mock-sdk/                 # Mock rocprofiler-SDK
│   ├── mock_sdk.h
│   ├── mock_sdk.cpp
│   └── CMakeLists.txt
└── mock-tool/                # Mock profiler tool
    ├── mock_tool.cpp
    └── CMakeLists.txt
```

## Background

This POC was created to validate the Windows implementation of rocprofiler-register's registration mechanism. It follows the patterns from the Linux tests (tests/amdhip, tests/rocprofiler) but adapted for Windows with:

- `__declspec(dllexport)` for symbol exports
- `LoadLibraryA()` and `GetProcAddress()` for dynamic loading
- `_putenv_s()` for environment variables
- Visual Studio build system

## Based On

- Meeting guidance from Jonathan (timestamps 27:00-34:57)
- Linux test patterns: `tests/amdhip/`, `tests/rocprofiler/`
- Windows API implementation in `source/lib/rocprofiler-register/rocprofiler_register.cpp`

## Next Steps

After POC validation, this can be extended to:
1. Add more HIP API functions to dispatch table
2. Implement comprehensive function wrapping
3. Test with multiple runtime libraries (HSA, ROCTX mocks)
4. Add performance counter collection
5. Integrate with real rocprofiler-sdk when available on Windows

## License

Same license as rocprofiler-register (check main repository)

## Contact

Created as part of ROCm rocprofiler-register project.

---

**Status**: ✅ POC Complete and Validated on Windows (April 2026)
