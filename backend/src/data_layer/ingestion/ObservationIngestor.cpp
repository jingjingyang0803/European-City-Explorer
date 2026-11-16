#include "ObservationIngestor.h"
#include "domain/Selection.h"

#include <future>
#include <mutex>
#include <vector>

namespace data_layer
{

    void ObservationIngestor::ingest(const domain::Selection &selection)
    {
        std::mutex writerMutex; // Mutex to synchronize concurrent writes to the shared observation writer

        std::vector<std::future<void>> tasks; // Store futures for each asynchronous adapter task so we can wait for all of them to finish
        tasks.reserve(adapters_.size());

        // every adapter receives the full selection and filters for its own source
        for (auto &adapter : adapters_)
        {
            // Launch each adapter's fetch() concurrently on a separate thread
            tasks.push_back(std::async(std::launch::async, [this, &adapter, &selection, &writerMutex]()
                                       {
                domain::FetchResult result = adapter->fetch(selection);

                // the result only points into the adapter's internal storage, which is cleared on the next fetch()
                // therefore the observations need to be copied so the cache owns them.
                std::vector<domain::Observation> observations;
                observations.reserve(result.observations.size());
                for (const domain::Observation *observation : result.observations)
                {
                    observations.push_back(*observation);
                }

                // Acquire the lock while writing to the shared cache
                std::lock_guard<std::mutex> lock(writerMutex);
                writer_.store(std::move(observations));
                writer_.recordFailures(std::move(result.failures)); }));
        }

        // Block until all parallel adapter tasks have completed execution
        for (auto &task : tasks)
        {
            task.get();
        }
    }
}