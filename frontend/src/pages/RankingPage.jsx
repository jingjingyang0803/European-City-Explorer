import { useState } from 'react';
import { Card, Select, Stack, Text, Title } from '@mantine/core';

import categories from '../data/categories';
import { getRanking } from '../utils/ranking';
import RankingChart from '../components/ranking/RankingChart';

export default function RankingPage({ appliedPreferences }) {
  const [category, setCategory] = useState('overall');

  const options = [
    {
      value: 'overall',
      label: 'Overall (weighted)',
    },
    ...Object.entries(categories).map(([key, item]) => ({
      value: key,
      label: item.label,
    })),
  ];

  const rankedCities = getRanking(category, appliedPreferences);

  const selectedLabel = options.find((option) => option.value === category)?.label;

  return (
    <Stack p={{ base: 'xs', sm: 'md' }}>
      <Card withBorder radius="md" p={{ base: 'md', sm: 'xl' }}>
        <Stack gap="xl">
          <Stack gap={4}>
            <Title order={2}>City Rankings</Title>

            <Text size="sm" c="dimmed">
              Rank European cities based on your priorities. Adjust the category weights to explore
              how your preferences affect the rankings.
            </Text>
          </Stack>

          <Select
            label="Rank cities by"
            data={options}
            value={category}
            onChange={(value) => setCategory(value || 'overall')}
            maw={320}
            allowDeselect={false}
          />

          <Stack gap={4}>
            <Title order={3}>{selectedLabel} Ranking</Title>

            <Text size="sm" c="dimmed">
              {rankedCities.length} cities · Scores from 0 to 100
            </Text>
          </Stack>

          <RankingChart cities={rankedCities} />
        </Stack>
      </Card>
    </Stack>
  );
}
