export const SCORE_STEPS = [
  { min: 90, color: '#1b7a3d' },
  { min: 80, color: '#5aae4f' },
  { min: 70, color: '#b5cf4a' },
  { min: 60, color: '#f2c94c' },
  { min: 40, color: '#ee8a3b' },
  { min: 20, color: '#b71c1c' },
];

const COLOR_STOPS = [
  { score: 0, color: '#2563EB' },
  { score: 50, color: '#FACC15' },
  { score: 100, color: '#DC2626' },
];

function hexToRgb(hex) {
  return {
    r: parseInt(hex.slice(1, 3), 16),
    g: parseInt(hex.slice(3, 5), 16),
    b: parseInt(hex.slice(5, 7), 16),
  };
}

function rgbToHex({ r, g, b }) {
  return '#' + [r, g, b].map((value) => Math.round(value).toString(16).padStart(2, '0')).join('');
}

function interpolateColor(start, end, ratio) {
  const a = hexToRgb(start);
  const b = hexToRgb(end);

  return rgbToHex({
    r: a.r + (b.r - a.r) * ratio,
    g: a.g + (b.g - a.g) * ratio,
    b: a.b + (b.b - a.b) * ratio,
  });
}

export function scoreColor(score) {
  const value = Math.max(0, Math.min(100, Number(score) || 0));

  for (let i = 0; i < COLOR_STOPS.length - 1; i++) {
    const start = COLOR_STOPS[i];
    const end = COLOR_STOPS[i + 1];

    if (value <= end.score) {
      const range = end.score - start.score;
      const ratio = (value - start.score) / range;

      return interpolateColor(start.color, end.color, ratio);
    }
  }

  return COLOR_STOPS[COLOR_STOPS.length - 1].color;
}

export { COLOR_STOPS };
