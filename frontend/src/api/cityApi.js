const API_BASE = 'http://localhost:8080/api';

export async function getCities() {
  const response = await fetch(`${API_BASE}/cities`);

  if (!response.ok) {
    throw new Error('Failed to fetch cities');
  }

  return response.json();
}

export async function getScores(weights) {
  const params = new URLSearchParams(weights);

  const response = await fetch(`${API_BASE}/scores?${params.toString()}`);

  if (!response.ok) {
    throw new Error('Failed to fetch scores');
  }

  return response.json();
}
