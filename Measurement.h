#ifndef H_MEASUREMENT
#define H_MEASUREMENT

#include <chrono>
#include <cstdint>
#include <string>
#include <variant>

using SourceId = std::uint32_t;

// More source types coming soon!
enum class SourceType { Modbus };

struct SourceMetadata {
    std::string name;
    SourceType type;
};

using FieldId = std::uint32_t;

enum class FieldType { String, Int64, Uint64, Double, Bool };

struct FieldMetadata {
    SourceId source_id;
    std::string name;
    FieldType type;
};

// Using larger fields here.  I can promote smaller types when ingesting
using FieldValue =
    std::variant<std::string, std::int64_t, std::uint64_t, double, bool>;

struct Measurement {
    FieldId id;
    std::chrono::system_clock::time_point timestamp;
    FieldValue value;
};

std::string FieldValueToString(FieldValue value);
std::string FieldTypeToString(FieldType type);

#endif // !H_MEASUREMENT
