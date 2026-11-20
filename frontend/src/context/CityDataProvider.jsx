import { useEffect, useRef, useState } from 'react';
import { CityDataContext } from './CityDataContext';
import { getCities, getScores } from '../api/cityApi';
import { mockFailures } from '../mocks/mockFailures';

const useMockFailures = import.meta.env.DEV && import.meta.env.VITE_MOCK_FAILURES === 'true';

// Slider values are 1–5.
const defaultWeights = {
  quality_of_life: 3,
  housing: 3,
  mobility: 3,
  labour_market: 3,
  culture_education_and_tourism: 3,
};

const retryDelay = 3000;
const maxWaitTime = 60000;
const loadingDelay = 100;

function isConnectionError(err) {
  const status = err.status ?? Number(err.message?.match(/API request failed:\s*(\d+)/)?.[1]);

  return [502, 503, 504].includes(status) || err instanceof TypeError;
}

function getFailures(failures) {
  return useMockFailures ? mockFailures : (failures ?? []);
}

export function CityDataProvider({ children }) {
  const [cities, setCities] = useState([]);
  const [scores, setScores] = useState([]);
  const [failures, setFailures] = useState([]);
  const [totalSuccessfulFetches, setTotalSuccessfulFetches] = useState(0);
  const [totalFailures, setTotalFailures] = useState(0);

  const [draftWeights, setDraftWeights] = useState({ ...defaultWeights });
  const [appliedWeights, setAppliedWeights] = useState({ ...defaultWeights });

  const [citiesLoading, setCitiesLoading] = useState(true);
  const [scoresLoading, setScoresLoading] = useState(true);
  const [dataLoading, setDataLoading] = useState(true);
  const [initialLoadFailed, setInitialLoadFailed] = useState(false);
  const [showDelayedLoading, setShowDelayedLoading] = useState(false);
  const [loadingStartTime, setLoadingStartTime] = useState(() => Date.now());

  const [error, setError] = useState(null);
  const [retryCount, setRetryCount] = useState(0);

  const applyTimerRef = useRef(null);
  const targetWeightsRef = useRef({ ...defaultWeights });

  function updateScores(result, weights) {
    const nextFailures = getFailures(result.failures);

    setScores(result.cities ?? []);
    setFailures(nextFailures);

    setTotalSuccessfulFetches(result.totalSuccessfulFetches ?? 0);

    setTotalFailures(
      useMockFailures
        ? nextFailures.filter((f) => f.reason !== 'NOT_FOUND').length
        : (result.totalFailures ?? 0)
    );

    setAppliedWeights(weights);
  }

  // Initial loading and reconnection.
  useEffect(() => {
    let active = true;
    let completed = false;
    let retryTimer;
    let loadingTimer;
    let timeoutTimer;

    const requested = { ...targetWeightsRef.current };

    function finishLoading() {
      clearTimeout(retryTimer);
      clearTimeout(loadingTimer);
      clearTimeout(timeoutTimer);

      setShowDelayedLoading(false);
      setDataLoading(false);
      setCitiesLoading(false);
      setScoresLoading(false);
    }

    function finishWithTimeout() {
      if (!active || completed) return;

      completed = true;
      finishLoading();
      setInitialLoadFailed(true);
      setError('Unable to load city data.');

      console.error('Unable to load city data within 1 minute.');
    }

    const remainingTime = Math.max(0, maxWaitTime - (Date.now() - loadingStartTime));

    timeoutTimer = setTimeout(finishWithTimeout, remainingTime);

    loadingTimer = setTimeout(() => {
      if (active && !completed) {
        setShowDelayedLoading(true);
      }
    }, loadingDelay);

    async function loadData() {
      try {
        const [cityResult, scoreResult] = await Promise.all([getCities(), getScores(requested)]);

        if (!active || completed) return;

        completed = true;
        finishLoading();

        setCities(cityResult.cities ?? []);
        updateScores(scoreResult, requested);

        setError(null);
        setInitialLoadFailed(false);
      } catch (err) {
        if (!active || completed) return;

        if (isConnectionError(err)) {
          retryTimer = setTimeout(loadData, retryDelay);
        } else {
          completed = true;
          finishLoading();

          setError(err.message);
          setInitialLoadFailed(true);
        }
      }
    }

    loadData();

    return () => {
      active = false;
      clearTimeout(retryTimer);
      clearTimeout(loadingTimer);
      clearTimeout(timeoutTimer);
    };
  }, [retryCount, loadingStartTime]);

  // Restart loading after a connection failure.
  function retryLoading() {
    clearTimeout(applyTimerRef.current);

    setDataLoading(true);
    setInitialLoadFailed(false);
    setShowDelayedLoading(false);
    setError(null);
    setCitiesLoading(true);
    setScoresLoading(true);

    setLoadingStartTime(Date.now());
    setRetryCount((count) => count + 1);
  }

  // Update scores when preferences are applied.
  async function applyPreferences() {
    if (scoresLoading || dataLoading || initialLoadFailed) return;

    const requested = { ...draftWeights };
    let recovering = false;

    setScoresLoading(true);
    setError(null);

    applyTimerRef.current = setTimeout(() => {
      setShowDelayedLoading(true);
    }, loadingDelay);

    try {
      const result = await getScores(requested);

      updateScores(result, requested);
      targetWeightsRef.current = requested;
    } catch (err) {
      console.error('Failed to update scores:', err);

      if (isConnectionError(err)) {
        recovering = true;
        targetWeightsRef.current = requested;
        retryLoading();
      } else {
        setError(err.message);
      }
    } finally {
      clearTimeout(applyTimerRef.current);

      if (!recovering) {
        setScoresLoading(false);
        setShowDelayedLoading(false);
      }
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
        failures,
        totalSuccessfulFetches,
        totalFailures,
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
