
#include "Measurement.h"

FieldId FieldRegistry::Register(FieldMetadata meta) {
    fields_.push_back(meta);
    return fields_.size() - 1;
};

const FieldMetadata &FieldRegistry::Get(FieldId id) { return fields_.at(id); }

std::string FieldValueToString(FieldValue value) {
    return std::visit(
        [](const auto &arg) -> std::string {
            using T = std::decay_t<decltype(arg)>;
            if constexpr (std::is_same_v<T, std::string>) {
                return arg;
            } else if constexpr (std::is_same_v<T, bool>) {
                return arg ? "true" : "false";
            } else {
                return std::to_string(arg);
            }
        },
        value);
}
