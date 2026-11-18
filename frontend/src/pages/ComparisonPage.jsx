import { useState } from 'react';
import {
  Badge,
  Box,
  Card,
  Divider,
  Group,
  Select,
  SegmentedControl,
  SimpleGrid,
  Stack,
  Text,
  Title,
} from '@mantine/core';
import CountryFlag from '../components/common/countryFlag';

import { WarningIcon } from '@phosphor-icons/react';
import { categories } from '../config/categoryMetadata';
import scoreColor from '../config/scoreColor';
import { useCityData } from '../context/useCityData';

const formatScore = (value) =>
  value != null && Number.isFinite(Number(value)) ? Number(value).toFixed(1) : '—';

function ScoreBar({ score }) {
  const value = score == null ? null : Number(score);
  const valid = value != null && Number.isFinite(value);

  return (
    <Group gap="xs" wrap="nowrap" align="center">
      <Box
        bg="gray.2"
        h={8}
        style={{
          flex: 1,
          borderRadius: 6,
          overflow: 'hidden',
        }}
      >
        {valid && (
          <Box
            h="100%"
            w={`${Math.max(0, Math.min(100, value))}%`}
            style={{
              backgroundColor: scoreColor(value),
              borderRadius: 6,
            }}
          />
        )}
      </Box>

      <Text size="sm" fw={600} w={40} ta="right" style={{ fontVariantNumeric: 'tabular-nums' }}>
        {formatScore(score)}
      </Text>
    </Group>
  );
}

function CityComparisonCard({ city, score, issues = [] }) {
  return (
    <Card withBorder radius="md" p="md" bg="gray.0" h="100%">
      <Stack gap="lg">
        {/* City information */}
        <Stack gap="xs" align="center">
          <CountryFlag countryCode={city.countryCode} width={36} />

          <Text fw={700} ta="center">
            {city?.name ?? 'No city selected'}
          </Text>

          <Text size="xs" c="dimmed" ta="center">
            {city?.country ?? ' '}
          </Text>

          <Text size="xs" c="dimmed" mt="xs">
            Overall Score
          </Text>

          <Title
            order={2}
            c={score?.overallScore != null ? scoreColor(score.overallScore) : undefined}
          >
            {formatScore(score?.overallScore)}
          </Title>

          <Text size="xs" c="dimmed">
            out of 100
          </Text>
        </Stack>

        <Divider />

        {/* Category breakdown */}
        <Stack gap="md">
          <Text fw={600}>Category Breakdown</Text>

          {Object.entries(categories).map(([key, category]) => {
            const Icon = category.icon;
            const categoryScore = score?.categoryScores?.[category.apiKey];

            return (
              <Box key={key} miw={0}>
                <Group gap={8} mb={6} wrap="nowrap">
                  <Icon size={18} color={category.color} style={{ flexShrink: 0 }} />

                  <Text size="sm" fw={500}>
                    {category.label}
                  </Text>
                </Group>

                <ScoreBar score={categoryScore} />
              </Box>
            );
          })}
        </Stack>

        {/* Data retrieval issues */}
        {issues.length > 0 && (
          <>
            <Divider />

            <Stack gap="xs">
              <Group gap={6}>
                <WarningIcon size={18} color="var(--mantine-color-orange-6)" />

                <Text size="sm" fw={600} c="orange.7">
                  {issues.length} data retrieval {issues.length === 1 ? 'issue' : 'issues'}
                </Text>
              </Group>

              {issues.map((issue, index) => (
                <Box key={`${issue.metricId}-${issue.year}-${index}`}>
                  <Group justify="space-between" gap="xs">
                    <Text size="sm" fw={500}>
                      {issue.source}
                    </Text>

                    <Badge color="orange" variant="light" size="sm">
                      {issue.reason.replaceAll('_', ' ')}
                    </Badge>
                  </Group>

                  <Text size="xs" c="dimmed">
                    Metric {issue.metricId} · {issue.year}
                  </Text>

                  {issue.detail && (
                    <Text size="xs" c="dimmed">
                      {issue.detail}
                    </Text>
                  )}
                </Box>
              ))}
            </Stack>
          </>
        )}
      </Stack>
    </Card>
  );
}

