#include "AcquaConfig.h"
#include <cstddef>
#include <stdexcept>
#include <yaml-cpp/node/node.h>
#include <yaml-cpp/node/parse.h>
#include <yaml-cpp/node/type.h>
#include <yaml-cpp/yaml.h>

AcquaConfig GetAcquaConfig() {
    AcquaConfig config = {};

    // TODO: Support windows config path and tilde expansion
    YAML::Node input = YAML::LoadFile(std::string(std::getenv("HOME")) +
                                      "/.config/acqua/acqua.yaml");

    if (!input || input.IsNull()) {
        throw std::runtime_error("File is empty");
    }

    if (!input["sources"] || !input["sources"].IsSequence()) {
        throw std::runtime_error("At least one source is required");
    }

    for (std::size_t i = 0; i < input["sources"].size(); i++) {
        SourceConfig source_config = {};
        YAML::Node source_node = input["sources"][i];

        // Parse source type
        if (!source_node["type"])
            throw std::runtime_error("Source is missing type");

        std::string type_str = source_node["type"].as<std::string>();

        if (type_str == "modbus") {
            source_config.type = SourceType::Modbus;
        } else {
            throw std::runtime_error(std::string("Unsupported source type: ") +
                                     type_str);
        }

        // Parse source name
        if (!source_node["name"])
            throw std::runtime_error("Source is missing name");

        source_config.name = source_node["name"].as<std::string>();

        // Parse source config
        if (!source_node["config_file"])
            throw std::runtime_error("Source is missing config");

        source_config.config_file =
            source_node["config_file"].as<std::string>();

        config.sources.push_back(source_config);
    }

    if (!input["sinks"] || !input["sinks"].IsSequence()) {
        throw std::runtime_error("At least one sink is required");
    }

    for (std::size_t i = 0; i < input["sinks"].size(); i++) {
        SinkConfig sink_config = {};
        YAML::Node sink_node = input["sinks"][i];

        // Parse sink type
        if (!sink_node["type"])
            throw std::runtime_error("Sink is missing type");

        std::string type_str = sink_node["type"].as<std::string>();

        if (type_str == "http") {
            sink_config.type = SinkType::Http;
        } else {
            throw std::runtime_error(
                std::string("Unsupported sync type: " + type_str));
        }

        // Parse sink name
        if (!sink_node["name"])
            throw std::runtime_error("Sink is missing name");

        sink_config.name = sink_node["name"].as<std::string>();

        // Parse optional port
        if (sink_node["port"]) {
            sink_config.port = sink_node["port"].as<int>(-1);
        }
        config.sinks.push_back(sink_config);
    }

    return config;
}
