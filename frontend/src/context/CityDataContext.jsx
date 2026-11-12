import { createContext, useContext, useEffect, useRef, useState } from 'react';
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

// Retry settings: approximately 5 minutes, including request time.
// Can be adjusted if backend startup becomes faster.
const retryDelay = 3000;
const maxAttempts = 95;

// Show the loading page only after 2 seconds.
const loadingDelay = 2000;

// Check whether an error may be caused by a temporarily unavailable backend.
function isConnectionError(err) {
  const status = err.status ?? Number(err.message?.match(/API request failed:\s*(\d+)/)?.[1]);

  return [502, 503, 504].includes(status) || err instanceof TypeError;
}

export function CityDataProvider({ children }) {
  const [cities, setCities] = useState([]);
  const [scores, setScores] = useState([]);
  const [draftWeights, setDraftWeights] = useState({ ...defaultWeights });
  const [appliedWeights, setAppliedWeights] = useState({ ...defaultWeights });

  const [citiesLoading, setCitiesLoading] = useState(true);
  const [scoresLoading, setScoresLoading] = useState(true);

  // Tracks initial loading and recovery after a connection failure.
  const [dataLoading, setDataLoading] = useState(true);
  const [initialLoadFailed, setInitialLoadFailed] = useState(false);
  const [showDelayedLoading, setShowDelayedLoading] = useState(false);
  const [loadingStartTime, setLoadingStartTime] = useState(() => Date.now());

  const [error, setError] = useState(null);
  const [retryCount, setRetryCount] = useState(0);

  const applyTimerRef = useRef(null);

  // Remember the weights to use when reconnecting.
  const targetWeightsRef = useRef({ ...defaultWeights });

  // Initial loading and reconnection.
  useEffect(() => {
    let active = true;
    let retryTimer;
    let loadingTimer;

    const requested = { ...targetWeightsRef.current };

    // Wait 2 seconds before displaying the loading page.
    setShowDelayedLoading(false);

    loadingTimer = setTimeout(() => {
      if (active) {
        setShowDelayedLoading(true);
      }
    }, loadingDelay);

    async function loadData(attempt = 1) {
      try {
        const [cityResult, scoreResult] = await Promise.all([getCities(), getScores(requested)]);

        if (!active) return;

        clearTimeout(loadingTimer);

        setCities(cityResult.cities ?? []);
        setScores(scoreResult.cities ?? []);
        setAppliedWeights(requested);

        setError(null);
        setInitialLoadFailed(false);
        setShowDelayedLoading(false);
        setDataLoading(false);
        setCitiesLoading(false);
        setScoresLoading(false);
      } catch (err) {
        if (!active) return;

        if (attempt < maxAttempts) {
          retryTimer = setTimeout(() => {
            loadData(attempt + 1);
          }, retryDelay);
        } else {
          clearTimeout(loadingTimer);

          setInitialLoadFailed(true);
          setShowDelayedLoading(false);
          setDataLoading(false);
          setCitiesLoading(false);
          setScoresLoading(false);

          console.error('Unable to load city data:', err);
        }
      }
    }

    loadData();

    return () => {
      active = false;
      clearTimeout(retryTimer);
      clearTimeout(loadingTimer);
    };
  }, [retryCount]);

  // Restart the loading and retry cycle.
  function retryLoading() {
    clearTimeout(applyTimerRef.current);

    setDataLoading(true);
    setInitialLoadFailed(false);
    setShowDelayedLoading(false);
    setError(null);

    setCitiesLoading(true);
    setScoresLoading(true);
    setLoadingStartTime(Date.now());

    setRetryCount((prev) => prev + 1);
  }

  // Update scores when the user applies new preferences.
  async function applyPreferences() {
    if (scoresLoading || dataLoading || initialLoadFailed) return;

    const requested = { ...draftWeights };

    setScoresLoading(true);
    setError(null);

    // Short requests only show loading on the Apply Changes button.
    applyTimerRef.current = setTimeout(() => {
      setShowDelayedLoading(true);
    }, loadingDelay);

    try {
      const result = await getScores(requested);

      setScores(result.cities ?? []);
      setAppliedWeights(requested);
      targetWeightsRef.current = requested;
    } catch (err) {
      console.error('Failed to update scores:', err);

      if (isConnectionError(err)) {
        // Retry the requested weights once the backend is available.
        targetWeightsRef.current = requested;
        retryLoading();
      } else {
        setError(err.message);
      }
    } finally {
      clearTimeout(applyTimerRef.current);
      setScoresLoading(false);
    }
  }

  useEffect(() => {
    return () => clearTimeout(applyTimerRef.current);
  }, []);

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
        dataLoading,
        showDelayedLoading,
        initialLoadFailed,
        loadingStartTime,
        retryLoading,
        error,
      }}
    >
      {children}
    </CityDataContext.Provider>
  );
}

export function useCityData() {
  const context = useContext(CityDataContext);

  if (!context) {
    throw new Error('useCityData must be used within CityDataProvider');
  }

  return context;
}
