import { Box, Card, Group, Stack, Text } from '@mantine/core';
import { RANK_COLOR_STOPS } from '../../config/rankColor';
export default function MapLegend() {
  const gradient = `linear-gradient(to right, ${RANK_COLOR_STOPS.map(
    ({ rank, color }) => `${color} ${rank}%`
  ).join(', ')})`;

  return (
    <Card
      shadow="sm"
      radius="md"
      p="sm"
      style={{
        position: 'absolute',
        top: 16,
        right: 16,
        zIndex: 10,
        width: 'min(360px, calc(100% - 32px))',
      }}
    >
      <Stack gap="xs">
        <Group justify="space-between">
          <Text size="sm" fw={600}>
            City Ranking
          </Text>
          <Text size="xs" c="dimmed">
            23 Cities
          </Text>
        </Group>

        <Box
          h={12}
          style={{
            borderRadius: 6,
            background: gradient,
          }}
        />

        <Group justify="space-between" gap={4}>
          <Text size="xs" c="dimmed">
            No. 1
          </Text>
          <Text size="xs" c="dimmed">
            No. 12
          </Text>
          <Text size="xs" c="dimmed">
            No. 23
          </Text>
        </Group>
      </Stack>
    </Card>
  );
}
