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

enum class SinkType { Http };

struct SinkConfig {
    SinkType type;
    std::string name;
    // TODO: Different sinks may have different options, so it might be better
    // to separate these out into their own structs for the various sink types
    int port = -1;
};

struct AcquaConfig {
    std::vector<SourceConfig> sources;
    // TODO: transformations
    std::vector<SinkConfig> sinks;
};

AcquaConfig GetAcquaConfig();

#endif // !H_ACQUA_CONFIG
