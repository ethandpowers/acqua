#ifndef H_SINK_RUNNER
#define H_SINK_RUNNER

#include "MeasurementQueue.h"
#include "Sink.h"
#include <thread>

class SinkRunner {
  public:
    SinkRunner(std::unique_ptr<Sink> sink, std::chrono::milliseconds interval);

    SinkRunner(const SinkRunner &) = delete;
    SinkRunner &operator=(const SinkRunner &) = delete;

    MeasurementQueue queue{1024};

  private:
    void Run(std::stop_token stop);

    std::unique_ptr<Sink> sink_;
    std::chrono::milliseconds interval_;
    std::jthread thread_;
};

#endif // !H_SINK_RUNNER
