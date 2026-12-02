
#include "AcquaConfig.h"
#include "DeviceMap.h"
#include "HttpSink.h"
#include "MariadbInstantSink.h"
#include "Measurement.h"
#include "MeasurementQueue.h"
#include "ModbusSource.h"
#include "Registry.h"
#include "SinkRunner.h"
#include "Source.h"
#include "SourceRunner.h"
#include <chrono>
#include <csignal>
#include <exception>
#include <iostream>
#include <memory>
#include <string>
#include <unistd.h>
#include <vector>

namespace {
volatile std::sig_atomic_t g_stop = 0;
void OnSignal(int) { g_stop = 1; }
} // namespace

int main() {
    std::signal(SIGINT, OnSignal);
    std::signal(SIGTERM, OnSignal);

    AcquaConfig config;
    try {
        config = GetAcquaConfig();
    } catch (std::exception &e) {
        std::cerr << "Failed to parse configuration: " << e.what() << "\n";
        return 1;
    }

    Registry registry;
    MeasurementQueue source_queue(1024);
    std::vector<std::unique_ptr<SourceRunner>> runners;

    // Build Sources
    std::vector<std::unique_ptr<Source>> sources;
    for (SourceConfig &source_config : config.sources) {
        SourceId id = registry.RegisterSource(source_config);
        switch (source_config.type) {
        case SourceType::Modbus: {
            sources.push_back(std::make_unique<ModbusSource>(
                id, ParseDeviceMap(source_config.config_file), registry));
            break;
        }
        }
    }

    // Sources must register all their fields upon construction.  The registry
    // is not yet thread safe.

    // Start source threads
    for (std::unique_ptr<Source> &source : sources) {
        runners.push_back(std::make_unique<SourceRunner>(
            std::move(source), source_queue, std::chrono::seconds(1)));
    }

    // Start the sink threads
    std::vector<std::unique_ptr<SinkRunner>> sinks;
    for (SinkConfig &sink_config : config.sinks) {
        switch (sink_config.type) {
        case SinkType::Http: {
            sinks.push_back(std::make_unique<SinkRunner>(
                std::make_unique<HttpSink>(registry, sink_config),
                std::chrono::milliseconds(500)));
            break;
        }
        case SinkType::MariadbInstant: {
            sinks.push_back(std::make_unique<SinkRunner>(
                std::make_unique<MariadbInstantSink>(registry, sink_config),
                std::chrono::milliseconds(500)));
        }
        }
    }

    // TODO: Perform transformations

    while (!g_stop) {
        std::deque<Batch> batches =
            source_queue.PopAll(std::chrono::milliseconds(500));

        for (Batch &batch : batches) {
            for (std::unique_ptr<SinkRunner> &sink : sinks) {
                sink->queue.Push(batch);
            }
        }
    }

    return 0;
}
