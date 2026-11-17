import { useEffect, useRef, useState } from 'react';
import { CityDataContext } from './CityDataContext';
import { getCities, getScores } from '../api/cityApi';
import { mockFailures } from '../mocks/mockFailures';

const useMockFailures = import.meta.env.DEV && import.meta.env.VITE_MOCK_FAILURES === 'true';

function getFailures(apiFailures) {
  return useMockFailures ? mockFailures : (apiFailures ?? []);
}

// Slider values are 1–5. Backend uses them as relative weights.
const defaultWeights = {
  quality_of_life: 3,
  housing: 3,
  mobility: 3,
  labour_market: 3,
  culture_education_and_tourism: 3,
};

// Retry settings.
const retryDelay = 3000;
const maxWaitTime = 300000; // 5 minutes

// Show the loading page only after 0.1 second.
const loadingDelay = 100;

// Check whether an error may be caused by a temporarily unavailable backend.
function isConnectionError(err) {
  const status = err.status ?? Number(err.message?.match(/API request failed:\s*(\d+)/)?.[1]);

  return [502, 503, 504].includes(status) || err instanceof TypeError;
}

export function CityDataProvider({ children }) {
  const [cities, setCities] = useState([]);
  const [scores, setScores] = useState([]);
  const [failures, setFailures] = useState([]);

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

  // Changing this value starts a new retry cycle.
  const [retryCount, setRetryCount] = useState(0);

  const applyTimerRef = useRef(null);

  // Remember the weights to use when reconnecting.
  const targetWeightsRef = useRef({ ...defaultWeights });

  // Initial loading and reconnection.
  useEffect(() => {
    let active = true;
    let completed = false;

    let retryTimer;
    let loadingTimer;
    let timeoutTimer;

    const requested = { ...targetWeightsRef.current };

    function finishWithTimeout() {
      if (!active || completed) return;

      completed = true;

      clearTimeout(retryTimer);
      clearTimeout(loadingTimer);
      clearTimeout(timeoutTimer);

      setInitialLoadFailed(true);
      setShowDelayedLoading(false);
      setDataLoading(false);
      setCitiesLoading(false);
      setScoresLoading(false);

      console.error('Unable to load city data within 5 minutes.');
    }

    // Calculate the remaining time based on the loading start time.
    const remainingTime = Math.max(0, maxWaitTime - (Date.now() - loadingStartTime));

    timeoutTimer = setTimeout(finishWithTimeout, remainingTime);

    // Show loading page if loading takes more than 2 seconds.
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

        clearTimeout(retryTimer);
        clearTimeout(loadingTimer);
        clearTimeout(timeoutTimer);

        setCities(cityResult.cities ?? []);
        setScores(scoreResult.cities ?? []);
        setFailures(getFailures(scoreResult.failures));
        setAppliedWeights(requested);

        setError(null);
        setInitialLoadFailed(false);
        setShowDelayedLoading(false);
        setDataLoading(false);
        setCitiesLoading(false);
        setScoresLoading(false);
      } catch (err) {
        if (!active || completed) return;

        // Keep retrying until the 5-minute timeout is reached.
        if (isConnectionError(err)) {
          retryTimer = setTimeout(loadData, retryDelay);
        } else {
          completed = true;

          clearTimeout(loadingTimer);
          clearTimeout(timeoutTimer);

          setError(err.message);
          setInitialLoadFailed(true);
          setShowDelayedLoading(false);
          setDataLoading(false);
          setCitiesLoading(false);
          setScoresLoading(false);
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
    let recovering = false;

    setScoresLoading(true);
    setError(null);

    // Short requests only show loading on the Apply Changes button.
    applyTimerRef.current = setTimeout(() => {
      setShowDelayedLoading(true);
    }, loadingDelay);

    try {
      const result = await getScores(requested);

      setScores(result.cities ?? []);
      setFailures(getFailures(result.failures));
      setAppliedWeights(requested);
      targetWeightsRef.current = requested;
    } catch (err) {
      console.error('Failed to update scores:', err);

      if (isConnectionError(err)) {
        recovering = true;

        // Retry the requested weights once the backend is available.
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
