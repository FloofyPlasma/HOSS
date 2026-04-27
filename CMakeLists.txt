cmake_minimum_required(VERSION 3.30)
project(hoss CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

include(cmake/CPM.cmake)
include(cmake/Dependencies.cmake)
include(cmake/CompilerOptions.cmake)
include(cmake/ClangTidy.cmake)

add_subdirectory(engine)
add_subdirectory(game)

add_executable(hoss main.cpp)
target_link_libraries(hoss
  PRIVATE
    hoss::compiler_options
    hoss::engine
    hoss::game
)

hoss_enable_tidy(hoss)
