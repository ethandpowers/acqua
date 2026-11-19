
#include "DeviceMap.h"
#include "Measurement.h"
#include "ModbusSource.h"
#include <iostream>
#include <string>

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

    std::vector<Measurement> measurements = source.Poll();

    for (Measurement &m : measurements) {
        std::cout << field_registry.Get(m.id).name << ": "
                  << FieldValueToString(m.value) << "\n";
    }
    return 0;
}
