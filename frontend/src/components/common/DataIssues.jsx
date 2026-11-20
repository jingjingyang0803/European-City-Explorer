import {
  ActionIcon,
  Divider,
  Group,
  Popover,
  Progress,
  Stack,
  Text,
  UnstyledButton,
} from '@mantine/core';
import { DatabaseIcon, CaretRightIcon } from '@phosphor-icons/react';

export default function DataIssues({
  totalSuccessfulFetches = 0,
  totalFailures = 0,
  collapsed = false,
}) {
  const totalSuccess = Number(totalSuccessfulFetches) || 0;
  const totalFailed = Number(totalFailures) || 0;
  const total = totalSuccess + totalFailed;

  const successRate = total > 0 ? (totalSuccess / total) * 100 : 0;

  if (totalFailed === 0) return null;

  return (
    <Popover position="right-start" withArrow shadow="md" width={320}>
      <Popover.Target>
        {collapsed ? (
          <ActionIcon variant="subtle" color="gray" size="lg" aria-label="Data availability">
            <DatabaseIcon size={22} />
          </ActionIcon>
        ) : (
          <UnstyledButton
            p="sm"
            style={{
              borderRadius: 8,
              background: 'var(--mantine-color-gray-0)',
              width: '100%',
            }}
          >
            <Group gap="sm" wrap="nowrap">
              <DatabaseIcon size={22} color="#64748b" />

              <Stack gap={2} style={{ flex: 1 }}>
                <Text size="sm" fw={500}>
                  Data availability
                </Text>
                <Text size="xs" c="dimmed">
                  Some information is unavailable
                </Text>
              </Stack>

              <CaretRightIcon size={18} color="#64748b" />
            </Group>
          </UnstyledButton>
        )}
      </Popover.Target>

      <Popover.Dropdown>
        <Stack gap="md">
          <Text size="sm" fw={600}>
            Data availability
          </Text>

          <Divider />

          <Group justify="space-between">
            <Text size="sm">Available data</Text>
            <Text size="sm" fw={600}>
              {totalSuccess.toLocaleString()}
            </Text>
          </Group>

          <Group justify="space-between">
            <Text size="sm">Data issues</Text>
            <Text size="sm" fw={600}>
              {totalFailed.toLocaleString()}
            </Text>
          </Group>

          <Progress value={successRate} color="teal" size="sm" />

          <Text size="xs" c="dimmed">
            {successRate.toFixed(1)}% successfully collected
          </Text>
        </Stack>
      </Popover.Dropdown>
    </Popover>
  );
}
