import { useState } from 'react';
import { AppShell } from '@mantine/core';
import { Navigate, Route, Routes } from 'react-router';
import { useDisclosure } from '@mantine/hooks';

import routes from '../../utils/routes';
import { defaultPreferences } from '../../utils/ranking';

import Nav from './Nav';
import Aside from './Aside';
import ExplorePage from '../../pages/ExplorePage';
import RankingPage from '../../pages/RankingPage';
import ComparisonPage from '../../pages/ComparisonPage';

import '@mantine/core/styles.css';

export default function App() {
  const [opened, { toggle }] = useDisclosure(true);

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

  return (
    <AppShell
      navbar={{ width: opened ? 235 : 85 }}
      aside={{ width: 510 }}
      p="xs"
      bg="#F2F5F8"
      styles={{
        root: {
          height: '100dvh',
          overflow: 'hidden',
        },
        navbar: {
          transition: 'width 200ms ease',
        },
      }}
    >
      <AppShell.Navbar p="xs" pr={0} bd={0} bg="#F2F5F8">
        <Nav opened={opened} toggle={toggle} />
      </AppShell.Navbar>

      <AppShell.Main h="100%" mih={0} bg="#F2F5F8">
        <Routes>
          <Route
            path={routes.home}
            element={<ExplorePage appliedPreferences={appliedPreferences} />}
          />
          <Route path={routes.ranking} element={<RankingPage />} />
          <Route path={routes.comparison} element={<ComparisonPage />} />
          <Route path="*" element={<Navigate to={routes.home} replace />} />
        </Routes>
      </AppShell.Main>

      <AppShell.Aside p="xs" pl={0} bd={0} bg="#F2F5F8">
        <Aside
          preferences={preferences}
          onPreferenceChange={handlePreferenceChange}
          onApply={handleApply}
        />
      </AppShell.Aside>
    </AppShell>
  );
}
