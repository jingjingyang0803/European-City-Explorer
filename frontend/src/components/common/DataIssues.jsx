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
  const failureRate = total > 0 ? (totalFailed / total) * 100 : 0;

  // Hide the popover when there are no failed data fetches.
  if (totalFailed === 0) return null;

  return (
    <Popover position="right-start" withArrow shadow="md" width={260}>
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

              <Text size="sm" fw={500} style={{ flex: 1 }}>
                Data Availability
              </Text>

              <CaretRightIcon size={18} color="#64748b" />
            </Group>
          </UnstyledButton>
        )}
      </Popover.Target>

      <Popover.Dropdown>
        <Stack gap="sm">
          <Group justify="space-between">
            <Text size="sm">Data Retrieved</Text>
            <Text size="sm" fw={600}>
              {totalSuccess.toLocaleString()} / {total.toLocaleString()}
            </Text>
          </Group>

          <Group gap="sm" wrap="nowrap">
            <Progress.Root size="sm" style={{ flex: 1 }}>
              <Progress.Section value={successRate} color="teal" />
              <Progress.Section value={failureRate} color="orange.4" />
            </Progress.Root>

            <Text size="sm" fw={500}>
              {successRate.toFixed(1)}%
            </Text>
          </Group>

          <Divider />

          <Text size="xs" c="dimmed">
            Some data may be unavailable due to source limitations or connection issues. Historical
            data and estimates help improve coverage.
          </Text>
        </Stack>
      </Popover.Dropdown>
    </Popover>
  );
}
