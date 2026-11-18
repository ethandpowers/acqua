#ifndef H_MEASUREMENT
#define H_MEASUREMENT

#include <chrono>
#include <cstdint>
#include <string>
#include <variant>

// Using larger fields here.  I can promote smaller types when ingesting
using FieldValue =
    std::variant<std::string, std::int64_t, std::uint64_t, double, bool>;

struct Measurement {
    // TODO: How do I want to identify different measurements on a source?  I
    // could use an string field name on each measurement, but that's way to
    // much uselsess allocation.  Maybe an integer id?
    std::chrono::system_clock::time_point timestamp;
    FieldValue value;
};

#endif // !H_MEASUREMENT
