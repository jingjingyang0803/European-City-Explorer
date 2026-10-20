import { Grid, Slider, Text, ThemeIcon } from '@mantine/core';

const marks = Array.from({ length: 5 }, (_, index) => ({
  value: index + 1,
  label: index + 1,
}));

export default function CategoryEntry({ icon: Icon, label, color, value, onChange }) {
  return (
    <Grid align="center" gap="md">
      <Grid.Col span="content">
        <ThemeIcon size={40} color={color}>
          <Icon size={32} />
        </ThemeIcon>
      </Grid.Col>

      <Grid.Col span={4}>
        <Text size="lg" lineClamp={1}>
          {label}
        </Text>
      </Grid.Col>

      <Grid.Col span="auto">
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
      </Grid.Col>
    </Grid>
  );
}
