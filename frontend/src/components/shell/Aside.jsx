import { Button, Card, Stack, Title } from '@mantine/core';
import CategoryEntry from '../common/entries/CategoryEntry';
import categories from '../../utils/categories';

export default function Aside() {
  return (
    <Stack h="100%" mih={0}>
      <Card flex={1} p="md">
        <Title order={3}>City Preferences</Title>

        <Stack flex="1 1 0" mih={0} justify="space-evenly" gap="xs">
          {Object.values(categories).map((category) => (
            <CategoryEntry
              key={category.label}
              icon={category.icon}
              label={category.label}
              color={category.color}
            />
          ))}
        </Stack>

        <Button>Apply preferences</Button>
      </Card>

      <Card flex={1} p="md">
        <Title order={3} pb="md">
          Top 10 Cities
        </Title>
      </Card>
    </Stack>
  );
}
