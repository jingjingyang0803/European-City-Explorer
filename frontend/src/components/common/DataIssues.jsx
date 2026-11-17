import {
  ActionIcon,
  Badge,
  Box,
  Divider,
  Group,
  Popover,
  ScrollArea,
  Stack,
  Text,
  UnstyledButton,
} from '@mantine/core';
import { WarningIcon, CaretRightIcon } from '@phosphor-icons/react';

const errorLabels = {
  TIMEOUT: 'Request timeout',
  HTTP_ERROR: 'HTTP error',
  PARSE_ERROR: 'Invalid response',
};

export default function DataIssues({ failures, collapsed = false }) {
  const issues = failures.filter((failure) => failure.reason !== 'NOT_FOUND');

  if (issues.length === 0) return null;

  const grouped = issues.reduce((groups, issue) => {
    (groups[issue.source] ??= []).push(issue);
    return groups;
  }, {});

  return (
    <Popover position="right-start" withArrow shadow="md" width={300}>
      <Popover.Target>
        {collapsed ? (
          <ActionIcon variant="light" color="orange" size="lg" aria-label="Data retrieval issues">
            <WarningIcon size={22} />
          </ActionIcon>
        ) : (
          <UnstyledButton
            p="sm"
            style={{
              borderRadius: 8,
              background: 'var(--mantine-color-orange-light)',
              width: '100%',
            }}
          >
            <Group gap="sm" wrap="nowrap">
              <WarningIcon size={22} />

              <Stack gap={0} style={{ flex: 1 }}>
                <Text size="sm" fw={500}>
                  Data retrieval issues
                </Text>

                <Text size="xs" c="dimmed">
                  {issues.length} {issues.length === 1 ? 'issue' : 'issues'} detected
                </Text>
              </Stack>

              <CaretRightIcon size={18} />
            </Group>
          </UnstyledButton>
        )}
      </Popover.Target>

      <Popover.Dropdown>
        <Stack gap="sm">
          <Text size="sm" fw={600}>
            Data retrieval issues
          </Text>

          <Text size="xs" c="dimmed">
            Some indicator requests were unsuccessful.
          </Text>

          <Divider />

          <ScrollArea.Autosize mah={280}>
            <Stack gap="sm">
              {Object.entries(grouped).map(([source, errors]) => (
                <Box key={source}>
                  <Group justify="space-between" mb={4}>
                    <Text size="sm" fw={600}>
                      {source}
                    </Text>

                    <Badge color="orange" variant="light">
                      {errors.length}
                    </Badge>
                  </Group>

                  {[...new Set(errors.map((e) => e.reason))].map((reason) => (
                    <Text key={reason} size="xs" c="dimmed">
                      {errorLabels[reason] ?? reason}
                    </Text>
                  ))}
                </Box>
              ))}
            </Stack>
          </ScrollArea.Autosize>
        </Stack>
      </Popover.Dropdown>
    </Popover>
  );
}
