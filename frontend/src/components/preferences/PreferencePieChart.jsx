import { Box, Group, Stack, Text, Title, useMantineTheme } from '@mantine/core';
import categories from '../../utils/categories';

export default function PreferencePieChart({ preferences }) {
  const theme = useMantineTheme();
  const entries = Object.entries(categories);

  const total = entries.reduce((sum, [key]) => sum + preferences[key], 0);

  let currentPercentage = 0;

  const segments = entries.map(([key, category]) => {
    const percentage = total > 0 ? (preferences[key] / total) * 100 : 0;

    const start = currentPercentage;
    currentPercentage += percentage;

    return {
      key,
      label: category.label,
      color: theme.colors[category.color][6],
      percentage,
      start,
      end: currentPercentage,
    };
  });

  const gradient = `conic-gradient(
    ${segments.map((segment) => `${segment.color} ${segment.start}% ${segment.end}%`).join(', ')}
  )`;

  return (
    <Stack gap="md">
      <div>
        <Title order={3}>Preference Distribution</Title>
        <Text size="sm" c="dimmed">
          Percentage of total preference weight
        </Text>
      </div>

      <Box
        role="img"
        aria-label={segments
          .map((segment) => `${segment.label}: ${segment.percentage.toFixed(1)}%`)
          .join(', ')}
        style={{
          width: 'min(100%, 220px)',
          aspectRatio: '1',
          marginInline: 'auto',
          borderRadius: '50%',
          background: gradient,
        }}
      />

      <Stack gap="xs">
        {segments.map((segment) => (
          <Group key={segment.key} justify="space-between">
            <Group gap="xs">
              <Box
                w={12}
                h={12}
                style={{
                  borderRadius: 3,
                  backgroundColor: segment.color,
                  flexShrink: 0,
                }}
              />

              <Text size="sm">{segment.label}</Text>
            </Group>

            <Text size="sm" fw={600}>
              {segment.percentage.toFixed(1)}%
            </Text>
          </Group>
        ))}
      </Stack>
    </Stack>
  );
}
