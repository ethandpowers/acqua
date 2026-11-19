
#include "DeviceMap.h"
#include "Measurement.h"
#include "ModbusSource.h"
#include <exception>
#include <iostream>
#include <string>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: acqua <address_map> <field>\n";
        return 1;
    }

    DeviceMap map = ParseDeviceMap(argv[1]);

    // Could be command "list" or a field to query
    if (std::string(argv[2]) == "list") {
        map.Print();
        return 0;
    }

    FieldRegistry field_registry;

    ModbusSource source = ModbusSource(map, field_registry);

    while (true) {
        std::vector<Measurement> measurements = {};

        try {
            measurements = source.Poll();
        } catch (std::exception &e) {
            std::cerr << e.what() << "\n";
            sleep(5);
        }

        for (Measurement &m : measurements) {
            std::string field_name = field_registry.Get(m.id).name;
            if (!field_name.ends_with(argv[2]))
                continue;
            std::cout << field_name << ": " << FieldValueToString(m.value)
                      << "\n";
        }
        sleep(1);
    }

    return 0;
}
