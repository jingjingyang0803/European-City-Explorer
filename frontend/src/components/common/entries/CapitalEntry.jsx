import { Badge, Divider, Grid, HoverCard, Text } from '@mantine/core';
import { scoreColor } from '../../../utils/scoring';
import categories from '../../../utils/categories';
import { Fragment } from 'react';

export default function CapitalEntry({ capital }) {
  return (
    <HoverCard withArrow shadow="md" openDelay={0} closeDelay={0} position="top">
      <HoverCard.Target>
        <g style={{ cursor: 'pointer' }}>
          <circle r={8} fill={scoreColor(capital.scores.score)} />
          <text textAnchor="middle" dominantBaseline="central" fontSize={12}>
            {capital.flag}
          </text>
        </g>
      </HoverCard.Target>

      <HoverCard.Dropdown p="xs" w={300}>
        <Grid align="center" gap="xs">
          <Grid.Col span={9}>
            <Text fw={600}>{capital.name}</Text>
            <Text size="xs">{capital.country}</Text>
          </Grid.Col>
          <Grid.Col span={3} ta="right">
            <Badge size="lg" variant="filled" color={scoreColor(capital.scores.score)}>
              {capital.scores.score}
            </Badge>
          </Grid.Col>

          <Grid.Col>
            <Divider />
          </Grid.Col>

          {Object.entries(categories).map(([key, { label }]) => (
            <Fragment key={key}>
              <Grid.Col span={9}>
                <Text>{label}</Text>
              </Grid.Col>
              <Grid.Col span={3} ta="right">
                <Badge size="lg" variant="filled" color={scoreColor(capital.scores[key])}>
                  {capital.scores[key]}
                </Badge>
              </Grid.Col>
            </Fragment>
          ))}
        </Grid>
      </HoverCard.Dropdown>
    </HoverCard>
  );
}
