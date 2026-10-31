import { Button, Card, Stack, Title, Text } from '@mantine/core';
import CategoryEntry from './PreferenceSlider';
import PreferencePieChart from './PreferencePieChart';
import categories from '../../config/categoryMetadata';

export default function PreferencesPanel({ preferences, onPreferenceChange, onApply, loading }) {
  return (
    <Stack gap="md">
      <Card p="md" radius="md">
        <Stack gap="sm">
          <Stack gap={4}>
            <Title order={3}>Your Preferences</Title>
            <Text size="sm" c="dimmed">
              Adjust how important each factor is to you.
            </Text>
          </Stack>

          <Stack gap="sm">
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

          <Button fullWidth onClick={onApply} loading={loading} disabled={loading}>
            Apply Changes
          </Button>
        </Stack>
      </Card>

      <Card p="md" radius="md">
        <PreferencePieChart preferences={preferences} />
      </Card>
    </Stack>
  );
}
