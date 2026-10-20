import { Button, Card, Stack, Title } from '@mantine/core';
import CategoryEntry from '../common/entries/CategoryEntry';
import PreferencePieChart from '../preferences/PreferencePieChart';
import categories from '../../utils/categories';

export default function Aside({ preferences, onPreferenceChange, onApply }) {
  return (
    <Stack gap="md">
      <Card p="md" radius="md">
        <Stack gap="lg">
          <Title order={3}>City Preferences</Title>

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
