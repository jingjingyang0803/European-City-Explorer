#pragma once


class ObservationIngestor {
public:

    ObservationIngestor() = default;
    ~ObservationIngestor() = default;

private:
    IObservationWriter& writer_;
    std::vector<unique_ptr<ISourceAdapter>>adapters_;
};