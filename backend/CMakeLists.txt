
cmake_minimum_required(VERSION 3.20)
project(backend LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
foreach(cfg IN ITEMS DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${cfg} ${CMAKE_BINARY_DIR}/bin)
endforeach()

# ---- Third-party dependencies ----
# libcurl comes from the system (Ubuntu: sudo apt install libcurl4-openssl-dev)
find_package(CURL REQUIRED)

if(POLICY CMP0135)
  cmake_policy(SET CMP0135 NEW)   # silences a download-timestamp warning on newer CMake
endif()

include(FetchContent)
FetchContent_Declare(httplib
  GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
  GIT_TAG v0.61.0)
FetchContent_Declare(json
  URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz)
FetchContent_MakeAvailable(httplib json)


add_subdirectory(src)

# Tests: enable once tests/ has its own CMakeLists.txt
# enable_testing()
# add_subdirectory(tests)
