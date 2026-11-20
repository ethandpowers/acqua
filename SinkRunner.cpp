#include "SinkRunner.h"
#include "MeasurementQueue.h"
#include <iostream>

SinkRunner::SinkRunner(std::unique_ptr<Sink> sink,
                       std::chrono::milliseconds interval)
    : sink_(std::move(sink)), interval_(interval),
      thread_([this](std::stop_token stop) { Run(stop); }) {}

void SinkRunner::Run(std::stop_token stop) {
    while (!stop.stop_requested()) {
        try {
            std::deque<Batch> batches = queue.PopAll(interval_);
            for (Batch &batch : batches) {
                sink_->Process(batch);
            }
        } catch (std::exception &e) {
            std::cerr << e.what() << "\n";
        } catch (...) {
            std::cerr << "Unknown error\n";
        }
    }
}
