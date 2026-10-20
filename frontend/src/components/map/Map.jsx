import { ComposableMap, Geographies, Geography, Marker } from 'react-simple-maps';

import { Card } from '@mantine/core';
import geography from '../../assets/geography.json';
import cities from '../../utils/cities';
import { calculateScore } from '../../utils/ranking';

import CapitalEntry from '../common/entries/CapitalEntry';
import Legend from './Legend';

const COLOR_COUNTRY_BACKGROUND = '#b1cdb0';
const COLOR_COUNTRY_BORDER = '#FFFFFF';
const COLOR_OCEAN = '#a0c4d8';

export default function Map({ appliedPreferences }) {
  return (
    <Card h="100%" p={0} style={{ overflow: 'hidden' }}>
      <Legend />

      <ComposableMap
        projection="geoAzimuthalEqualArea"
        preserveAspectRatio="xMidYMid slice"
        projectionConfig={{
          rotate: [-12, -54, 0],
          scale: 950,
        }}
        style={{
          width: '100%',
          height: '100%',
          background: COLOR_OCEAN,
          display: 'block',
        }}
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
              />
            ))
          }
        </Geographies>

        {cities.map((city) => (
          <Marker key={city.name} coordinates={city.coordinates}>
            <CapitalEntry capital={city} overallScore={calculateScore(city, appliedPreferences)} />
          </Marker>
        ))}
      </ComposableMap>
    </Card>
  );
}
