import { Badge, Divider, HoverCard, Text, Stack, Group } from '@mantine/core';
import { scoreColor } from '../../utils/scoreColor';
import categories from '../../data/categories';
import { apiCategoryKeys } from '../../utils/categoryKeys';

const showScore = (value) => (value == null ? 'N/A' : Number(value).toFixed(1));

export default function CityMarker({ city, scoreData }) {
  const overallScore = scoreData?.overallScore;
  return (
    <HoverCard withArrow shadow="md" openDelay={0} closeDelay={0} position="top">
      <HoverCard.Target>
        <g style={{ cursor: 'pointer' }}>
          <circle
            r={10}
            fill={overallScore == null ? '#A0A0A0' : scoreColor(overallScore)}
            stroke="#FFFFFF"
            strokeWidth={1.2}
          />
          {city.flag && (
            <text textAnchor="middle" dominantBaseline="central" fontSize={11}>
              {city.flag}
            </text>
          )}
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
            <Badge color={overallScore == null ? 'gray' : scoreColor(overallScore)}>
              {showScore(overallScore)}
            </Badge>
          </Group>
          <Divider />
          {Object.entries(categories).map(([key, { label }]) => {
            const value = scoreData?.categoryScores?.[apiCategoryKeys[key]];
            return (
              <Group key={key} justify="space-between" wrap="nowrap" gap={4}>
                <Text size="xs">{label}</Text>
                <Badge color={value == null ? 'gray' : scoreColor(value)}>{showScore(value)}</Badge>
              </Group>
            );
          })}
        </Stack>
      </HoverCard.Dropdown>
    </HoverCard>
  );
}
