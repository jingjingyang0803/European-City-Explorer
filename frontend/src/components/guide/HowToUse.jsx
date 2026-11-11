import { Card, Divider, Stack, Text, Title } from '@mantine/core';

export default function HowToUse() {
  return (
    <Stack w="100%" gap="md">
      {/* About the application */}
      <Card withBorder radius="md" p="lg">
        <Stack gap="sm">
          <Title order={2}>European City Explorer</Title>

          <Text size="sm" c="dimmed">
            European City Explorer helps you discover and compare European cities based on what
            matters most to you. Explore city scores, customize your preferences, and find cities
            that best match your priorities.
          </Text>

          <Text size="sm" c="dimmed">
            Each city receives scores from 0 to 100 across five categories: Quality of Life,
            Housing, Mobility, Labour Market, and Culture & Tourism. Higher scores indicate better
            performance.
          </Text>
        </Stack>
      </Card>

      {/* How to use */}
      <Card withBorder radius="md" p="lg">
        <Stack gap="md">
          <Title order={2}>How to Use</Title>

          <Stack gap="xs">
            <Title order={4}>1. Navigation</Title>
            <Text size="sm" c="dimmed">
              Use the left menu to switch between Explore Cities (interactive map), Rankings (city
              rankings), and Compare Cities (side-by-side comparisons). Click the button at the
              bottom-left to collapse or expand the navigation menu.
            </Text>
          </Stack>

          <Divider />

          <Stack gap="xs">
            <Title order={4}>2. Adjust Preferences</Title>
            <Text size="sm" c="dimmed">
              Move the sliders from 1 (less important) to 5 (most important) to set your priorities.
              Click Apply Changes to update the overall city scores based on your preferences.
            </Text>
          </Stack>

          <Divider />

          <Stack gap="xs">
            <Title order={4}>3. Hover Over a City</Title>
            <Text size="sm" c="dimmed">
              Hover over any city marker on the map to instantly view its overall score and scores
              in all five categories.
            </Text>
          </Stack>

          <Divider />

          <Stack gap="xs">
            <Title order={4}>4. Select a Ranking Metric & Sort</Title>
            <Text size="sm" c="dimmed">
              On the Rankings page, select Overall Score or a specific category from the Metric
              dropdown. Use the sort button to switch between highest-first and lowest-first
              rankings.
            </Text>
          </Stack>

          <Divider />

          <Stack gap="xs">
            <Title order={4}>5. Compare 2 or 3 Cities</Title>
            <Text size="sm" c="dimmed">
              On the Compare Cities page, choose 2 Cities or 3 Cities, then select the cities from
              the dropdown menus to compare their overall scores and category breakdowns side by
              side.
            </Text>
          </Stack>
        </Stack>
      </Card>
    </Stack>
  );
}
