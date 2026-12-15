cmake_minimum_required(VERSION 3.14)

project(Shell LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


# Only the tokenizer for now, because that's what the tests cover.
add_library(rkshell_tokenizer
    src/tokenizer/tokenize.cpp
)

target_include_directories(rkshell_tokenizer PUBLIC include)


add_executable(rkshell
    src/main.cpp
    src/executor/executor.cpp
    src/parser/parser.cpp
    src/process/process.cpp
    src/signal/signal.cpp
)

target_link_libraries(rkshell PRIVATE rkshell_tokenizer)


# `include(CTest)` defines the standard BUILD_TESTING option (default ON)
# and calls enable_testing(), which is what makes `ctest` work.
include(CTest)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
