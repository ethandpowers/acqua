#ifndef H_SOURCE_RUNNER
#define H_SOURCE_RUNNER

#include "MeasurementQueue.h"
#include "Source.h"
#include <chrono>
#include <memory>
#include <stop_token>
#include <thread>

class SourceRunner {
  public:
    SourceRunner(std::unique_ptr<Source> source, MeasurementQueue &queue,
                 std::chrono::milliseconds interval);

    SourceRunner(const SourceRunner &) = delete;
    SourceRunner &operator=(const SourceRunner &) = delete;

  private:
    void Run(std::stop_token stop);

    std::unique_ptr<Source> source_;
    MeasurementQueue &queue_;
    std::chrono::milliseconds interval_;
    std::jthread thread_;
};

#endif // !H_SOURCE_RUNNER
