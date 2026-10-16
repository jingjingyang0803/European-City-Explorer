import react from '@vitejs/plugin-react';
import { defineConfig } from 'vite';

export default defineConfig({
  plugins: [react()],

  /* Configuring proxy for API requests to the backend server.
   * This allows the frontend to make requests to relative instead of absolute paths
   */
  server: { proxy: { '/api': 'http://localhost:8080' } },
});
