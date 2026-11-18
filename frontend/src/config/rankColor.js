export const RANK_COLOR_STOPS = [
  { rank: 0, color: '#168A59' },
  { rank: 20, color: '#74BD80' },
  { rank: 40, color: '#E8CB65' },
  { rank: 60, color: '#E9A23B' },
  { rank: 80, color: '#E47756' },
  { rank: 100, color: '#C84C4C' },
];

function hexToRgb(hex) {
  return {
    r: parseInt(hex.slice(1, 3), 16),
    g: parseInt(hex.slice(3, 5), 16),
    b: parseInt(hex.slice(5, 7), 16),
  };
}

function interpolateColor(start, end, ratio) {
  const a = hexToRgb(start);
  const b = hexToRgb(end);

  return (
    '#' +
    [a.r, a.g, a.b]
      .map((value, index) => {
        const target = [b.r, b.g, b.b][index];
        return Math.round(value + (target - value) * ratio)
          .toString(16)
          .padStart(2, '0');
      })
      .join('')
  );
}

export function rankColor(rank, totalRanks) {
  if (rank == null || totalRanks < 1) return '#A0A0A0';

  const value = totalRanks === 1 ? 0 : ((rank - 1) / (totalRanks - 1)) * 100;

  for (let i = 0; i < RANK_COLOR_STOPS.length - 1; i++) {
    const start = RANK_COLOR_STOPS[i];
    const end = RANK_COLOR_STOPS[i + 1];

    if (value <= end.rank) {
      const ratio = (value - start.rank) / (end.rank - start.rank);
      return interpolateColor(start.color, end.color, ratio);
    }
  }

  return RANK_COLOR_STOPS[RANK_COLOR_STOPS.length - 1].color;
}

export default rankColor;
