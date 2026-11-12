import { AppShell, Burger, Drawer, Group, Text } from '@mantine/core';
import { useDisclosure } from '@mantine/hooks';
import { Navigate, Route, Routes, useLocation } from 'react-router';

import routes from '../../config/routes';
import { useCityData } from '../../context/useCityData';
import categories from '../../config/categoryMetadata';

import Sidebar from './Sidebar';
import PreferencesPanel from '../preferences/PreferencesPanel';
import ExplorePage from '../../pages/ExplorePage';
import RankingPage from '../../pages/RankingPage';
import ComparisonPage from '../../pages/ComparisonPage';
import HowToUsePage from '../../pages/HowToUsePage';
import LoadingState from '../common/LoadingState';

import '@mantine/core/styles.css';

export default function AppLayout() {
  const [navOpened, { toggle: toggleNav }] = useDisclosure(true);
  const [mobileOpened, mobileMenu] = useDisclosure(false);

  const location = useLocation();

  const showPreferences = [
    routes.home,
    routes.ranking,
    routes.comparison,
    routes.howToUse,
  ].includes(location.pathname);

  const {
    cities,
    scores,
    draftWeights,
    setDraftWeights,
    applyPreferences,
    scoresLoading,
    dataLoading,
    initialLoadFailed,
    error,
    showDelayedLoading,
  } = useCityData();

  const isHowToUse = location.pathname === routes.howToUse;

  const showLoading = !isHowToUse && (initialLoadFailed || showDelayedLoading);

  // Avoid rendering empty pages during the first 2 seconds of loading.
  const hideEmptyPage =
    !isHowToUse && dataLoading && !showLoading && (cities.length === 0 || scores.length === 0);

  const preferenceProps = {
    preferences: Object.fromEntries(
      Object.entries(categories).map(([uiKey, { apiKey }]) => [uiKey, draftWeights[apiKey]])
    ),
    onPreferenceChange: (key, value) =>
      setDraftWeights((prev) => ({
        ...prev,
        [categories[key].apiKey]: value,
      })),
    onApply: applyPreferences,
    loading: scoresLoading,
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
        withCloseButton={false}
        position="left"
        size="min(300px, 85vw)"
        padding="md"
      >
        <Sidebar opened mobile onNavigate={mobileMenu.close} />
      </Drawer>

      <AppShell
        navbar={{
          width: navOpened ? 280 : 100,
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
        className="app-shell"
      >
        <AppShell.Navbar p="md" bd={0} bg="#F2F5F8" className="app-navbar">
          <Sidebar opened={navOpened} toggle={toggleNav} />
        </AppShell.Navbar>

        <AppShell.Main
          className={`app-main ${location.pathname === routes.home ? 'map-main' : 'scroll-main'}`}
        >
          <div className="page-layout">
            {error && !isHowToUse && (
              <Text c="red" size="sm" role="alert">
                {error}
              </Text>
            )}

            {showPreferences && !isHowToUse && (
              <section className="inline-preferences">
                <PreferencesPanel {...preferenceProps} />
              </section>
            )}

            {showLoading ? (
              <LoadingState />
            ) : !hideEmptyPage ? (
              <Routes>
                <Route path={routes.home} element={<ExplorePage />} />
                <Route path={routes.ranking} element={<RankingPage />} />
                <Route path={routes.comparison} element={<ComparisonPage />} />
                <Route path={routes.howToUse} element={<HowToUsePage />} />
                <Route path="*" element={<Navigate to={routes.home} replace />} />
              </Routes>
            ) : null}
          </div>
        </AppShell.Main>

        <AppShell.Aside p="md" bd={0} bg="#F2F5F8" className="app-aside">
          {showPreferences && (
            <div className="aside-content">
              <PreferencesPanel {...preferenceProps} />
            </div>
          )}
        </AppShell.Aside>
      </AppShell>
    </>
  );
}
