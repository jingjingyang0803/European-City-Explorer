import { Fragment } from 'react';
import { Badge, Divider, Grid, HoverCard, Text } from '@mantine/core';

import { scoreColor } from '../../utils/scoring';
import categories from '../../data/categories';

export default function CapitalEntry({ capital, overallScore }) {
  return (
    <HoverCard withArrow shadow="md" openDelay={0} closeDelay={0} position="top">
      <HoverCard.Target>
        <g style={{ cursor: 'pointer' }}>
          <circle r={10} fill={scoreColor(overallScore)} stroke="#FFFFFF" strokeWidth={1.2} />
          <text textAnchor="middle" dominantBaseline="central" fontSize={11}>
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
            <Badge size="lg" variant="filled" color={scoreColor(overallScore)}>
              {overallScore}
            </Badge>
          </Grid.Col>

          <Grid.Col span={12}>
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
