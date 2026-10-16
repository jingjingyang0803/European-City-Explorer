import { ActionIcon, Burger, Card, Divider, Group, Stack, Title, Transition } from '@mantine/core';
import { CityIcon, ListNumbersIcon, MapPinAreaIcon, ScalesIcon } from '@phosphor-icons/react';
import routes from '../../utils/routes';
import NavEntry from '../common/entries/NavEntry';
import { NavLink } from 'react-router';

export default function Nav({ opened, toggle }) {
  return (
    <Card h="100%" p="md">
      <Stack justify="space-between" h="100%">
        <Stack>
          <NavLink to={routes.home} style={{ textDecoration: 'none', color: 'inherit' }}>
            <Group h={64} wrap="nowrap" padding="xs">
              <ActionIcon size="input-md" variant="transparent" color="blue">
                <CityIcon size={96} />
              </ActionIcon>
              <Transition mounted={opened} transition="fade" duration={200} timingFunction="ease">
                {(styles) => (
                  <Title order={3} lineClamp={2} style={{ ...styles }}>
                    European City Explorer
                  </Title>
                )}
              </Transition>
            </Group>
          </NavLink>

          <Divider />

          <Stack>
            <NavEntry
              icon={MapPinAreaIcon}
              route={routes.home}
              collapsed={!opened}
              label="Explore Map"
            />

            <NavEntry
              icon={ListNumbersIcon}
              route={routes.ranking}
              collapsed={!opened}
              label="Ranking"
            />

            <NavEntry
              icon={ScalesIcon}
              route={routes.comparison}
              collapsed={!opened}
              label="Comparison"
            />
          </Stack>
        </Stack>

        <Burger opened={opened} onClick={toggle} lineSize={2} size={32} />
      </Stack>
    </Card>
  );
}
