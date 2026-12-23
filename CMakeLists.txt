cmake_minimum_required(VERSION 3.16)

project(image_processing_pipeline
        VERSION 1.0.0
        DESCRIPTION "Scriptable RGB image editor driven by .scrim scripts"
        LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default to a Debug build when the user does not pick one (single-config generators).
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

option(ENABLE_SANITIZERS "Build with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

# --- Core library: every source file except the two entry points ---------------
file(GLOB_RECURSE PROG_CORE_SOURCES CONFIGURE_DEPENDS "src/*.cpp")

add_library(prog_core STATIC ${PROG_CORE_SOURCES})
target_include_directories(prog_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# --- Warnings ------------------------------------------------------------------
if(MSVC)
    target_compile_options(prog_core PRIVATE /W4)
else()
    target_compile_options(prog_core PRIVATE -Wall -Wextra -pedantic)
endif()

# --- Sanitizers (AddressSanitizer + UndefinedBehaviorSanitizer) ----------------
if(ENABLE_SANITIZERS AND NOT MSVC)
    add_compile_options(-fsanitize=address -fsanitize=undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address -fsanitize=undefined)
endif()

# --- Executables ---------------------------------------------------------------
add_executable(runscrim main/RunScrim.cpp)
target_link_libraries(runscrim PRIVATE prog_core)

add_executable(tester main/Tester.cpp)
target_link_libraries(tester PRIVATE prog_core)

# libm is a separate library on Linux (stb uses math functions).
if(UNIX AND NOT APPLE)
    target_link_libraries(prog_core PUBLIC m)
endif()

# --- Tests ---------------------------------------------------------------------
enable_testing()
# The scrims reference fixtures and outputs with paths relative to the project
# root, so the test must run from there.
add_test(NAME scrims
         COMMAND tester ${CMAKE_CURRENT_SOURCE_DIR}
         WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
