import { Badge, Divider, HoverCard, Text, Stack, Group } from '@mantine/core';
import categories from '../../config/categoryMetadata';
import { WarningIcon } from '@phosphor-icons/react';
import CountryFlag from '../common/countryFlag';

import rankColor from '../../config/rankColor';

export default function CityMarker({ city, rank, totalRanks }) {
  return (
    <HoverCard withArrow shadow="md" openDelay={0} closeDelay={0} position="top">
      <HoverCard.Target>
        <g style={{ cursor: 'pointer' }}>
          <circle r={10} fill={rankColor(rank, totalRanks)} stroke="#FFFFFF" strokeWidth={1.2} />

          <foreignObject x={-10} y={-10} width={20} height={20}>
            <div
              style={{
                width: '100%',
                height: '100%',
                display: 'flex',
                alignItems: 'center',
                justifyContent: 'center',
              }}
            >
              <CountryFlag countryCode={city.countryCode} width={12} />
            </div>
          </foreignObject>
        </g>
      </HoverCard.Target>
      <HoverCard.Dropdown p={0} w={190}>
        <Stack gap={7} p="xs">
          <Group justify="space-between" align="center" wrap="nowrap" gap={4}>
            <div style={{ minWidth: 0 }}>
              <Text fw={600} size="sm">
                {city.name}
              </Text>
              <Text size="xs" c="dimmed">
                {city.country}
              </Text>
            </div>
            <Badge color={rankColor(rank, totalRanks)}>
              {rank != null ? `No. ${rank}` : 'N/A'}
            </Badge>
          </Group>
          <Divider />
          {Object.entries(categories).map(([key, { label }]) => {
            return (
              <Group key={key} justify="space-between" wrap="nowrap" gap={4}>
                <Text size="xs">{label}</Text>
                <Badge variant="filled" color={rank == null ? 'gray' : rankColor(rank, totalRanks)}>
                  {rank != null ? `No. ${rank}` : 'N/A'}
                </Badge>{' '}
              </Group>
            );
          })}
        </Stack>
      </HoverCard.Dropdown>
    </HoverCard>
  );
}
