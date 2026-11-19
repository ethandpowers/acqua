#include "ModbusSource.h"
#include "DeviceMap.h"
#include "Measurement.h"
#include <cerrno>
#include <cstddef>
#include <cstring>
#include <modbus-tcp.h>
#include <modbus.h>
#include <stdexcept>
#include <string>

// Modbus exceptions do not require a reconnect
static bool IsModbusException(int err) {
    return err >= EMBXILFUN && err <= EMBXGTAR;
}

ModbusSource::ModbusSource(std::string name, DeviceMap map,
                           FieldRegistry &field_registry)
    : map_(map) {
    for (DeviceField &field : map.fields) {
        if (!field.modbus)
            continue;
        ids_.push_back(field_registry.Register(
            FieldMetadata{.name = name + "." + field.field,
                          .type = ToFieldType(field.type)}));
    }

    ctx_.reset(modbus_new_tcp_pi(map.host.c_str(), map.service.c_str()));
    if (ctx_ == NULL) {
        throw std::runtime_error("Failed to allocate modbus context");
    }
    modbus_set_slave(ctx_.get(), map.modbus_device_id.value_or(1));
};

std::vector<Measurement> ModbusSource::Poll() {
    if (!is_connected_) {
        Connect();
    }

    std::vector<Measurement> measurements = {};

    std::chrono::time_point now = std::chrono::system_clock::now();
    std::uint16_t regs[125];

    for (DeviceField &field : map_.fields) {
        if (!field.modbus)
            continue;

        int count = field.modbus->reg_end - field.modbus->reg_start + 1;
        if (modbus_read_registers(ctx_.get(), field.modbus->reg_start, count,
                                  regs) != count) {
            int err = errno;
            if (!IsModbusException(err))
                is_connected_ = false;
            throw std::runtime_error(std::string("Modbus read failed: ") +
                                     modbus_strerror(err));
        }
        measurements.push_back({ids_[measurements.size()], now,
                                DecodeRegisters(regs, count, field.type)});
    }

    return measurements;
};

void ModbusSource::Connect() {
    modbus_close(ctx_.get()); // no-op if not open
    if (modbus_connect(ctx_.get())) {
        throw std::runtime_error(std::string("Modbus connection failed: ") +
                                 modbus_strerror(errno));
    }
    is_connected_ = true;
}

FieldValue ModbusSource::DecodeRegisters(const std::uint16_t *r, int count,
                                         WireType type) {
    auto u32 = [&](int i) { return (std::uint32_t(r[i]) << 16) | r[i + 1]; };

    switch (type) {
    case WireType::Int16:
        return std::int64_t(std::int16_t(r[0]));
    case WireType::Uint16:
        return std::uint64_t(r[0]);
    case WireType::Int32:
        return std::int64_t(std::int32_t(u32(0)));
    case WireType::Uint32:
        return std::uint64_t(u32(0));
    case WireType::Float: {
        std::uint32_t bits = u32(0);
        float f;
        std::memcpy(&f, &bits, sizeof f);
        return double(f);
    }
    case WireType::Double: {
        std::uint64_t bits = (std::uint64_t(u32(0)) << 32) | u32(2);
        double d;
        std::memcpy(&d, &bits, sizeof d);
        return d;
    }
    case WireType::Bool:
        return r[0] != 0;
    case WireType::String: {
        std::string s;
        for (int i = 0; i < count; i++) {
            s += char(r[i] >> 8);
            s += char(r[i] & 0xFF);
        }
        s.erase(s.find_last_not_of('\0') + 1); // strip zero padding
        return s;
    }
    }
    throw std::logic_error("unhandled WireType");
}
