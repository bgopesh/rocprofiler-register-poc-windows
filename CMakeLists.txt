cmake_minimum_required(VERSION 3.16)

# Only set project if this is the top-level CMakeLists.txt
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(rocprofiler-register-windows-poc CXX)
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)

    # Find rocprofiler-register package
    find_package(rocprofiler-register REQUIRED)
else()
    # Building as part of main project - target already exists
    message(STATUS "Building windows-poc as part of rocprofiler-register project")
endif()

# Ensure we have the target
if(NOT TARGET rocprofiler-register::rocprofiler-register)
    message(FATAL_ERROR "rocprofiler-register target not found!")
endif()

# Build mock components
add_subdirectory(mock-hip)
add_subdirectory(mock-sdk)
add_subdirectory(mock-tool)

# Build test application
add_executable(test-rocprofiler-register-poc test_app.cpp)

target_link_libraries(test-rocprofiler-register-poc
    PRIVATE
        mock-hip-runtime
        mock-tool
        rocprofiler-register::rocprofiler-register)

# On Windows, ensure DLLs are in the output directory
if(WIN32)
    # Copy mock-sdk DLL to output directory (loaded dynamically by rocprofiler-register)
    add_custom_command(TARGET test-rocprofiler-register-poc POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:mock-sdk>
            $<TARGET_FILE_DIR:test-rocprofiler-register-poc>
        COMMENT "Copying mock-sdk.dll to output directory")

    # Copy rocprofiler-register DLL if it's a shared library
    if(TARGET rocprofiler-register::rocprofiler-register)
        add_custom_command(TARGET test-rocprofiler-register-poc POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_FILE:rocprofiler-register::rocprofiler-register>
                $<TARGET_FILE_DIR:test-rocprofiler-register-poc>
            COMMENT "Copying rocprofiler-register.dll to output directory")
    endif()
endif()

# Print build information
message(STATUS "==== ROCProfiler-Register Windows POC ====")
message(STATUS "Building mock components for Windows testing")
message(STATUS "Components:")
message(STATUS "  - mock-hip-runtime (Mock HIP library)")
message(STATUS "  - mock-sdk (Mock rocprofiler-sdk)")
message(STATUS "  - mock-tool (Mock profiler tool)")
message(STATUS "  - test-rocprofiler-register-poc (Test application)")
message(STATUS "=========================================")
