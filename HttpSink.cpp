#include "HttpSink.h"
#include "AcquaConfig.h"
#include "Measurement.h"
#include "MeasurementQueue.h"
#include <httplib.h>
#include <mutex>
#include <stdexcept>
#include <stop_token>

HttpSink::HttpSink(const Registry &registry, const SinkConfig &config)
    : registry_(registry), config_(config) {
    svr_.Get("/", [](const httplib::Request &, httplib::Response &res) {
        res.set_content("Hello world!", "text/plain");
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