export default function ComparisonPage() {
  const { cities, scores, failures = [], citiesLoading, scoresLoading } = useCityData();

  const [count, setCount] = useState('2');
  const [selectedIds, setSelectedIds] = useState([]);

  const cityOptions = [...cities]
    .sort((a, b) => a.name.localeCompare(b.name))
    .map((city) => ({
      value: String(city.id),
      label: `${city.name}, ${city.country}`,
    }));

  // Select distinct cities by default.
  const activeIds = [];

  for (let index = 0; index < Number(count); index++) {
    const preferred = selectedIds[index];

    const id =
      preferred &&
      cityOptions.some(({ value }) => value === preferred) &&
      !activeIds.includes(preferred)
        ? preferred
        : (cityOptions.find(({ value }) => !activeIds.includes(value))?.value ?? null);

    activeIds.push(id);
  }

  const scoresById = new Map(scores.map((entry) => [String(entry.cityId), entry]));

  const issuesByCity = failures.reduce((groups, failure) => {
    if (!['TIMEOUT', 'HTTP_ERROR', 'PARSE_ERROR'].includes(failure.reason)) {
      return groups;
    }

    (groups[String(failure.cityId)] ??= []).push(failure);
    return groups;
  }, {});

  const citiesById = new Map(cities.map((city) => [String(city.id), city]));

  const compared = activeIds.map((id) => ({
    id,
    city: citiesById.get(id),
    score: scoresById.get(id),
    issues: issuesByCity[id] ?? [],
  }));

  function updateCity(index, value) {
    setSelectedIds(() => {
      const next = [...activeIds];
      next[index] = value;
      return next;
    });
  }

  const loading = citiesLoading || scoresLoading;

  return (
    <Stack w="100%" miw={0}>
      <Card withBorder radius="md" p="md" w="100%">
        <Stack gap="lg">
          {/* Page header */}
          <Stack gap={4}>
            <Title order={2}>Compare Cities</Title>

            <Text size="sm" c="dimmed">
              Compare European cities side by side based on your preferences.
            </Text>
          </Stack>

          {/* City selection */}
          <Group justify="space-between" align="center" wrap="wrap">
            <Stack gap={4}>
              <Title order={3}>Select Cities</Title>

              <Text size="sm" c="dimmed">
                Choose two or three different cities.
              </Text>
            </Stack>

            <SegmentedControl
              aria-label="Number of cities to compare"
              data={[
                { label: '2 Cities', value: '2' },
                { label: '3 Cities', value: '3' },
              ]}
              value={count}
              onChange={setCount}
            />
          </Group>

          {/* City cards */}
          <SimpleGrid
            cols={{
              base: 1,
              sm: 2,
              lg: Number(count),
            }}
            spacing="md"
          >
            {compared.map(({ id, city, score, issues }, index) => (
              <Stack key={index} gap="sm" miw={0}>
                <Select
                  label={`City ${index + 1}`}
                  placeholder="Choose a city"
                  searchable
                  data={cityOptions.filter(
                    ({ value }) => value === id || !activeIds.includes(value)
                  )}
                  value={id}
                  onChange={(value) => updateCity(index, value)}
                  allowDeselect={false}
                  disabled={citiesLoading || !cityOptions.length}
                  nothingFoundMessage="No cities found"
                />

                <CityComparisonCard city={city} score={score} issues={issues} />
              </Stack>
            ))}
          </SimpleGrid>

          {loading && (
            <Text size="sm" c="dimmed">
              Updating city data…
            </Text>
          )}

          {!loading && cities.length === 0 && (
            <Text size="sm" c="dimmed">
              No cities available.
            </Text>
          )}
        </Stack>
      </Card>
    </Stack>
  );
}
