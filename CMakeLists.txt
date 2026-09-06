cmake_minimum_required(VERSION 3.28)

project(wab3
    VERSION 1.0.0
    DESCRIPTION "C++ web3 library for native, wasm, and android"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable build of tests
option(BUILD_TESTS "Build unit tests" ON)
#Enable macro WAB_RUNTIME_CHECKS that compiles extra checks which throw on invalid usage
option(WAB3_ENABLE_VALIDATION "Enable additional runtime validation" OFF)
option(WAB3_WASM_NATIVE_EXCEPTIONS
    "Use native WebAssembly exceptions instead of Emscripten JavaScript exceptions" OFF)

#Choose platform sources
if(EMSCRIPTEN)
    message(STATUS "Building for WebAssembly (Emscripten)")
    set(WAB_PLATFORM wasm)
elseif(ANDROID)
    message(STATUS "Building for Android")
    set(WAB_PLATFORM ndk)
elseif(WIN32)
    message(STATUS "Building for Windows")
    set(WAB_PLATFORM windows)
elseif(UNIX)
    message(STATUS "Building for Linux/Unix")
    set(WAB_PLATFORM linux)
else()
    message(FATAL_ERROR "Unsupported platform")
endif()


# Make git submodules found first if present
list(PREPEND CMAKE_PREFIX_PATH "${CMAKE_CURRENT_SOURCE_DIR}/3rdparty")

#External dependancies
#find_package(Boost CONFIG REQUIRED COMPONENTS multiprecision) # For long integers operations
#find_package(secp256k1 REQUIRED) #for secp256k1 ops
#find_package(openssl REQUIRED) #For secret generation

#The project's lib
add_library(wab3)
target_include_directories(wab3 PUBLIC .)
target_include_directories(wab3 PUBLIC ./core)
target_compile_features(wab3 PUBLIC cxx_std_20) # Propagate C++20 requirement to users
if(WIN32)
    target_link_libraries(wab3 PRIVATE bcrypt)
endif()
if(EMSCRIPTEN)
    if(WAB3_WASM_NATIVE_EXCEPTIONS)
        set(WAB3_WASM_EXCEPTION_FLAG "-fwasm-exceptions")
    else()
        set(WAB3_WASM_EXCEPTION_FLAG "-fexceptions")
    endif()

    # Propagate the selected exception ABI to code that links against wab3.
    target_compile_options(wab3 PUBLIC "${WAB3_WASM_EXCEPTION_FLAG}")
    target_link_options(wab3 INTERFACE "${WAB3_WASM_EXCEPTION_FLAG}")
endif()
file( GLOB_RECURSE
  PLAT_COMMON_SOURCES
  ./platforms/interface/*.cpp
)
target_sources(wab3 PRIVATE ./core/bigint256.cpp)
target_sources(wab3 PRIVATE ${PLAT_COMMON_SOURCES})
file( GLOB_RECURSE
  PLAT_SOURCES
  ./platforms/${WAB_PLATFORM}/*.cpp
)
target_sources(wab3 PRIVATE ${PLAT_SOURCES})


if(BUILD_TESTS STREQUAL "ON")
    include(CTest)

    find_package(GTest)
    if(NOT ${GTest_FOUND})
        include(FetchContent)
        FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.17.0
        )
        FetchContent_MakeAvailable(googletest)
    endif()

    #The test executable
    add_executable(platform_tests)
    file( GLOB_RECURSE
    PLAT_TEST_SOURCES
    ./platforms/tests/*.cpp
    )
    target_sources(platform_tests PRIVATE ${PLAT_TEST_SOURCES})
    target_link_libraries(platform_tests PRIVATE wab3 GTest::gtest)

    if(EMSCRIPTEN)
        find_program(NODE_EXECUTABLE NAMES node nodejs REQUIRED)
        set_target_properties(platform_tests PROPERTIES SUFFIX ".html")
        target_link_options(platform_tests PRIVATE
            "-sENVIRONMENT=web,node"
            "-sEXIT_RUNTIME=1"
        )
        add_test(NAME platform_tests
                COMMAND "${NODE_EXECUTABLE}" "$<TARGET_FILE_DIR:platform_tests>/$<TARGET_FILE_BASE_NAME:platform_tests>.js")
    else()
        add_test(NAME platform_tests
                COMMAND platform_tests)
    endif()
endif()

