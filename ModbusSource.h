
#ifndef H_MODBUS_SOURCE
#define H_MODBUS_SOURCE

#include "DeviceMap.h"
#include "Measurement.h"
#include "Source.h"
#include <modbus/modbus-tcp.h>
#include <modbus/modbus.h>
#include <vector>

class ModbusSource : public Source {
  public:
    ModbusSource(DeviceMap map, FieldRegistry &field_registry);
    ~ModbusSource();

    std::vector<Measurement> Poll() override;

  private:
    DeviceMap map_;
    modbus_t *ctx_;
    std::vector<FieldMetadata> meta_;
    std::vector<FieldId> ids_;

    FieldValue DecodeRegisters(const std::uint16_t *r, int count,
                               WireType type);
};

#endif // !H_MODBUS_SOURCE
