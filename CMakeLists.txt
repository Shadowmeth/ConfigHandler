cmake_minimum_required(VERSION 3.16.0)
project(ConfigHandler)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Only expose the test option when this is the top-level project;
# a parent project consuming ConfigHandler usually doesn't want our tests.
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  option(CONFIGHANDLER_BUILD_TESTS "Build ConfigHandler unit tests" ON)
else()
  option(CONFIGHANDLER_BUILD_TESTS "Build ConfigHandler unit tests" OFF)
endif()

# RapidJSON is header-only: wrap it in an INTERFACE target so consumers
# just inherit the include path (no compilation involved).
add_library(rapidjson INTERFACE)
target_include_directories(rapidjson INTERFACE
  ${CMAKE_CURRENT_SOURCE_DIR}/vendor/rapidjson/include
)

# Enables std::string overloads throughout RapidJSON's API
target_compile_definitions(rapidjson INTERFACE RAPIDJSON_HAS_STDSTRING=1)

# The library itself
add_library(ConfigHandler
  src/ConfigHandler.cpp
)
add_library(ConfigHandler::ConfigHandler ALIAS ConfigHandler)

target_include_directories(ConfigHandler
  PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
  ${CMAKE_CURRENT_SOURCE_DIR}/common
)

# PUBLIC if ConfigHandler.h exposes rapidjson types to callers.
# Switch to PRIVATE if RapidJSON stays hidden inside the .cpp.
target_link_libraries(ConfigHandler
  PUBLIC
  rapidjson
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(ConfigHandler PRIVATE
    -Wall -Wextra -Wpedantic
  )
endif()

# Tests
if(CONFIGHANDLER_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
