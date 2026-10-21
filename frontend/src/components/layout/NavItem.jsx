import { ActionIcon, Group, Text, Tooltip } from '@mantine/core';
import { NavLink, useLocation } from 'react-router';

export default function NavEntry({ icon: Icon, route, collapsed, label, onClick }) {
  const location = useLocation();

  return (
    <Tooltip label={label} position="right" disabled={!collapsed}>
      <NavLink
        to={route}
        onClick={onClick}
        style={{
          textDecoration: 'none',
          color: 'inherit',
        }}
      >
        <Group wrap="nowrap">
          <ActionIcon
            size="input-md"
            variant={location.pathname === route ? 'light' : 'subtle'}
            color="blue"
            style={{ flexShrink: 0 }}
          >
            <Icon size={32} />
          </ActionIcon>

          {!collapsed && (
            <Text size="lg" style={{ whiteSpace: 'nowrap' }}>
              {label}
            </Text>
          )}
        </Group>
      </NavLink>
    </Tooltip>
  );
}
