import { Badge, Group, Paper } from '@mantine/core';
import { SCORE_STEPS } from '../../utils/scoring';

export default function Legend() {
  return (
    <Paper
      shadow="md"
      p="xs"
      pos="absolute"
      top={12}
      right={12}
      style={{
        zIndex: 1,
        pointerEvents: 'none',
      }}
    >
      <Group gap="xs">
        {SCORE_STEPS.map((step) => (
          <Badge size="lg" variant="filled" color={step.color}>
            {step.min}
          </Badge>
        )).reverse()}
      </Group>
    </Paper>
  );
}
