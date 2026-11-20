#ifndef H_HTTP_SINK
#define H_HTTP_SINK

#include "AcquaConfig.h"
#include "MeasurementQueue.h"
#include "Registry.h"
#include "Sink.h"
#include <httplib.h>
#include <mutex>
#include <stop_token>
#include <thread>
#include <unordered_map>

class HttpSink : public Sink {
  public:
    HttpSink(const Registry &registry, const SinkConfig &config);
    void Process(const Batch &batch) override;

  private:
    void Listen(std::stop_token stop);

    const Registry &registry_;
    const SinkConfig config_;
    std::unordered_map<FieldId, Measurement> current_measurements_;
    httplib::Server svr_;
    std::mutex mutex_;
    std::jthread thread_;
};

#endif // !H_HTTP_SINK
