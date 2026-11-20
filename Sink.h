#ifndef H_SINK
#define H_SINK

#include "MeasurementQueue.h"

class Sink {
  public:
    virtual ~Sink() = default;
    virtual void Process(const Batch &batch) = 0;
};

#endif // !H_SINK
