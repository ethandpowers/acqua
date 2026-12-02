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

enum class SinkType { Http, MariadbInstant };

struct SinkConfig {
    SinkType type;
    std::string name;
    // TODO: Different sinks may have different options, so it might be better
    // to separate these out into their own structs for the various sink types
    std::string host;
    int port = -1;
    std::string user;
    std::string password;
    std::string db;
    std::string table;
    std::string engine;
};

struct AcquaConfig {
    std::vector<SourceConfig> sources;
    // TODO: transformations
    std::vector<SinkConfig> sinks;
};

AcquaConfig GetAcquaConfig();

#endif // !H_ACQUA_CONFIG
