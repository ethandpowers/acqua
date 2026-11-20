
#include "AcquaConfig.h"
#include "DeviceMap.h"
#include "Measurement.h"
#include "MeasurementQueue.h"
#include "ModbusSource.h"
#include "Registry.h"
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
    MeasurementQueue queue(1024);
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

    // Start source threads
    for (std::unique_ptr<Source> &source : sources) {
        runners.push_back(std::make_unique<SourceRunner>(
            std::move(source), queue, std::chrono::seconds(1)));
    }

    // TODO: Perform transformations

    while (!g_stop) {
        for (Batch &batch : queue.PopAll(std::chrono::milliseconds(500))) {
            for (const Measurement &m : batch) {
                const FieldMetadata &f = registry.GetField(m.id);
                std::cout << registry.GetSource(f.source_id).name << "."
                          << f.name << ": " << FieldValueToString(m.value)
                          << "\n";
            }
        }
    }

    return 0;
}
