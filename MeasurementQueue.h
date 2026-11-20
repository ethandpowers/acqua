#ifndef H_MEASUREMENT_QUEUE
#define H_MEASUREMENT_QUEUE

#include "Measurement.h"
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <mutex>
#include <vector>

using Batch = std::vector<Measurement>;

class MeasurementQueue {
  public:
    MeasurementQueue(std::size_t max_batches_);
    void Push(Batch batch);
    std::deque<Batch> PopAll(std::chrono::milliseconds timeout);
    std::uint64_t DropCount();

  private:
    mutable std::mutex mutex_;
    std::condition_variable_any cond_;
    std::deque<Batch> batches_;
    std::size_t max_batches_;
    std::uint64_t drop_count_ = 0;
};

#endif // !H_MEASUREMENT_QUEUE
