#ifndef H_MEASUREMENT
#define H_MEASUREMENT

#include <chrono>
#include <cstdint>
#include <string>
#include <variant>
#include <vector>

using FieldId = std::uint32_t;

enum class FieldType { String, Int64, Uint64, Double, Bool };

struct FieldMetadata {
    std::string name;
    FieldType type;
};

class FieldRegistry {
  public:
    FieldId Register(FieldMetadata meta);
    const FieldMetadata &Get(FieldId id);

  private:
    std::vector<FieldMetadata> fields_;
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

#endif // !H_MEASUREMENT
