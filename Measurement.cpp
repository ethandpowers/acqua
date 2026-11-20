
#include "Measurement.h"
#include <stdexcept>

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

std::string FieldTypeToString(FieldType type) {
    switch (type) {
    case FieldType::String:
        return "string";
    case FieldType::Int64:
        return "int64";
    case FieldType::Uint64:
        return "uint64";
    case FieldType::Double:
        return "double";
    case FieldType::Bool:
        return "bool";
    }

    throw std::logic_error("Unhandled FieldType");
}
