import { createContext, useContext, useEffect, useState } from 'react';
import { getCities, getScores } from '../api/cityApi';

const CityDataContext = createContext(null);

// Slider values are 1–5. Backend uses them as relative weights.
const defaultWeights = {
  quality_of_life: 3,
  housing: 3,
  mobility: 3,
  labour_market: 3,
  culture_education_and_tourism: 3,
};

export function CityDataProvider({ children }) {
  const [cities, setCities] = useState([]);
  const [scores, setScores] = useState([]);
  const [draftWeights, setDraftWeights] = useState({ ...defaultWeights });
  const [appliedWeights, setAppliedWeights] = useState({ ...defaultWeights });
  const [citiesLoading, setCitiesLoading] = useState(true);
  const [scoresLoading, setScoresLoading] = useState(true);
  const [error, setError] = useState(null);

  const [loadingStartTime] = useState(() => Date.now());

  useEffect(() => {
    let active = true;
    let retryTimer;

    // Retry settings: currently ~5 minutes (99 × 3 seconds, plus request time).
    // Can be reduced if backend startup becomes faster.
    const retryDelay = 3000;
    const maxAttempts = 100;

    async function loadData(attempt = 1) {
      try {
        const [cityResult, scoreResult] = await Promise.all([
          getCities(),
          getScores(defaultWeights),
        ]);

        if (!active) return;

        setCities(cityResult.cities ?? []);
        setScores(scoreResult.cities ?? []);
        setError(null);
        setCitiesLoading(false);
        setScoresLoading(false);
      } catch (err) {
        if (!active) return;

        if (attempt < maxAttempts) {
          retryTimer = setTimeout(() => {
            loadData(attempt + 1);
          }, retryDelay);
        } else {
          setError(err.message);
          setCitiesLoading(false);
          setScoresLoading(false);
        }
      }
    }

    loadData();

    return () => {
      active = false;
      clearTimeout(retryTimer);
    };
  }, []);

  async function applyPreferences() {
    if (scoresLoading) return;
    const requested = { ...draftWeights };
    setScoresLoading(true);
    setError(null);
    try {
      const result = await getScores(requested);
      setScores(result.cities ?? []);
      setAppliedWeights(requested);
    } catch (err) {
      setError(err.message);
    } finally {
      setScoresLoading(false);
    }
  }

  return (
    <CityDataContext.Provider
      value={{
        cities,
        scores,
        draftWeights,
        setDraftWeights,
        appliedWeights,
        applyPreferences,
        citiesLoading,
        scoresLoading,
        loadingStartTime,
        error,
      }}
    >
      {children}
    </CityDataContext.Provider>
  );
}

export function useCityData() {
  const context = useContext(CityDataContext);
  if (!context) throw new Error('useCityData must be used within CityDataProvider');
  return context;
}
