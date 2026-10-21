import { Button, Card, Stack, Title, Text } from '@mantine/core';
import CategoryEntry from './PreferenceSlider';
import PreferencePieChart from './PreferencePieChart';
import categories from '../../data/categories';

export default function Aside({ preferences, onPreferenceChange, onApply }) {
  return (
    <Stack gap="md">
      <Card p="md" radius="md">
        <Stack gap="lg">
          <Stack gap={4}>
            <Title order={3}>City Preferences</Title>
            <Text size="sm" c="dimmed">
              Adjust category weights to match your priorities.
            </Text>
          </Stack>

          <Stack gap="xl">
            {Object.entries(categories).map(([key, category]) => (
              <CategoryEntry
                key={key}
                icon={category.icon}
                label={category.label}
                color={category.color}
                value={preferences[key]}
                onChange={(value) => onPreferenceChange(key, value)}
              />
            ))}
          </Stack>

          <Button fullWidth onClick={onApply}>
            Apply preferences
          </Button>
        </Stack>
      </Card>

      <Card p="md" radius="md">
        <PreferencePieChart preferences={preferences} />
      </Card>
    </Stack>
  );
}
