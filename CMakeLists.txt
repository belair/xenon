cmake_minimum_required(VERSION 3.20)
project(Xenon VERSION 0.3.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_library(xenon_core
    src/Atlanta/ATX/BinaryCodec.cpp
    src/Atlanta/ATX/BinaryFrameAdapter.cpp
    src/Atlanta/ATX/BinaryFrameAdapter.cpp
    src/Atlanta/GatewayBridge.cpp
    src/Atlanta/ATX/Operation.cpp
    src/Atlanta/ATX/Response.cpp
    src/Atlanta/ATX/RequestValidator.cpp
    src/Atlanta/ATXService.cpp
    src/Atlanta/Interface.cpp
    src/XSP/Application.cpp
    src/XSP/CP/SoftwareResponse.cpp
    src/XSP/CP/Endpoint.cpp
    src/XSP/Hach/Processor.cpp
    src/XSP/Hach/SoftwareResponse.cpp
    src/XSP/Hach/Runtime.cpp
)
target_include_directories(xenon_core PUBLIC include)
add_executable(xenon src/main.cpp)
target_link_libraries(xenon PRIVATE xenon_core)
target_compile_features(xenon_core PUBLIC cxx_std_20)
if(MSVC)
    target_compile_options(xenon_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(xenon_core PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()
include(CTest)
if(BUILD_TESTING)
    find_package(Threads REQUIRED)
    add_executable(xenon_tests
        tests/test_main.cpp
        tests/atx/BinaryCodecTests.cpp
        tests/atx/BinaryFrameAdapterTests.cpp
        tests/atx/GatewayBridgeTests.cpp
        tests/xsp/ApplicationTests.cpp
        tests/atx/AddressTests.cpp
        tests/atx/ValidationTests.cpp
        tests/atx/RoutingTests.cpp
        tests/atx/SingleFlightTests.cpp
        tests/cp/EndpointTests.cpp
        tests/hach/ProcessorTests.cpp
    )
    target_link_libraries(xenon_tests PRIVATE xenon_core Threads::Threads)
    target_include_directories(xenon_tests PRIVATE tests)
    add_test(NAME xenon_core_tests COMMAND xenon_tests)
endif()
