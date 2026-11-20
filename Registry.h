#ifndef H_REGISTRY
#define H_REGISTRY

#include "AcquaConfig.h"
#include "Measurement.h"
#include <vector>

class Registry {
  public:
    SourceId RegisterSource(SourceConfig source);
    FieldId RegisterField(FieldMetadata meta);
    const SourceMetadata &GetSource(SourceId id) const;
    const FieldMetadata &GetField(FieldId id) const;

  private:
    std::vector<SourceMetadata> sources_;
    std::vector<FieldMetadata> fields_;
};

#endif // !H_REGISTRY
