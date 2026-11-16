cmake_minimum_required(VERSION 3.20)
project(backend LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
foreach(cfg IN ITEMS DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${cfg} ${CMAKE_BINARY_DIR}/bin)
endforeach()

include(FetchContent)

set(BUILD_CURL_EXE OFF CACHE BOOL "" FORCE)
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
set(CURL_USE_SCHANNEL ON CACHE BOOL "" FORCE)

FetchContent_Declare(curl
  GIT_REPOSITORY https://github.com/curl/curl.git
  GIT_TAG curl-8_5_0
  GIT_SHALLOW TRUE)
FetchContent_Declare(httplib
  GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
  GIT_TAG v0.61.0
  GIT_SHALLOW TRUE)
FetchContent_Declare(json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.11.3
  GIT_SHALLOW TRUE)

FetchContent_MakeAvailable(curl httplib json)

add_executable(backend
  src/main.cpp
  src/domain/Catalogue.cpp
  src/data_layer/storage/ObservationCache.cpp
  src/data_layer/provision/ObservationProvider.cpp
  src/data_layer/ingestion/ObservationIngestor.cpp
  src/data_layer/ingestion/adapter/CurlClient.cpp
  src/data_layer/ingestion/adapter/EurostatAdapter.cpp
  src/data_layer/ingestion/adapter/WorldBankAdapter.cpp
  src/data_layer/ingestion/adapter/OverpassAdapter.cpp
  src/data_layer/ingestion/adapter/OpenMeteoAdapter.cpp
  src/data_layer/ingestion/adapter/OpenAlexAdapter.cpp
  src/http_layer/CityRoutes.cpp
  src/service_layer/scoring/ScoringService.cpp
  src/service_layer/facade/CityExplorerFacade.cpp
)
target_include_directories(backend PRIVATE src)
find_package(Threads REQUIRED)
target_link_libraries(backend PRIVATE
  CURL::libcurl
  httplib::httplib
  nlohmann_json::nlohmann_json
  Threads::Threads
)