import cities from '../data/cities';
import categories from '../data/categories';

// All available scoring categories
export const categoryKeys = Object.keys(categories);

// Default user preferences
export const defaultPreferences = Object.fromEntries(categoryKeys.map((key) => [key, 3]));

// Calculate a weighted overall score for a city
export function calculateScore(city, preferences = defaultPreferences) {
  const totalWeight = categoryKeys.reduce((sum, key) => sum + preferences[key], 0);

  if (totalWeight === 0) return 0;

  const weightedScore = categoryKeys.reduce(
    (sum, key) => sum + city.scores[key] * preferences[key],
    0
  );

  return Math.round(weightedScore / totalWeight);
}

// Sort cities by overall score or a specific category
export function getRanking(category = 'overall', preferences = defaultPreferences) {
  return cities
    .map((city) => ({
      ...city,
      rankingScore:
        category === 'overall' ? calculateScore(city, preferences) : city.scores[category],
    }))
    .sort((a, b) => b.rankingScore - a.rankingScore || a.name.localeCompare(b.name));
}
