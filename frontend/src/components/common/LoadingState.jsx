import { useEffect, useState } from 'react';
import { Button, Center, Loader, Progress, Stack, Text, Title } from '@mantine/core';

import { useCityData } from '../../context/useCityData';

const MAX_WAIT_SECONDS = 60; // Approximately 1 minute

export default function LoadingState() {
  const { loadingStartTime, initialLoadFailed, retryLoading } = useCityData();

  const [elapsed, setElapsed] = useState(() => Math.floor((Date.now() - loadingStartTime) / 1000));

  useEffect(() => {
    if (initialLoadFailed) return;

    const updateElapsed = () => {
      setElapsed(Math.floor((Date.now() - loadingStartTime) / 1000));
    };

    updateElapsed();

    const timer = setInterval(updateElapsed, 1000);

    return () => clearInterval(timer);
  }, [loadingStartTime, initialLoadFailed]);

  const formatTime = (seconds) => {
    const minutes = Math.floor(seconds / 60);
    const remainingSeconds = seconds % 60;

    return `${minutes}:${String(remainingSeconds).padStart(2, '0')}`;
  };

  return (
    <Center mih={400} h="100%" style={{ flex: 1 }}>
      <Stack align="center" gap="md" w={340}>
        {initialLoadFailed ? (
          <>
            <Title order={3} ta="center">
              Still waiting for city data
            </Title>

            <Text size="sm" c="dimmed" ta="center">
              The server is taking longer than expected to start. Please try again in a moment.
            </Text>

            <Button onClick={retryLoading}>Try Again</Button>
          </>
        ) : (
          <>
            <Loader size="lg" type="dots" />

            <Title order={3}>Loading city data...</Title>

            <Text size="sm" c="dimmed" ta="center">
              Preparing city rankings and scores. This should be ready within a minute.
            </Text>

            <Progress
              value={Math.min((elapsed / MAX_WAIT_SECONDS) * 100, 100)}
              w="100%"
              size="sm"
              radius="xl"
              animated
            />

            <Text size="xs" c="dimmed">
              Time elapsed: {formatTime(elapsed)}
            </Text>
          </>
        )}
      </Stack>
    </Center>
  );
}
