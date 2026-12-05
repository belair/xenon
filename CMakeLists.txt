cmake_minimum_required(VERSION 3.20)
project(Xenon VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(xenon_core
    src/Atlanta/ATX/Protocol.cpp
    src/Atlanta/ATXService.cpp
    src/Atlanta/Interface.cpp
    src/XSP/CP/SoftwareResponse.cpp
    src/XSP/CP/Endpoint.cpp
    src/XSP/Hach/Processor.cpp
    src/XSP/Hach/Runtime.cpp
)

target_include_directories(xenon_core PUBLIC include)
target_compile_features(xenon_core PUBLIC cxx_std_20)

if(MSVC)
    target_compile_options(xenon_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(xenon_core PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(xenon_tests tests/core_tests.cpp)
    target_link_libraries(xenon_tests PRIVATE xenon_core)
    add_test(NAME xenon_core_tests COMMAND xenon_tests)
endif()
