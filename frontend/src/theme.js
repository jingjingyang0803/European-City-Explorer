import { createTheme } from '@mantine/core';

const theme = createTheme({
  primaryColor: 'brand',

  colors: {
    brand: [
      '#E8F4FF',
      '#D1E9FF',
      '#A3D3FF',
      '#75BCFF',
      '#47A6F5',
      '#258BE5',
      '#1976D2',
      '#125FA9',
      '#0C477F',
      '#073255',
    ],
  },

  black: '#252B35',

  headings: {
    fontFamily: 'inherit',
    fontWeight: '700',
  },
});

export default theme;
