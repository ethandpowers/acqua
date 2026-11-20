#ifndef H_ACQUA_CONFIG
#define H_ACQUA_CONFIG

#include "Measurement.h"
#include <string>
#include <vector>

struct SourceConfig {
    SourceType type;
    std::string name;
    std::string config_file;
};

struct AcquaConfig {
    std::vector<SourceConfig> sources;
    // TODO: transformations
    // TODO: data destinations
};

AcquaConfig GetAcquaConfig();

#endif // !H_ACQUA_CONFIG
