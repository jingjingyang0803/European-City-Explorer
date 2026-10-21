import { useState } from 'react';
import { Card, Select, Stack, Text, Title, Group } from '@mantine/core';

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
    <Stack w="100%" miw={0}>
      <Card withBorder radius="md" p={{ base: 'md', sm: 'md' }} w="100%">
        <Stack gap="sm">
          <Stack gap={4}>
            <Title order={2}>City Rankings</Title>
            <Text size="sm" c="dimmed">
              Discover how European cities compare based on what matters most to you.
            </Text>
          </Stack>

          <Group justify="space-between" align="center" wrap="wrap" gap="md">
            <Stack gap={4}>
              <Title order={3}>{category === 'overall' ? 'Overall Score' : selectedLabel}</Title>
              <Text size="sm" c="dimmed">
                {rankedCities.length} cities · Scores out of 100
              </Text>
            </Stack>

            <Select
              label="Category"
              data={options}
              value={category}
              onChange={(value) => setCategory(value || 'overall')}
              w={{ base: '100%', sm: 240 }}
              allowDeselect={false}
            />
          </Group>

          <RankingChart cities={rankedCities} />
        </Stack>
      </Card>
    </Stack>
  );
}
