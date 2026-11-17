# Package all domain, data, and service logic into a library target
add_library(backend_lib STATIC
    domain/Catalogue.cpp
    data_layer/storage/ObservationCache.cpp
    data_layer/provision/ObservationProvider.cpp
    data_layer/ingestion/ObservationIngestor.cpp
    data_layer/ingestion/adapter/CurlClient.cpp
    data_layer/ingestion/adapter/EurostatAdapter.cpp
    data_layer/ingestion/adapter/WorldBankAdapter.cpp
    data_layer/ingestion/adapter/OverpassAdapter.cpp
    data_layer/ingestion/adapter/OpenMeteoAdapter.cpp
    data_layer/ingestion/adapter/OpenAlexAdapter.cpp
    http_layer/CityRoutes.cpp
    service_layer/scoring/ScoringService.cpp
    service_layer/facade/CityExplorerFacade.cpp
)

# Expose 'src' as a public include path for consumers (like tests)
target_include_directories(backend_lib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Link third-party dependencies to the library
target_link_libraries(backend_lib PUBLIC
    CURL::libcurl
    httplib::httplib
    nlohmann_json::nlohmann_json
    Threads::Threads
)

# Define the actual server executable using main.cpp
add_executable(backend main.cpp)
target_link_libraries(backend PRIVATE backend_lib)