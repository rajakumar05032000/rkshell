include(FetchContent)

# Download GoogleTest at configure time and make its CMake targets available.
# Nothing needs to be installed on the machine.
#
# NOTE: github.com / codeload.github.com are unreachable on this network, so we
# use Google's official mirror of the same repository instead. The archive is
# the v1.17.0 tag, extracted at the top level.
FetchContent_Declare(
    googletest
    URL https://chromium.googlesource.com/external/github.com/google/googletest/+archive/refs/tags/v1.17.0.tar.gz
    # No URL_HASH: googlesource generates the archive on the fly, so the bytes
    # (gzip metadata) differ on every request even though the tree is identical.
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    TIMEOUT 30
)

# GoogleTest's own options: don't install it, don't build its samples.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)


add_executable(rkshell_tests
    tokenizer_test.cpp
)

target_link_libraries(rkshell_tests PRIVATE
    rkshell_tokenizer
    GTest::gtest_main   # gtest + a main() that runs all tests
)


include(GoogleTest)

# Registers every TEST() in rkshell_tests with CTest, so each test is
# individually visible/runnable via `ctest -R <name>`.
gtest_discover_tests(rkshell_tests)
