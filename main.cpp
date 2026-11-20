
#include "AcquaConfig.h"
#include "DeviceMap.h"
#include "Measurement.h"
#include "ModbusSource.h"
#include "Registry.h"
#include "Source.h"
#include <exception>
#include <iostream>
#include <memory>
#include <string>
#include <unistd.h>
#include <vector>

int main() {
    AcquaConfig config;
    try {
        config = GetAcquaConfig();
    } catch (std::exception &e) {
        std::cerr << "Failed to parse configuration: " << e.what() << "\n";
        return 1;
    }

    Registry registry;
    std::vector<std::unique_ptr<Source>> sources;

    for (SourceConfig &source_config : config.sources) {
        SourceId id = registry.RegisterSource(source_config);

        switch (source_config.type) {
        case SourceType::Modbus: {
            DeviceMap map = ParseDeviceMap(source_config.config_file);

            sources.push_back(
                std::make_unique<ModbusSource>(id, std::move(map), registry));

            break;
        }
        }
    }

    while (true) {
        for (std::unique_ptr<Source> &source : sources) {
            std::vector<Measurement> measurements = {};

            try {
                measurements = source->Poll();
            } catch (std::exception &e) {
                std::cerr << e.what() << "\n";
                sleep(5);
            }

            for (Measurement &m : measurements) {
                std::string field_name = registry.GetField(m.id).name;
                std::cout << field_name << ": " << FieldValueToString(m.value)
                          << "\n";
            }
            sleep(1);
        }
    }

    return 0;
}
