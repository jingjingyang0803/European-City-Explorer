import { Group, Slider, Stack, Text, ThemeIcon } from '@mantine/core';

const marks = Array.from({ length: 5 }, (_, index) => ({
  value: index + 1,
  label: String(index + 1),
}));

export default function PreferenceSlider({ icon: Icon, label, color, value, onChange }) {
  return (
    <Group align="center" wrap="nowrap" gap="md">
      <ThemeIcon size={44} color={color} radius="md" style={{ flexShrink: 0 }}>
        <Icon size={28} />
      </ThemeIcon>

      <Stack
        gap="xs"
        style={{
          flex: 1,
          minWidth: 0,
        }}
      >
        <Group justify="space-between" gap="xs">
          <Text
            size="md"
            fw={500}
            style={{
              whiteSpace: 'normal',
              overflowWrap: 'break-word',
            }}
          >
            {label}
          </Text>

          <Text size="xs" c="dimmed">
            {value}/5
          </Text>
        </Group>

        <Slider
          color={color}
          value={value}
          onChange={onChange}
          min={1}
          max={5}
          step={1}
          marks={marks}
          aria-label={`${label} importance`}
          styles={{
            markLabel: { display: 'none' },
          }}
        />
      </Stack>
    </Group>
  );
}
