#include "Registry.h"
#include "AcquaConfig.h"
#include "Measurement.h"

SourceId Registry::RegisterSource(SourceConfig source) {
    sources_.push_back(
        SourceMetadata{.name = source.name, .type = source.type});
    return sources_.size() - 1;
}

FieldId Registry::RegisterField(FieldMetadata meta) {
    fields_.push_back(meta);
    return fields_.size() - 1;
}

const SourceMetadata &Registry::GetSource(SourceId id) const {
    return sources_.at(id);
}

const FieldMetadata &Registry::GetField(FieldId id) const {
    return fields_.at(id);
}
