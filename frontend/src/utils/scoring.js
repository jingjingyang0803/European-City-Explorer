export const SCORE_STEPS = [
  { min: 90, color: '#1b7a3d' },
  { min: 80, color: '#5aae4f' },
  { min: 70, color: '#b5cf4a' },
  { min: 60, color: '#f2c94c' },
  { min: 40, color: '#ee8a3b' },
  { min: 20, color: '#b71c1c' },
];

export function scoreColor(score) {
  const step = SCORE_STEPS.find((s) => score >= s.min);
  return step ? step.color : SCORE_STEPS[SCORE_STEPS.length - 1].color;
}
