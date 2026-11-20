import { ActionIcon, Burger, Card, Divider, Group, Stack, Text, Tooltip } from '@mantine/core';
import {
  CityIcon,
  ListNumbersIcon,
  MapPinAreaIcon,
  QuestionIcon,
  ScalesIcon,
  XIcon,
} from '@phosphor-icons/react';

import { NavLink } from 'react-router';
import routes from '../../config/routes';
import NavItem from './NavItem';
import { useCityData } from '../../context/useCityData';
import DataIssues from '../common/DataIssues';

export default function Sidebar({ opened, toggle, mobile = false, onNavigate }) {
  const { totalSuccessfulFetches, totalFailures } = useCityData();

  return (
    <Card p="sm" radius="md" className="sidebar-card">
      <Stack justify="space-between" h="100%" gap="lg">
        <Stack gap="md">
          <Group wrap="nowrap" align="center" justify="space-between" gap="xs">
            <NavLink
              to={routes.home}
              onClick={onNavigate}
              style={{
                textDecoration: 'none',
                color: 'inherit',
                minWidth: 0,
                flex: 1,
              }}
            >
              <Group wrap="nowrap" align="center" gap="sm" mih={52}>
                <ActionIcon
                  size="input-md"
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

            {mobile && (
              <ActionIcon
                variant="subtle"
                color="gray"
                size="lg"
                onClick={onNavigate}
                aria-label="Close navigation"
                style={{ flexShrink: 0 }}
              >
                <XIcon size={22} />
              </ActionIcon>
            )}
          </Group>

          <Divider />

          <Stack gap="sm">
            <NavItem
              icon={MapPinAreaIcon}
              route={routes.home}
              collapsed={!opened}
              label="Explore Cities"
              onClick={onNavigate}
            />

            <NavItem
              icon={ListNumbersIcon}
              route={routes.ranking}
              collapsed={!opened}
              label="Rankings"
              onClick={onNavigate}
            />

            <NavItem
              icon={ScalesIcon}
              route={routes.comparison}
              collapsed={!opened}
              label="Compare Cities"
              onClick={onNavigate}
            />

            <NavItem
              icon={QuestionIcon}
              route={routes.howToUse}
              collapsed={!opened}
              label="How to Use"
              onClick={onNavigate}
            />
          </Stack>
        </Stack>

        <Stack gap="md" align={opened ? 'stretch' : 'center'}>
          <DataIssues
            totalSuccessfulFetches={totalSuccessfulFetches}
            totalFailures={totalFailures}
            collapsed={!opened}
          />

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
      </Stack>
    </Card>
  );
}
