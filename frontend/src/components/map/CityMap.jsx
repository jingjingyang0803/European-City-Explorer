import { useState } from 'react';
import { ActionIcon, Card, Stack, Tooltip } from '@mantine/core';
import { CursorIcon, PlusIcon, MinusIcon } from '@phosphor-icons/react';

import { ComposableMap, Geographies, Geography, Marker, ZoomableGroup } from 'react-simple-maps';

import geography from '../../assets/geography.json';
import { useCityData } from '../../context/useCityData';

import CityMarker from './CityMarker';
import MapLegend from './MapLegend';

const COLOR_COUNTRY_BACKGROUND = '#b1cdb0';
const COLOR_COUNTRY_BORDER = '#FFFFFF';
const COLOR_OCEAN = '#a0c4d8';

const DEFAULT_POSITION = [12, 54];
const DEFAULT_ZOOM = 1;
const MIN_ZOOM = 1;
const MAX_ZOOM = 5;
const ZOOM_STEP = 0.5;

export default function CityMap() {
  const { cities, scores, failures = [] } = useCityData();
  const scoresById = Object.fromEntries(scores.map((s) => [s.cityId, s]));
  const ranksById = Object.fromEntries(
    scores.sort((a, b) => b.overallScore - a.overallScore).map((s, index) => [s.cityId, index + 1])
  );

  const issuesByCity = failures.reduce((groups, failure) => {
    if (!['TIMEOUT', 'HTTP_ERROR', 'PARSE_ERROR'].includes(failure.reason)) {
      return groups;
    }

    (groups[failure.cityId] ??= []).push(failure);

    return groups;
  }, {});

  const [position, setPosition] = useState({
    coordinates: DEFAULT_POSITION,
    zoom: DEFAULT_ZOOM,
  });

  function handleZoomIn() {
    setPosition((current) => ({
      ...current,
      zoom: Math.min(current.zoom + ZOOM_STEP, MAX_ZOOM),
    }));
  }

  function handleZoomOut() {
    setPosition((current) => ({
      ...current,
      zoom: Math.max(current.zoom - ZOOM_STEP, MIN_ZOOM),
    }));
  }

  function handleReset() {
    setPosition({
      coordinates: [...DEFAULT_POSITION],
      zoom: DEFAULT_ZOOM,
    });
  }

  return (
    <Card
      h="100%"
      p={0}
      style={{
        position: 'relative',
        overflow: 'hidden',
      }}
    >
      <MapLegend />

      <ComposableMap
        projection="geoAzimuthalEqualArea"
        projectionConfig={{
          rotate: [-12, -54, 0],
          scale: 950,
        }}
        style={{
          display: 'block',
          width: '100%',
          height: '100%',
          background: COLOR_OCEAN,
        }}
      >
        <ZoomableGroup
          center={position.coordinates}
          zoom={position.zoom}
          minZoom={MIN_ZOOM}
          maxZoom={MAX_ZOOM}
          translateExtent={[
            [-30, -30],
            [830, 630],
          ]}
          onMoveEnd={setPosition}
        >
          <Geographies geography={geography}>
            {({ geographies }) =>
              geographies.map((geo) => (
                <Geography
                  key={geo.rsmKey}
                  geography={geo}
                  fill={COLOR_COUNTRY_BACKGROUND}
                  stroke={COLOR_COUNTRY_BORDER}
                  strokeWidth={0.4}
                  style={{
                    default: { outline: 'none' },
                    hover: { outline: 'none' },
                    pressed: { outline: 'none' },
                  }}
                />
              ))
            }
          </Geographies>

          {cities.map((city) => (
            <Marker key={city.id} coordinates={[city.longitude, city.latitude]}>
              <CityMarker
                city={city}
                scoreData={scoresById[city.id]}
                rank={ranksById[city.id]}
                totalRanks={scores.length}
                issues={issuesByCity[city.id] ?? []}
              />
            </Marker>
          ))}
        </ZoomableGroup>
      </ComposableMap>

      <Stack
        gap="xs"
        style={{
          position: 'absolute',
          right: 16,
          bottom: 16,
          zIndex: 10,
        }}
      >
        <Tooltip label="Reset map view" position="left">
          <ActionIcon
            size={44}
            radius="xl"
            color="dark"
            variant="white"
            onClick={handleReset}
            aria-label="Reset map view"
          >
            <CursorIcon size={24} weight="fill" />
          </ActionIcon>
        </Tooltip>

        <Stack gap={1}>
          <Tooltip label="Zoom in" position="left">
            <ActionIcon
              size={44}
              radius="xl"
              color="dark"
              variant="white"
              onClick={handleZoomIn}
              disabled={position.zoom >= MAX_ZOOM}
              aria-label="Zoom in"
            >
              <PlusIcon size={24} weight="bold" />
            </ActionIcon>
          </Tooltip>

          <Tooltip label="Zoom out" position="left">
            <ActionIcon
              size={44}
              radius="xl"
              color="dark"
              variant="white"
              onClick={handleZoomOut}
              disabled={position.zoom <= MIN_ZOOM}
              aria-label="Zoom out"
            >
              <MinusIcon size={24} weight="bold" />
            </ActionIcon>
          </Tooltip>
        </Stack>
      </Stack>
    </Card>
  );
}
