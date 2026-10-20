import { useState } from 'react';
import { AppShell, Burger, Drawer, Group, Text } from '@mantine/core';
import { useDisclosure } from '@mantine/hooks';
import { Navigate, Route, Routes, useLocation } from 'react-router';

import routes from '../../routes/routes';
import { defaultPreferences } from '../../utils/ranking';

import Nav from './Sidebar';
import Aside from '../preferences/PreferencesPanel';
import ExplorePage from '../../pages/ExplorePage';
import RankingPage from '../../pages/RankingPage';
import ComparisonPage from '../../pages/ComparisonPage';

import '@mantine/core/styles.css';

export default function App() {
  const [navOpened, { toggle: toggleNav }] = useDisclosure(true);
  const [mobileOpened, mobileMenu] = useDisclosure(false);

  const location = useLocation();

  const showPreferences = location.pathname === routes.home || location.pathname === routes.ranking;

  const [preferences, setPreferences] = useState({
    ...defaultPreferences,
  });

  const [appliedPreferences, setAppliedPreferences] = useState({
    ...defaultPreferences,
  });

  function handlePreferenceChange(key, value) {
    setPreferences((previous) => ({
      ...previous,
      [key]: value,
    }));
  }

  function handleApply() {
    setAppliedPreferences({ ...preferences });
  }

  const preferenceProps = {
    preferences,
    onPreferenceChange: handlePreferenceChange,
    onApply: handleApply,
  };

  return (
    <>
      <header className="mobile-header">
        <Group gap="sm" wrap="nowrap">
          <Burger
            opened={mobileOpened}
            onClick={mobileMenu.toggle}
            aria-label="Toggle navigation menu"
          />
          <Text fw={700}>European City Explorer</Text>
        </Group>
      </header>

      <Drawer
        opened={mobileOpened}
        onClose={mobileMenu.close}
        position="left"
        size="min(300px, 85vw)"
        padding="md"
      >
        <Nav opened={true} mobile={true} onNavigate={mobileMenu.close} />
      </Drawer>

      <AppShell
        navbar={{
          width: navOpened ? 280 : 85,
          breakpoint: '56.25em',
          collapsed: { mobile: true },
        }}
        aside={{
          width: 380,
          breakpoint: '75em',
          collapsed: {
            mobile: true,
            desktop: !showPreferences,
          },
        }}
        padding="md"
        bg="#F2F5F8"
      >
        <AppShell.Navbar p="xs" bd={0} bg="#F2F5F8">
          <Nav opened={navOpened} toggle={toggleNav} />
        </AppShell.Navbar>

        <AppShell.Main className="app-main">
          <div className="page-layout">
            <Routes>
              <Route
                path={routes.home}
                element={<ExplorePage appliedPreferences={appliedPreferences} />}
              />

              <Route
                path={routes.ranking}
                element={<RankingPage appliedPreferences={appliedPreferences} />}
              />

              <Route path={routes.comparison} element={<ComparisonPage />} />

              <Route path="*" element={<Navigate to={routes.home} replace />} />
            </Routes>

            {showPreferences && (
              <section className="inline-preferences">
                <Aside {...preferenceProps} />
              </section>
            )}
          </div>
        </AppShell.Main>

        <AppShell.Aside p="md" bd={0} bg="#F2F5F8">
          {showPreferences && (
            <div className="aside-content">
              <Aside {...preferenceProps} />
            </div>
          )}
        </AppShell.Aside>
      </AppShell>
    </>
  );
}
