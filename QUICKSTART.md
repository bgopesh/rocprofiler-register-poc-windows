# Quick Start Guide - ROCProfiler-Register Windows POC

## What is this?

A proof-of-concept demonstrating that rocprofiler-register works on Windows with 4 mock components:
1. Mock HIP runtime (simulates AMD's HIP library)
2. Mock rocprofiler-SDK (receives and intercepts API calls)
3. Mock profiler tool (triggers SDK loading)
4. Test application (demonstrates the complete flow)

## Prerequisites

- Windows 10/11
- Visual Studio 2022 (or 2019)
- CMake 3.16 or later
- rocprofiler-register already built and installed

## Build (5 minutes)

### Option 1: One-line build
```cmd
cd C:\Users\gobhardw\workarea\rocm-systems\projects\rocprofiler-register\tests\windows-poc
build.bat
```

### Option 2: Manual build
```cmd
cd C:\Users\gobhardw\workarea\rocm-systems\projects\rocprofiler-register\tests\windows-poc
mkdir build
cd build
cmake -G "Visual Studio 17 2022" -A x64 ..
cmake --build . --config Release
```

## Run (30 seconds)

```cmd
cd build\Release
test-rocprofiler-register-poc.exe
```

## What to Expect

You should see output like this:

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
=================

=== MOCK SDK ===
SUCCESS: Received hip dispatch table
  Version: 60400
  Instance: 1
  Num Tables: 1
  [MOCK SDK] Installing hipMalloc wrapper...
=================

[2] Calling hipMalloc()...
  [WRAPPED] hipMalloc intercepted by SDK!
  [MOCK HIP] hipMalloc(1024 bytes)

[3] Verifying registration...
  Registered: hip v60400 (tables: 1)

[4] Cleaning up...
  [MOCK HIP] hipFree(0x...)

=== POC Complete ===

SUCCESS: All components worked together!
```

## What This Proves

✅ **Component Discovery**: rocprofiler-register finds the tool's `rocprofiler_configure` symbol
✅ **Dynamic Loading**: rocprofiler-register loads the SDK DLL at runtime
✅ **Table Registration**: Mock HIP successfully registers its dispatch table
✅ **Table Delivery**: Mock SDK receives the HIP dispatch table from rocprofiler-register
✅ **Function Interception**: Mock SDK can wrap HIP functions (demonstrated with hipMalloc)
✅ **Verification**: Registration info is queryable and correct

## Success Criteria

The POC is successful if:
- No crashes occur
- You see "SUCCESS: Received hip dispatch table" from Mock SDK
- You see "[WRAPPED] hipMalloc intercepted by SDK!" showing interception works
- You see "Registered: hip v60400" in the verification step
- Program exits cleanly with "POC Complete"

## Troubleshooting

### Build fails with "Cannot find rocprofiler-register"
**Solution**: Update CMAKE_PREFIX_PATH in CMakeLists.txt or build.bat to point to your rocprofiler-register installation.

### DLL not found error
**Solution**: Make sure you're running from the `build\Release` directory where all DLLs are copied.

### No output from Mock SDK
**Solution**:
- Check that mock-sdk.dll is in the same directory as the .exe
- Verify ROCPROFILER_REGISTER_LIBRARY is set correctly
- Try increasing ROCPROFILER_REGISTER_VERBOSE to 5

### Mock Tool not found
**Solution**: Ensure mock-tool.dll is linked into the executable (should happen automatically via CMake).

## Understanding the Code

### For developers who want to understand the implementation:

1. **Start here**: `test_app.cpp` - Main flow
2. **Then read**: `mock-hip/mock_hip.cpp` - How libraries register
3. **Then read**: `mock-sdk/mock_sdk.cpp` - How SDK receives tables
4. **Then read**: `ARCHITECTURE.txt` - Complete flow diagrams

### Key files to examine:
- `mock-hip/mock_hip.cpp:register_with_rocprofiler()` - Registration call
- `mock-sdk/mock_sdk.cpp:rocprofiler_set_api_table()` - SDK receiving table
- `test_app.cpp:main()` - Complete test sequence

## Next Steps

After confirming the POC works:

1. **Extend**: Add more HIP API functions to the dispatch table
2. **Enhance**: Implement more sophisticated wrapping in the SDK
3. **Test**: Try with multiple runtime libraries (HSA, ROCTX)
4. **Integrate**: Connect with real rocprofiler-sdk when available on Windows
5. **Productize**: Remove mock components and use real libraries

## File Structure

```
tests/windows-poc/
├── test_app.cpp              # Main test application
├── build.bat                 # Windows build script
├── CMakeLists.txt            # Build configuration
├── README.md                 # Full documentation
├── QUICKSTART.md            # This file
├── IMPLEMENTATION.md         # Technical details
├── ARCHITECTURE.txt          # Diagrams and flow
├── CHECKLIST.md              # Verification checklist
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

## Questions?

See full documentation in:
- `README.md` - Complete user guide
- `IMPLEMENTATION.md` - Implementation details
- `ARCHITECTURE.txt` - Architecture diagrams
- `CHECKLIST.md` - Verification checklist

## Credits

Based on Jonathan's guidance from the meeting (timestamps 27:00-34:57) and following the patterns from:
- `tests/amdhip/` - HIP registration pattern
- `tests/rocprofiler/` - SDK pattern
- Windows implementation in `source/lib/rocprofiler-register/rocprofiler_register.cpp`
