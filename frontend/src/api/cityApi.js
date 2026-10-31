const API_BASE = '/api';

async function readJson(response) {
  if (!response.ok) throw new Error(`API request failed: ${response.status}`);
  return response.json();
}

export async function getCities() {
  return readJson(await fetch(`${API_BASE}/cities`));
}

export async function getScores(weights) {
  const params = new URLSearchParams();
  for (const [key, value] of Object.entries(weights)) {
    params.set(key, String(value));
  }
  return readJson(await fetch(`${API_BASE}/scores?${params.toString()}`));
}
