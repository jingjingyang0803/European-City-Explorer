import { useState } from 'react';
import { Card, Select, Stack, Text, Title, Group, Box, Tooltip, ActionIcon } from '@mantine/core';
import scoreColor from '../config/scoreColor';

import { categories } from '../config/categoryMetadata';
import { useCityData } from '../context/useCityData';
import CountryFlag from '../components/common/countryFlag';

import { SortAscendingIcon, SortDescendingIcon } from '@phosphor-icons/react';

function RankingChart({ cities }) {
  return (
    <Stack gap="xs">
      {cities.map((city, index) => {
        const score = Number(city.rankingScore.toFixed(1));

        return (
          <Box key={city.cityId}>
            <Group justify="space-between" mb={4} gap="xs">
              <Group gap="xs" wrap="nowrap">
                <Text size="sm" c="dimmed" w={28} ta="right">
                  {index + 1}.
                </Text>

                <Group gap={6}>
                  <CountryFlag countryCode={city.countryCode} width={30} />
                </Group>
                <Box>
                  <Text fw={600} size="sm">
                    {city.name}
                  </Text>
                  <Text size="xs" c="dimmed">
                    {city.country}
                  </Text>
                </Box>
              </Group>

              <Text fw={700} size="sm">
                {score}
              </Text>
            </Group>

            <Tooltip label={`${city.name}: ${score}/100`}>
              <Box
                ml={38}
                h={8}
                bg="gray.2"
                style={{
                  borderRadius: 6,
                  overflow: 'hidden',
                }}
              >
                <Box
                  h="100%"
                  w={`${Math.max(0, Math.min(100, score))}%`}
                  style={{
                    backgroundColor: scoreColor(score),
                    borderRadius: 6,
                    transition: 'width 200ms ease',
                  }}
                />
              </Box>
            </Tooltip>
          </Box>
        );
      })}
    </Stack>
  );
}

export default function RankingPage() {
  const { cities, scores } = useCityData();
  const [category, setCategory] = useState('overall');
  const [sortAscending, setSortAscending] = useState(false);

  const options = [
    {
      value: 'overall',
      label: 'Overall Score',
    },
    ...Object.entries(categories).map(([key, item]) => ({
      value: key,
      label: item.label,
    })),
  ];

  const citiesById = Object.fromEntries(cities.map((city) => [city.id, city]));
  const rankedCities = scores
    .map((score) => ({
      ...citiesById[score.cityId],
      cityId: score.cityId,
      name: citiesById[score.cityId]?.name ?? score.cityId,
      rankingScore:
        category === 'overall'
          ? score.overallScore
          : score.categoryScores?.[categories[category].apiKey],
    }))
    .filter((city) => city.rankingScore != null)
    .sort(
      (a, b) =>
        (sortAscending ? a.rankingScore - b.rankingScore : b.rankingScore - a.rankingScore) ||
        a.name.localeCompare(b.name)
    );

  const selectedLabel = options.find((option) => option.value === category)?.label;

  return (
    <Stack w="100%" miw={0}>
      <Card withBorder radius="md" p={{ base: 'md', sm: 'md' }} w="100%">
        <Stack gap="sm">
          <Stack gap={4}>
            <Title order={2}>City Rankings</Title>
            <Text size="sm" c="dimmed">
              See how European cities perform based on your preferences.
            </Text>
          </Stack>

          <Group justify="space-between" align="center" wrap="wrap" gap="md">
            <Stack gap={4}>
              <Title order={3}>{category === 'overall' ? 'Overall Score' : selectedLabel}</Title>
              <Text size="sm" c="dimmed">
                {rankedCities.length} cities · Scores out of 100
              </Text>
            </Stack>

            <Group gap="xs" align="end" wrap="nowrap">
              <Select
                label="Metric"
                data={options}
                value={category}
                onChange={(value) => setCategory(value || 'overall')}
                w={{ base: '100%', sm: 240 }}
                allowDeselect={false}
              />

              <Tooltip label={sortAscending ? 'Ascending' : 'Descending'}>
                <ActionIcon
                  variant="default"
                  size={36}
                  aria-label={sortAscending ? 'Sort descending' : 'Sort ascending'}
                  onClick={() => setSortAscending((prev) => !prev)}
                >
                  {sortAscending ? (
                    <SortAscendingIcon size={18} />
                  ) : (
                    <SortDescendingIcon size={18} />
                  )}
                </ActionIcon>
              </Tooltip>
            </Group>
          </Group>

          <RankingChart cities={rankedCities} />
        </Stack>
      </Card>
    </Stack>
  );
}
