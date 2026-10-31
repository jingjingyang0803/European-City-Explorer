import { Box, Card, Group, Stack, Text } from '@mantine/core';
import { COLOR_STOPS } from '../../config/scoreColor';

export default function MapLegend() {
  const gradient = `linear-gradient(to right, ${COLOR_STOPS.map(
    ({ score, color }) => `${color} ${score}%`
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
            City Score
          </Text>
          <Text size="xs" c="dimmed">
            0–100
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
            0 · Low
          </Text>
          <Text size="xs" c="dimmed">
            50 · Moderate
          </Text>
          <Text size="xs" c="dimmed">
            100 · High
          </Text>
        </Group>
      </Stack>
    </Card>
  );
}
