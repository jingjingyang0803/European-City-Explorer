import { Accordion, Anchor, Card, Group, Stack, Text, ThemeIcon, Title } from '@mantine/core';

import {
  SidebarSimpleIcon,
  SlidersHorizontalIcon,
  MapPinAreaIcon,
  ArrowsDownUpIcon,
  ScalesIcon,
  DatabaseIcon,
} from '@phosphor-icons/react';

import categories from '../../config/categoryMetadata';

const categoryList = Object.values(categories);

const sources = {
  worldbank: {
    label: 'World Bank',
    url: 'https://databank.worldbank.org/source/world-development-indicators',
  },
  eurostat: {
    label: 'Eurostat',
    url: 'https://ec.europa.eu/eurostat/databrowser/',
  },
  overpass: {
    label: 'OpenStreetMap',
    url: 'https://overpass-turbo.eu/',
  },
  openmeteo: {
    label: 'Open-Meteo',
    url: 'https://open-meteo.com/en/docs/historical-weather-api',
  },
  openalex: {
    label: 'OpenAlex',
    url: 'https://openalex.org/institutions',
  },
};

const categoryMetrics = {
  qualityOfLife: [
    ['Life Expectancy', 'worldbank'],
    ['CO2 Emissions per Capita', 'worldbank'],
    ['Air Pollution (PM2.5)', 'openmeteo'],
    ['Daily Mean Temperature', 'openmeteo'],
    ['Precipitation', 'openmeteo'],
    ['Sunshine Duration', 'openmeteo'],
    ['Hospitals & Medical Facilities', 'overpass'],
    ['Parks & Green Areas', 'overpass'],
    ['Police Stations', 'overpass'],
  ],

  housing: [
    ['Average Rent Price', 'eurostat'],
    ['Conventional Dwellings', 'eurostat'],
  ],

  mobility: [
    ['Bus & Public Transport Stops', 'overpass'],
    ['Train & Metro Stations', 'overpass'],
    ['Cycleway Infrastructure Segments', 'overpass'],
    ['EV Charging Stations', 'overpass'],
    ['Number of Cars', 'eurostat'],
  ],

  labourMarket: [
    ['GDP per Capita', 'worldbank'],
    ['Income Inequality (Gini Index)', 'worldbank'],
    ['Youth Unemployment', 'worldbank'],
    ['Employment Rate', 'worldbank'],
    ['Labour-Force Participation', 'worldbank'],
    ['Self-Employment', 'worldbank'],
  ],

  cultureAndTourism: [
    ['International Tourist Arrivals', 'worldbank'],
    ['Hotel Capacity', 'eurostat'],
    ['Museums', 'overpass'],
    ['Cinemas', 'overpass'],
    ['Universities & HEIs', 'openalex'],
    ['Scholarly Output', 'openalex'],
    ['Academic Citations', 'openalex'],
  ],
};

const instructions = [
  {
    title: 'Navigation',
    icon: SidebarSimpleIcon,
    color: categories.qualityOfLife.color,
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
    title: 'Data Availability',
    icon: DatabaseIcon,
    color: categories.housing.color,
    description: (
      <>
        Open <strong>Data Availability</strong> in the sidebar to view the number of successfully
        collected data points, data issues, and the overall collection success rate.
        <br />
        Technical error details are hidden while keeping data availability transparent to users.
      </>
    ),
  },
  {
    title: 'Adjust Preferences',
    icon: SlidersHorizontalIcon,
    color: categories.mobility.color,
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
    color: categories.labourMarket.color,
    description: (
      <>
        Hover over a city marker on the map to view its
        <strong> overall ranking</strong>, <strong>overall score</strong>, and scores in all five
        categories.
      </>
    ),
  },
  {
    title: 'Select a Ranking Metric & Sort',
    icon: ArrowsDownUpIcon,
    color: categories.cultureAndTourism.color,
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
    color: categories.qualityOfLife.color,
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
            Each city receives a score from <strong>0 to 100</strong> in each category. Higher
            scores indicate better performance relative to the other cities.
            <br />
            For example, lower rent prices and less air pollution contribute to higher scores, while
            higher employment rates and more public facilities also contribute to higher scores.
            <br />
            Category scores are calculated from the available metrics, and your preferences
            determine how much each category contributes to the overall score.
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

      {/* Categories and metrics */}
      <Card withBorder radius="md" p="lg">
        <Stack gap="md">
          <Title order={2}>Categories & Metrics</Title>

          <Text size="sm" c="dimmed" lh={1.8}>
            We compare 23 European cities using 29 metrics across five categories. Our data comes
            from five external sources:{' '}
            {Object.values(sources).map((source, index, array) => (
              <span key={source.label}>
                <Anchor href={source.url} target="_blank" rel="noopener noreferrer">
                  {source.label}
                </Anchor>
                {index < array.length - 1 ? ', ' : '.'}
              </span>
            ))}
          </Text>

          <Text size="sm" c="dimmed">
            Expand a category to explore its metrics and data sources.
          </Text>

          <Accordion variant="separated" radius="md">
            {Object.entries(categories).map(([key, category]) => {
              const Icon = category.icon;
              const metrics = categoryMetrics[key] ?? [];

              return (
                <Accordion.Item key={key} value={key}>
                  <Accordion.Control>
                    <Group gap="sm" wrap="nowrap">
                      <Icon size={22} color={category.color} style={{ flexShrink: 0 }} />

                      <Text fw={600} size="sm">
                        {category.label}
                      </Text>

                      <Text size="xs" c="dimmed">
                        ({metrics.length})
                      </Text>
                    </Group>
                  </Accordion.Control>

                  <Accordion.Panel>
                    <Stack gap="xs">
                      {metrics.map(([name, sourceKey]) => {
                        const source = sources[sourceKey];

                        return (
                          <Group key={name} justify="space-between" align="flex-start" gap="sm">
                            <Text size="sm" style={{ flex: 1 }}>
                              {name}
                            </Text>

                            <Anchor
                              size="xs"
                              href={source.url}
                              target="_blank"
                              rel="noopener noreferrer"
                            >
                              {source.label}
                            </Anchor>
                          </Group>
                        );
                      })}
                    </Stack>
                  </Accordion.Panel>
                </Accordion.Item>
              );
            })}
          </Accordion>
        </Stack>
      </Card>

      {/* Understanding scores */}
      <Card withBorder radius="md" p="lg">
        <Stack gap="sm">
          <Title order={2}>Understanding Scores</Title>

          <Text size="sm" c="dimmed" lh={1.8}>
            Each metric is normalized to a score between 0 and 100 using Min-Max scaling. A higher
            score always represents a more favourable result.
          </Text>

          <Text size="sm" c="dimmed" lh={1.8}>
            The latest available value is used for each metric. When at least two historical values
            are available, a 2026 value may be estimated using linear extrapolation.
          </Text>

          <Text size="sm" c="dimmed" lh={1.8}>
            Each category score is the average of its available metric scores. The overall score is
            calculated using your selected category weights.
          </Text>

          <Text size="sm" c="dimmed" lh={1.8}>
            <strong>Keep in mind:</strong> Scores are relative to the compared cities, not absolute
            ratings. Metrics without sufficient data are excluded from the calculation. If all
            cities have the same value for a metric, each receives a neutral score of 50. Data
            availability may vary across cities and metrics.
          </Text>
        </Stack>
      </Card>
    </Stack>
  );
}
