export const mockFailures = [
  {
    cityId: 1,
    metricId: 7,
    source: 'worldbank',
    year: 2025,
    reason: 'TIMEOUT',
    detail: 'Request timed out',
  },
  {
    cityId: 2,
    metricId: 17,
    source: 'eurostat',
    year: 2025,
    reason: 'HTTP_ERROR',
    detail: 'HTTP 503 Service Unavailable',
  },
  {
    cityId: 3,
    metricId: 22,
    source: 'eurostat',
    year: 2025,
    reason: 'PARSE_ERROR',
    detail: 'Invalid JSON response',
  },
];
