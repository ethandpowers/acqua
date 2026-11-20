#include "SourceRunner.h"
#include <iostream>
#include <stop_token>

static void SleepFor(std::stop_token stop, std::chrono::milliseconds duration) {
    std::mutex m;
    std::condition_variable_any cv;
    std::unique_lock lock(m);
    cv.wait_for(lock, stop, duration, [] { return false; });
}

SourceRunner::SourceRunner(std::unique_ptr<Source> source,
                           MeasurementQueue &queue,
                           std::chrono::milliseconds interval)
    : source_(std::move(source)), queue_(queue), interval_(interval),
      thread_([this](std::stop_token stop) { Run(stop); }) {}

void SourceRunner::Run(std::stop_token stop) {
    while (!stop.stop_requested()) {
        try {
            queue_.Push(source_->Poll());
        } catch (std::exception &e) {
            std::cerr << e.what() << "\n";
        } catch (...) {
            std::cerr << "Unknown error\n";
        }
        SleepFor(stop, interval_);
    }
}
