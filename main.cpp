
#include "AcquaConfig.h"
#include "DeviceMap.h"
#include "Measurement.h"
#include "ModbusSource.h"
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

    FieldRegistry field_registry;
    std::vector<std::unique_ptr<Source>> sources;

    for (SourceConfig &source_config : config.sources) {
        switch (source_config.type) {
        case SourceType::Modbus: {
            DeviceMap map = ParseDeviceMap(source_config.config_file);

            sources.push_back(std::make_unique<ModbusSource>(
                source_config.name, std::move(map), field_registry));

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
                std::string field_name = field_registry.Get(m.id).name;
                std::cout << field_name << ": " << FieldValueToString(m.value)
                          << "\n";
            }
            sleep(1);
        }
    }

    return 0;
}
