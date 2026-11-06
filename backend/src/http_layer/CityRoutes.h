#pragma once

#include "service_layer/facade/CityExplorerFacade.h"

#include <httplib.h>

void registerCityRoutes(httplib::Server &server,
                        const service_layer::CityExplorerFacade &service);