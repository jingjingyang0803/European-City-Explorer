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

  useEffect(() => {
    let active = true;
    Promise.allSettled([getCities(), getScores(defaultWeights)]).then(
      ([cityResult, scoreResult]) => {
        if (!active) return;
        if (cityResult.status === 'fulfilled') setCities(cityResult.value.cities ?? []);
        if (scoreResult.status === 'fulfilled') setScores(scoreResult.value.cities ?? []);
        const failures = [cityResult, scoreResult].filter((x) => x.status === 'rejected');
        if (failures.length) setError(failures.map((x) => x.reason.message).join('; '));
        setCitiesLoading(false);
        setScoresLoading(false);
      }
    );
    return () => {
      active = false;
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
