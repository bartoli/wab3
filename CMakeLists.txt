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

#The project's lib
add_library(wab3)
target_include_directories(wab3 PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>)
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
  CORE_SOURCES
  ./src/*.cpp
)
target_sources(wab3 PRIVATE ${CORE_SOURCES})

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
        set(INSTALL_GTEST OFF CACHE BOOL "Install GoogleTest" FORCE)
        FetchContent_MakeAvailable(googletest)
    endif()

    #The test executable
    add_executable(test_wab3)
    file( GLOB_RECURSE
    PLAT_TEST_SOURCES
    ./tests/*.cpp
    )
    target_sources(test_wab3 PRIVATE ${PLAT_TEST_SOURCES})
    target_link_libraries(test_wab3 PRIVATE wab3 GTest::gtest)

    if(EMSCRIPTEN)
        find_program(NODE_EXECUTABLE NAMES node nodejs REQUIRED)
        set_target_properties(test_wab3 PROPERTIES SUFFIX ".html")
        target_link_options(test_wab3 PRIVATE
            "-sENVIRONMENT=web,node"
            "-sEXIT_RUNTIME=1"
        )
        add_test(NAME test_wab3
                COMMAND "${NODE_EXECUTABLE}" "$<TARGET_FILE_DIR:test_wab3>/$<TARGET_FILE_BASE_NAME:test_wab3>.js")
    else()
        add_test(NAME test_wab3
                COMMAND test_wab3)
    endif()
endif()

include(GNUInstallDirs)
install(TARGETS wab3
    EXPORT wab3Targets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(FILES
    include/bigint256.hpp
    include/bigint256_constexpr.hpp
    include/keys.hpp
    include/keys_constexpr.hpp
    include/secp256k1.hpp
    include/secrets.hpp
    include/sha256.hpp
    include/sha256_constexpr.hpp
    include/w3stdint.h
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/core
)
install(EXPORT wab3Targets
    FILE wab3Targets.cmake
    NAMESPACE wab3::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/wab3
)