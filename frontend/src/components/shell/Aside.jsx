import { Button, Card, Stack, Title } from '@mantine/core';
import CategoryEntry from '../common/entries/CategoryEntry';
import categories from '../../utils/categories';

export default function Aside({ preferences, onPreferenceChange, onApply }) {
  return (
    <Stack h="100%" mih={0}>
      <Card flex={1} p="md">
        <Title order={3}>City Preferences</Title>

        <Stack flex="1 1 0" mih={0} justify="space-evenly" gap="xs">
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

        <Button onClick={onApply}>Apply preferences</Button>
      </Card>
    </Stack>
  );
}
