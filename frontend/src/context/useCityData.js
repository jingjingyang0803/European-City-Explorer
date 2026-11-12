import { useContext } from 'react';
import { CityDataContext } from './CityDataContext';

export function useCityData() {
  const context = useContext(CityDataContext);

  if (!context) {
    throw new Error('useCityData must be used within CityDataProvider');
  }

  return context;
}
