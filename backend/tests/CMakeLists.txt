# Fetch Catch2 v3 for unit testing
include(FetchContent)

# Disable Catch2's own internal tests and examples to speed up compilation
set(CATCH_BUILD_TESTING OFF CACHE BOOL "" FORCE)
set(CATCH_BUILD_EXTRA_TESTS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.5.2
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(Catch2)

# Define the unit test executable
add_executable(unit_tests
    cache_test.cpp
    scoring_test.cpp
)

# Link backend core library and Catch2 with automatic main
target_link_libraries(unit_tests PRIVATE
    backend_lib
    Catch2::Catch2WithMain
)

# Register with CTest to run `ctest` in the build folder
include(Catch)
catch_discover_tests(unit_tests)