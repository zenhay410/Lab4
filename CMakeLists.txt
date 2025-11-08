cmake_minimum_required(VERSION 3.10)
project(oop_lab4_14)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror=maybe-uninitialized")

# === GTest ===
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.0
  TLS_VERIFY false
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# === Library ===
add_library(${CMAKE_PROJECT_NAME}_lib
    src/pentagon.cpp
    src/hexagon.cpp
    src/octagon.cpp
    src/geometry.cpp
)

target_include_directories(${CMAKE_PROJECT_NAME}_lib PUBLIC include)

# === Executable ===
add_executable(${CMAKE_PROJECT_NAME}_exe src/main.cpp)
target_link_libraries(${CMAKE_PROJECT_NAME}_exe PRIVATE ${CMAKE_PROJECT_NAME}_lib)
target_include_directories(${CMAKE_PROJECT_NAME}_exe PUBLIC include)

# === Tests ===
enable_testing()
add_executable(tests tests/tests_figures.cpp)
target_link_libraries(tests PRIVATE ${CMAKE_PROJECT_NAME}_lib gtest_main)
add_test(NAME Lab4Tests COMMAND tests)
