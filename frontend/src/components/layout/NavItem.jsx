import { ActionIcon, Group, Text, Tooltip, Transition } from '@mantine/core';
import { NavLink, useLocation } from 'react-router';

export default function NavEntry({ icon: Icon, route, collapsed, label }) {
  const location = useLocation();

  return (
    <Tooltip label={label} position="right" disabled={!collapsed}>
      <NavLink to={route} style={{ textDecoration: 'none', color: 'inherit' }}>
        <Group wrap="nowrap">
          <ActionIcon
            size="input-md"
            variant={`${location.pathname === route ? 'light' : 'subtle'}`}
            color="blue"
          >
            <Icon size={32} />
          </ActionIcon>

          <Transition mounted={!collapsed} transition="fade" duration={200} timingFunction="ease">
            {(styles) => (
              <Text
                size="lg"
                style={{
                  ...styles,
                  whiteSpace: 'nowrap',
                }}
              >
                {label}
              </Text>
            )}
          </Transition>
        </Group>
      </NavLink>
    </Tooltip>
  );
}
