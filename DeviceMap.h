#ifndef H_DEVICE_MAP
#define H_DEVICE_MAP

#include "Measurement.h"
#include <cstdint>
#include <optional>
#include <string>
#include <variant>
#include <vector>

enum class WireType {
    String,
    Int16,
    Int32,
    Uint16,
    Uint32,
    Float,
    Double,
    Bool,
};

using WireValue =
    std::variant<std::string, std::int16_t, std::int32_t, std::uint16_t,
                 std::uint32_t, float, double, bool>;

struct ModbusOpts {
    int reg_start;
    int reg_end; // Even though this field is optional from the user's
                 // perspective, it will be inferred here
};

struct BacnetOpts {
    int instance;
};

struct DeviceField {
    std::string field;
    WireType type;
    WireValue value;
    std::optional<ModbusOpts> modbus;
    std::optional<BacnetOpts> bacnet;

    std::string ToString();
};

struct DeviceMap {
    std::string name;
    std::string host;
    std::string service;
    std::optional<uint8_t> modbus_device_id;
    std::optional<int32_t> bacnet_device_id;
    std::vector<DeviceField> fields;

    void Print();
};

DeviceMap ParseDeviceMap(std::string path);

bool IsValidReg(int reg);
int WireTypeBytes(WireType type);
std::string WireTypeToString(WireType type);
std::string WireValueToString(WireValue value);
FieldType ToFieldType(WireType wire_type);

#endif // !H_DEVICE_MAP
