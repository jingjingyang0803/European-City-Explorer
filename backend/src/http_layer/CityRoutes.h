#pragma once

#include "service_layer/DummyCityService.h"

#include <httplib.h>

void registerCityRoutes(httplib::Server &server, const dummy::DummyCityService &service);