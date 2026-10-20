import { ActionIcon, Burger, Card, Divider, Group, Stack, Text, Tooltip } from '@mantine/core';

import { CityIcon, ListNumbersIcon, MapPinAreaIcon, ScalesIcon } from '@phosphor-icons/react';

import { NavLink } from 'react-router';
import routes from '../../routes/routes';
import NavEntry from '../common/entries/NavEntry';

export default function Nav({ opened, toggle, mobile = false, onNavigate }) {
  return (
    <Card p="md" radius="md" className="sidebar-card">
      <Stack justify="space-between" h="100%" gap="lg">
        <Stack gap="md">
          <NavLink
            to={routes.home}
            onClick={onNavigate}
            style={{
              textDecoration: 'none',
              color: 'inherit',
            }}
          >
            <Group wrap="nowrap" align="center" gap="sm">
              <ActionIcon
                size="lg"
                variant="transparent"
                color="blue"
                component="span"
                style={{ flexShrink: 0 }}
              >
                <CityIcon size={32} />
              </ActionIcon>

              {opened && (
                <Text
                  fw={700}
                  size="lg"
                  lh={1.2}
                  style={{
                    whiteSpace: 'normal',
                    overflowWrap: 'break-word',
                    minWidth: 0,
                  }}
                >
                  European City Explorer
                </Text>
              )}
            </Group>
          </NavLink>

          <Divider />

          <Stack gap="sm">
            <NavEntry
              icon={MapPinAreaIcon}
              route={routes.home}
              collapsed={!opened}
              label="Explore Map"
              onClick={onNavigate}
            />

            <NavEntry
              icon={ListNumbersIcon}
              route={routes.ranking}
              collapsed={!opened}
              label="Ranking"
              onClick={onNavigate}
            />

            <NavEntry
              icon={ScalesIcon}
              route={routes.comparison}
              collapsed={!opened}
              label="Comparison"
              onClick={onNavigate}
            />
          </Stack>
        </Stack>

        {!mobile && (
          <Tooltip label={opened ? 'Collapse navigation' : 'Expand navigation'} position="right">
            <Burger
              opened={opened}
              onClick={toggle}
              aria-label={opened ? 'Collapse navigation' : 'Expand navigation'}
            />
          </Tooltip>
        )}
      </Stack>
    </Card>
  );
}
