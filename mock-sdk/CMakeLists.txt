add_library(mock-sdk SHARED mock_sdk.cpp)

target_include_directories(mock-sdk
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

set_target_properties(mock-sdk PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    WINDOWS_EXPORT_ALL_SYMBOLS OFF)
