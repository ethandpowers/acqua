#include "HttpSink.h"
#include "AcquaConfig.h"
#include "Measurement.h"
#include "MeasurementQueue.h"
#include <httplib.h>
#include <mutex>
#include <nlohmann/json.hpp>
#include <ranges>
#include <stdexcept>
#include <stop_token>

using json = nlohmann::json;

HttpSink::HttpSink(const Registry &registry, const SinkConfig &config)
    : registry_(registry), config_(config) {
    svr_.Get("/dump", [this](const httplib::Request &, httplib::Response &res) {
        std::lock_guard lock(mutex_);
        json j;
        for (const Measurement &m : std::views::values(current_measurements_)) {
            FieldMetadata field = registry_.GetField(m.id);
            SourceMetadata source = registry_.GetSource(field.source_id);
            j.push_back({{"sourceName", source.name},
                         {"fieldName", field.name},
                         {"fieldType", FieldTypeToString(field.type)},
                         {"value", FieldValueToString(m.value)}});
        }

        res.set_content(j.dump(4), "text/json");
    });

    bool success = svr_.bind_to_port("0.0.0.0", config_.port);
    if (!success) {
        throw std::runtime_error("Failed to bind on port " +
                                 std::to_string(config_.port));
    }

    thread_ = std::jthread([this](std::stop_token stop) { Listen(stop); });
}

void HttpSink::Process(const Batch &batch) {
    std::lock_guard lock(mutex_);

    for (const Measurement &m : batch) {
        current_measurements_.insert_or_assign(m.id, m);
    }
}

void HttpSink::Listen(std::stop_token stop) {
    std::stop_callback on_stop(stop, [this] { svr_.stop(); });
    svr_.listen_after_bind();
}
