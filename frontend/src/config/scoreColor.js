export const COLOR_STOPS = [
  { score: 0, color: '#FFF0DC' },
  { score: 20, color: '#FBD5A5' },
  { score: 40, color: '#F6B76D' },
  { score: 60, color: '#EE943F' },
  { score: 80, color: '#D96B20' },
  { score: 100, color: '#A94A12' },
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

export default scoreColor;
