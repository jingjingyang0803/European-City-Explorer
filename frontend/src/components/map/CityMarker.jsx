import { Badge, Divider, HoverCard, Text, Stack, Group } from '@mantine/core';
import categories from '../../config/categoryMetadata';
import scoreColor from '../../config/scoreColor';
import { WarningIcon } from '@phosphor-icons/react';
import CountryFlag from '../common/countryFlag';

const showScore = (value) => (value == null ? 'N/A' : Number(value).toFixed(1));

export default function CityMarker({ city, scoreData, issues = [] }) {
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
            <Badge color={overallScore == null ? 'gray' : scoreColor(overallScore)}>
              {showScore(overallScore)}
            </Badge>
          </Group>
          <Divider />
          {Object.entries(categories).map(([key, { label }]) => {
            const value = scoreData?.categoryScores?.[categories[key].apiKey];
            return (
              <Group key={key} justify="space-between" wrap="nowrap" gap={4}>
                <Text size="xs">{label}</Text>
                <Badge color={value == null ? 'gray' : scoreColor(value)}>{showScore(value)}</Badge>
              </Group>
            );
          })}
          {issues.length > 0 && (
            <>
              <Divider />

              <Group gap={6} wrap="nowrap">
                <WarningIcon size={16} color="var(--mantine-color-orange-6)" />
                <Text size="xs" c="orange.7" fw={500}>
                  Data retrieval {issues.length === 1 ? 'issue' : 'issues'}
                </Text>
              </Group>

              {issues.map((issue, index) => (
                <Stack key={`${issue.metricId}-${issue.year}-${index}`} gap={2} pl={22}>
                  <Group justify="space-between" gap={4}>
                    <Text size="xs" fw={500}>
                      {issue.source}
                    </Text>
                    <Text size="xs" c="dimmed">
                      {issue.reason.replaceAll('_', ' ')}
                    </Text>
                  </Group>

                  <Text size="xs" c="dimmed">
                    Metric {issue.metricId} · {issue.year}
                  </Text>
                </Stack>
              ))}
            </>
          )}
        </Stack>
      </HoverCard.Dropdown>
    </HoverCard>
  );
}
