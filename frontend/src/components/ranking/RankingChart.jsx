import { Box, Group, Stack, Text, Tooltip } from '@mantine/core';
import { scoreColor } from '../../utils/scoreColor';

export default function RankingChart({ cities }) {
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

                <Text size="32px" lh={1}>
                  {city.flag || ''}
                </Text>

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
