import { Center, Loader, Stack, Text, Title } from '@mantine/core';

export default function LoadingState() {
  return (
    <Center mih={400} h="100%" style={{ flex: 1 }}>
      <Stack align="center" gap="md">
        <Loader size="lg" type="dots" />

        <Title order={3}>Loading city data...</Title>

        <Text size="sm" c="dimmed" ta="center">
          Preparing city rankings and scores. This may take a moment.
        </Text>
      </Stack>
    </Center>
  );
}
