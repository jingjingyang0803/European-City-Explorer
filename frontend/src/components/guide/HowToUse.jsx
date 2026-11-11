import { Card, Group, Stack, Text, ThemeIcon, Title } from '@mantine/core';

import {
  SidebarSimpleIcon,
  SlidersHorizontalIcon,
  MapPinAreaIcon,
  ArrowsDownUpIcon,
  ScalesIcon,
} from '@phosphor-icons/react';

import categories from '../../config/categoryMetadata';

const categoryList = Object.values(categories);

const instructions = [
  {
    title: 'Navigation',
    icon: SidebarSimpleIcon,
    color: categories.cultureAndTourism.color,
    description: (
      <>
        Use the left menu to switch between <strong>Explore Cities</strong>,
        <strong> Rankings</strong>, and <strong>Compare Cities</strong>.
        <br />
        Click the bottom-left button to collapse or expand the menu.
      </>
    ),
  },
  {
    title: 'Adjust Preferences',
    icon: SlidersHorizontalIcon,
    color: categories.qualityOfLife.color,
    description: (
      <>
        Move the sliders from <strong>1 (less important)</strong> to
        <strong> 5 (most important)</strong>.
        <br />
        Click <strong>Apply Changes</strong> to update the overall city scores.
      </>
    ),
  },
  {
    title: 'Hover Over a City',
    icon: MapPinAreaIcon,
    color: categories.mobility.color,
    description: (
      <>
        Hover over a city marker on the map to instantly view its
        <strong> overall score</strong> and scores in all five categories.
      </>
    ),
  },
  {
    title: 'Select a Ranking Metric & Sort',
    icon: ArrowsDownUpIcon,
    color: categories.labourMarket.color,
    description: (
      <>
        On the Rankings page, choose <strong>Overall Score</strong> or a category from the
        <strong> Metric dropdown</strong>.
        <br />
        Click the <strong>sort button</strong> to switch between highest-first and lowest-first
        rankings.
      </>
    ),
  },
  {
    title: 'Compare 2 or 3 Cities',
    icon: ScalesIcon,
    color: categories.housing.color,
    description: (
      <>
        Choose <strong>2 Cities</strong> or <strong>3 Cities</strong>, then select cities from the
        dropdown menus.
        <br />
        Compare their overall scores and category breakdowns side by side.
      </>
    ),
  },
];

export default function HowToUse() {
  return (
    <Stack w="100%" gap="md">
      {/* About the application */}
      <Card withBorder radius="md" p="lg">
        <Stack gap="md">
          <Title order={2}>What Is It About?</Title>

          <Text size="sm" c="dimmed" lh={1.8}>
            European City Explorer helps you discover and compare European cities based on what
            matters most to you.
            <br />
            Explore city scores, customize your preferences, and find cities that best match your
            priorities.
          </Text>

          <Group gap="sm" wrap="wrap">
            {categoryList.map(({ label, color, icon: Icon }) => (
              <Group
                key={label}
                gap="xs"
                wrap="nowrap"
                px="sm"
                py="xs"
                style={{
                  width: 180,
                  backgroundColor: `${color}12`,
                  borderRadius: 8,
                  border: `1px solid ${color}35`,
                }}
              >
                <Icon size={18} color={color} style={{ flexShrink: 0 }} />

                <Text size="sm" fw={600} c={color}>
                  {label}
                </Text>
              </Group>
            ))}
          </Group>

          <Text size="sm" c="dimmed" lh={1.8}>
            City scores range from <strong>0 to 100</strong> across these five categories. Higher
            scores indicate better performance.
            <br />
            Your preferences determine how category scores contribute to the overall score.
          </Text>
        </Stack>
      </Card>

      {/* How to use */}
      <Card withBorder radius="md" p="lg">
        <Stack gap="md">
          <Title order={2}>How to Use</Title>

          {instructions.map(({ title, icon: Icon, color, description }, index) => (
            <Card
              key={title}
              radius="md"
              p="md"
              style={{
                backgroundColor: `${color}0D`,
                border: `1px solid ${color}35`,
              }}
            >
              <Stack gap="sm">
                <Group gap="sm" wrap="nowrap">
                  <ThemeIcon
                    size={40}
                    radius="md"
                    style={{
                      backgroundColor: color,
                      flexShrink: 0,
                    }}
                  >
                    <Icon size={23} color="white" />
                  </ThemeIcon>

                  <Text fw={600} style={{ flex: 1 }}>
                    {title}
                  </Text>

                  <Text fw={700} size="sm" c={color}>
                    {String(index + 1).padStart(2, '0')}
                  </Text>
                </Group>

                <Text size="sm" c="dimmed" lh={1.8}>
                  {description}
                </Text>
              </Stack>
            </Card>
          ))}
        </Stack>
      </Card>
    </Stack>
  );
}
