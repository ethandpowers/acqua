
#ifndef H_MODBUS_SOURCE
#define H_MODBUS_SOURCE

#include "DeviceMap.h"
#include "Measurement.h"
#include "Source.h"
#include <memory>
#include <modbus/modbus-tcp.h>
#include <modbus/modbus.h>
#include <vector>

struct ModbusContextDeleter {
    void operator()(modbus_t *ctx) const {
        modbus_close(ctx);
        modbus_free(ctx);
    }
};

class ModbusSource : public Source {
  public:
    ModbusSource(std::string name, DeviceMap map,
                 FieldRegistry &field_registry);

    std::vector<Measurement> Poll() override;

  private:
    DeviceMap map_;
    std::unique_ptr<modbus_t, ModbusContextDeleter> ctx_;
    std::vector<FieldId> ids_;
    bool is_connected_ = false;

    void Connect();

    FieldValue DecodeRegisters(const std::uint16_t *r, int count,
                               WireType type);
};

#endif // !H_MODBUS_SOURCE
