cmake_minimum_required(VERSION 3.20)
project(Xenon VERSION 0.4.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(XENON_WITH_DPP "Build the Discord Gateway using D++" ON)

add_library(xenon_core
    src/Atlanta/ATX/BinaryCodec.cpp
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
    src/XSP/Hach/ArgumentParser.cpp
    src/XSP/Hach/CommandRegistry.cpp
    src/XSP/Hach/CommandProcessor.cpp
    src/XSP/Hach/SoftwareResponse.cpp
    src/XSP/Hach/Runtime.cpp
)
target_include_directories(xenon_core PUBLIC include)
target_compile_features(xenon_core PUBLIC cxx_std_20)

add_executable(xenon src/main.cpp)
target_link_libraries(xenon PRIVATE xenon_core)

if(XENON_WITH_DPP)
    find_path(DPP_INCLUDE_DIR dpp/dpp.h HINTS "$ENV{PREFIX}/include")
    find_library(DPP_LIBRARY NAMES dpp HINTS "$ENV{PREFIX}/lib")
    if(NOT DPP_INCLUDE_DIR OR NOT DPP_LIBRARY)
        message(FATAL_ERROR "D++ was not found. Run ./termux-setup.sh or install D++ development files.")
    endif()
    target_sources(xenon PRIVATE src/Atlanta/DppGateway.cpp)
    target_include_directories(xenon PRIVATE "${DPP_INCLUDE_DIR}")
    target_link_libraries(xenon PRIVATE "${DPP_LIBRARY}")
    target_compile_definitions(xenon PRIVATE XENON_HAS_DPP=1)
endif()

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
        tests/hach/CommandProcessorTests.cpp
    )
    target_link_libraries(xenon_tests PRIVATE xenon_core Threads::Threads)
    target_include_directories(xenon_tests PRIVATE tests)
    add_test(NAME xenon_core_tests COMMAND xenon_tests)
endif()
