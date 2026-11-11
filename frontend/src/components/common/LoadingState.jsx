import { useEffect, useState } from 'react';
import { Center, Loader, Progress, Stack, Text, Title } from '@mantine/core';
import { useCityData } from '../../context/CityDataContext';

const MAX_WAIT_SECONDS = 300; // Approximately 5 minutes

export default function LoadingState() {
  const { loadingStartTime } = useCityData();

  const [elapsed, setElapsed] = useState(() => Math.floor((Date.now() - loadingStartTime) / 1000));

  useEffect(() => {
    const timer = setInterval(() => {
      setElapsed(Math.floor((Date.now() - loadingStartTime) / 1000));
    }, 1000);

    return () => clearInterval(timer);
  }, [loadingStartTime]);

  const formatTime = (seconds) => {
    const minutes = Math.floor(seconds / 60);
    const remainingSeconds = seconds % 60;
    return `${minutes}:${String(remainingSeconds).padStart(2, '0')}`;
  };

  return (
    <Center mih={400} h="100%" style={{ flex: 1 }}>
      <Stack align="center" gap="md" w={340}>
        <Loader size="lg" type="dots" />

        <Title order={3}>Loading city data...</Title>

        <Text size="sm" c="dimmed" ta="center">
          Preparing city rankings and scores. This may take up to 5 minutes.
        </Text>

        <Progress
          value={Math.min((elapsed / MAX_WAIT_SECONDS) * 100, 100)}
          w="100%"
          size="sm"
          radius="xl"
          animated
        />

        <Text size="xs" c="dimmed">
          Time elapsed: {formatTime(elapsed)} / ~5:00
        </Text>
      </Stack>
    </Center>
  );
}
