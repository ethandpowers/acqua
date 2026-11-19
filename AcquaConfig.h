#ifndef H_ACQUA_CONFIG
#define H_ACQUA_CONFIG

#include <string>
#include <vector>

// More source types coming soon!
enum class SourceType { Modbus };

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
