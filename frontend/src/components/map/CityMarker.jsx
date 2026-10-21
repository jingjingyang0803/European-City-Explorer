import { Badge, Divider, HoverCard, Text, Stack, Group, Image } from '@mantine/core';

import { scoreColor } from '../../utils/scoring';
import categories from '../../data/categories';
import cityImages from '../../data/cityImages';

export default function CityMarker({ capital, overallScore }) {
  const image = cityImages[capital.name];

  return (
    <HoverCard withArrow shadow="md" openDelay={0} closeDelay={0} position="top">
      <HoverCard.Target>
        <g style={{ cursor: 'pointer' }}>
          <circle r={10} fill={scoreColor(overallScore)} stroke="#FFFFFF" strokeWidth={1.2} />
          <text textAnchor="middle" dominantBaseline="central" fontSize={11}>
            {capital.flag}
          </text>
        </g>
      </HoverCard.Target>

      <HoverCard.Dropdown p={0} w={180}>
        {image?.src && (
          <Image
            src={image.src}
            h={85}
            fit="cover"
            alt={`View of ${capital.name}`}
            loading="lazy"
          />
        )}
        <Stack gap={7} p="xs">
          <Group justify="space-between" align="center" wrap="nowrap" gap={4}>
            <div style={{ minWidth: 0 }}>
              <Text fw={600} size="sm" lh={1.2}>
                {capital.name}
              </Text>
              <Text size="xs" c="dimmed" lh={1.2}>
                {capital.country}
              </Text>
            </div>

            <Badge size="md" color={scoreColor(overallScore)}>
              {overallScore}
            </Badge>
          </Group>

          <Divider />

          {Object.entries(categories).map(([key, { label }]) => (
            <Group key={key} justify="space-between" align="center" wrap="nowrap" gap={4}>
              <Text size="xs" lh={1.3}>
                {label}
              </Text>

              <Badge size="sm" color={scoreColor(capital.scores[key])} style={{ flexShrink: 0 }}>
                {capital.scores[key]}
              </Badge>
            </Group>
          ))}
        </Stack>
      </HoverCard.Dropdown>
    </HoverCard>
  );
}
