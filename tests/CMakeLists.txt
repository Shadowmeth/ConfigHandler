find_package(CppUTest QUIET)

if(NOT CppUTest_FOUND)
  message(STATUS "CppUTest not found on system - fetching v4.0")
  include(FetchContent)

  # Don't built CppUTest's own self-tests
  set(TESTS OFF CACHE BOOL "" FORCE)
  set(TESTS_DETAILED OFF CACHE BOOL "" FORCE)

  FetchContent_Declare(CppUTest
    GIT_REPOSITORY https://github.com/cpputest/cpputest.git
    GIT_TAG v4.0
    GIT_SHALLOW TRUE
  )
  FetchContent_MakeAvailable(CppUTest)
endif()

# Test runner
add_executable(ConfigHandlerTests
  AllTests.cpp # main() -> CommandLineTestRunner
  ConfigHandlerTests.cpp # TEST_GROUP(ConfigHandlerGroup) ...
  ${PROJECT_SOURCE_DIR}/mocks/mockFile2.cpp
)

target_include_directories(ConfigHandlerTests
  PRIVATE
  ${PROJECT_SOURCE_DIR}/mocks
)

target_link_libraries(ConfigHandlerTests
  PRIVATE
  ConfigHandler::ConfigHandler
  CppUTest
  CppUTestExt
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(ConfigHandlerTests PRIVATE
    -Wall -Wextra
  )
endif()
