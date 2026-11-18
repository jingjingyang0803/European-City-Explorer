import { StrictMode } from 'react';
import { createRoot } from 'react-dom/client';
import { MantineProvider } from '@mantine/core';
import { BrowserRouter } from 'react-router';

import App from './components/layout/AppLayout';
import { CityDataProvider } from './context/CityDataProvider';
import './main.css';
import theme from './theme';

import 'flag-icons/css/flag-icons.min.css';

createRoot(document.getElementById('root')).render(
  <StrictMode>
    <MantineProvider theme={theme}>
      <BrowserRouter>
        <CityDataProvider>
          <App />
        </CityDataProvider>
      </BrowserRouter>
    </MantineProvider>
  </StrictMode>
);
