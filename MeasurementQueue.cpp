#include "MeasurementQueue.h"
#include <cstdint>
#include <mutex>

MeasurementQueue::MeasurementQueue(std::size_t max_batches)
    : max_batches_(max_batches) {}

void MeasurementQueue::Push(Batch batch) {
    if (batch.empty())
        return;
    {
        std::lock_guard lock(mutex_);
        if (batches_.size() >= max_batches_) {
            batches_.pop_front();
            drop_count_++;
        }
        batches_.push_back(std::move(batch));
    }
    cond_.notify_one();
}

std::deque<Batch> MeasurementQueue::PopAll(std::chrono::milliseconds timeout) {
    std::unique_lock lock(mutex_);
    cond_.wait_for(lock, timeout, [&] { return !batches_.empty(); });

    std::deque<Batch> out;
    batches_.swap(out);
    return out;
}

std::uint64_t MeasurementQueue::DropCount() {
    std::lock_guard lock(mutex_);
    return drop_count_;
}
