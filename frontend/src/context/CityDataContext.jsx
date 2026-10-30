import {
  createContext,
  useContext,
  useEffect,
  useState,
} from "react";

import { getCities, getScores } from "../api/cityApi";

const CityDataContext = createContext(null);

const defaultWeights = {
  quality_of_life: 3,
  housing: 3,
  mobility: 3,
  labour_market: 3,
  culture_tourism: 3,
};

export function CityDataProvider({ children }) {
  const [cities, setCities] = useState([]);
  const [scores, setScores] = useState([]);

  const [draftWeights, setDraftWeights] = useState(defaultWeights);
  const [appliedWeights, setAppliedWeights] = useState(defaultWeights);

  const [loading, setLoading] = useState(false);
  const [error, setError] = useState(null);

  // Load initial data
  useEffect(() => {
    async function loadData() {
      setLoading(true);

      try {
        const [cityData, scoreData] = await Promise.all([
          getCities(),
          getScores(defaultWeights),
        ]);

        setCities(cityData.cities);
        setScores(scoreData.cities);
        setError(null);
      } catch (err) {
        setError(err.message);
      } finally {
        setLoading(false);
      }
    }

    loadData();
  }, []);

  // Called only when Apply is clicked
  async function applyPreferences() {
    setLoading(true);

    try {
      const newWeights = { ...draftWeights };
      const scoreData = await getScores(newWeights);

      setScores(scoreData.cities);
      setAppliedWeights(newWeights);
      setError(null);
    } catch (err) {
      setError(err.message);
    } finally {
      setLoading(false);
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
        loading,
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
    throw new Error("useCityData must be used within CityDataProvider");
  }

  return context;
}