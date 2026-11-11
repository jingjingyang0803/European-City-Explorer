import { useEffect, useState } from 'react';
import { Center, Loader, Progress, Stack, Text, Title } from '@mantine/core';

const MAX_WAIT_SECONDS = 300; // Approx. 5 minutes

export default function LoadingState() {
  const [elapsed, setElapsed] = useState(0);

  useEffect(() => {
    const start = Date.now();

    const timer = setInterval(() => {
      setElapsed(Math.floor((Date.now() - start) / 1000));
    }, 1000);

    return () => clearInterval(timer);
  }, []);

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
