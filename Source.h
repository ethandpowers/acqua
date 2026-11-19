#ifndef H_SOURCE
#define H_SOURCE

#include "Measurement.h"
#include <vector>

class Source {
  public:
    virtual ~Source() = default;
    virtual std::vector<Measurement> Poll() = 0;
};

#endif // !H_SOURCE
