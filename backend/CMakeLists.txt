cmake_minimum_required(VERSION 3.20)
project(backend LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(httplib
  GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
  GIT_TAG v0.61.0)
FetchContent_MakeAvailable(httplib)

add_executable(backend src/main.cpp)
target_link_libraries(backend PRIVATE httplib::httplib)
target_compile_definitions(backend PRIVATE
  FRONTEND_DIST_DIR="${CMAKE_CURRENT_SOURCE_DIR}/../frontend/dist")