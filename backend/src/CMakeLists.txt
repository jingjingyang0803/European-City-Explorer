# backend/src/CMakeLists.txt
# Included by backend/CMakeLists.txt through add_subdirectory(src).
# Paths below are relative to THIS folder (src/), not to the project root.
# No project(), no FetchContent here: those live in the top-level file.

# ---- API clients: talk to external services (Eurostat, ...) -------------
add_library(eurostat_client STATIC api_clients/eurostat_client.cpp)
target_include_directories(eurostat_client PUBLIC api_clients)
target_link_libraries(eurostat_client PUBLIC nlohmann_json::nlohmann_json CURL::libcurl)

# ---- Application ---------------------------------------------------------
add_executable(backend main.cpp)
target_link_libraries(backend PRIVATE eurostat_client httplib::httplib)

# Optional developer tool: a standalone Eurostat demo program
# add_executable(eurostat_demo eurostat_demo_main.cpp)
# target_link_libraries(eurostat_demo PRIVATE eurostat_client)

# ---- Warnings ------------------------------------------------------------
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  foreach(tgt eurostat_client backend)
    target_compile_options(${tgt} PRIVATE -Wall -Wextra -Wpedantic)
  endforeach()
endif()
