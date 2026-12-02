
#include "MariadbInstantSink.h"
#include "Measurement.h"
#include "MeasurementQueue.h"
#include "Registry.h"
#include <conncpp/Connection.hpp>
#include <exception>
#include <format>
#include <iostream>
#include <stdexcept>
#include <string>

static std::string BuildJDBCString(const SinkConfig &config) {
    std::string str = "jdbc:mariadb://";

    if (!config.host.empty()) {
        str += config.host;
    } else {
        str += default_host;
    }

    if (config.port != -1) {
        str += ":" + std::to_string(config.port);
    }

    str += "/";

    if (!config.db.empty()) {
        str += config.db + "?";
    }

    return str;
}

MariadbInstantSink::MariadbInstantSink(const Registry &registry,
                                       const SinkConfig &config)
    : registry_(registry), config_(config) {
    if (config_.table.empty()) {
        throw std::runtime_error("'table' is required for mariadb sink");
    }
    if (config.engine.empty()) {
        throw std::runtime_error("'engine' is required for mariadb sink");
    }
}

void MariadbInstantSink::Process(const Batch &batch) {
    EnsureConnected();
    if (!conn_)
        return;

    try {
        EnsureTableExists();
        EnsurePreparedInsert();

        for (const Measurement &m : batch) {
            FieldMetadata field = registry_.GetField(m.id);
            SourceMetadata source = registry_.GetSource(field.source_id);

            insert_stmt_->setString(1, source.name);
            insert_stmt_->setString(2, field.name);
            insert_stmt_->setString(3, FieldTypeToString(field.type));
            insert_stmt_->setString(4, FieldValueToString(m.value));
            insert_stmt_->setDateTime(5, std::format("{:%F %T}", m.timestamp));
            insert_stmt_->addBatch();
        }

        insert_stmt_->executeBatch();
    } catch (std::exception &e) {
        std::cerr << "Error: " << e.what() << "\n";

        if (!conn_->isValid()) {
            conn_.reset();
            insert_stmt_.reset();
        }

        // We should re-check to make sure the table exists
        table_exists_ = false;
    }
}

void MariadbInstantSink::EnsureConnected() {
    if (conn_)
        return;

    try {
        sql::SQLString url(BuildJDBCString(config_));
        sql::Properties properties({{"rewriteBatchedStatements", "true"}});

        if (!config_.user.empty()) {
            properties.insert("user", config_.user);
        }

        if (!config_.password.empty()) {
            properties.insert("password", config_.password);
        }

        conn_.reset(sql::DriverManager::getConnection(url, properties));
        return;
    } catch (std::exception &e) {
        std::cerr << "Failed to connect: " << e.what() << "\n";
    } catch (...) {
        std::cerr << "Invalid database connection\n";
    }
    conn_.reset();
}

void MariadbInstantSink::EnsureTableExists() {
    if (table_exists_)
        return;

    std::string query = std::format("\
CREATE TABLE IF NOT EXISTS {} (\
    source VARCHAR(255) NOT NULL,\
    field VARCHAR(255) NOT NULL,\
    field_type VARCHAR(16) NOT NULL,\
    value VARCHAR(255) NOT NULL,\
    timestamp TIMESTAMP(6) NOT NULL,\
    PRIMARY KEY (source, field)\
) ENGINE={}",
                                    config_.table, config_.engine);

    std::unique_ptr<sql::Statement> stmt(conn_->createStatement());
    stmt->execute(query);

    table_exists_ = true;
}

void MariadbInstantSink::EnsurePreparedInsert() {
    if (insert_stmt_)
        return;

    std::string query = std::format("\
INSERT INTO {} (source, field, field_type, value, timestamp) VALUES (?, ?, ?, ?, ?) ON DUPLICATE KEY UPDATE value = VALUES(value), timestamp = VALUES(timestamp)",
                                    config_.table);

    insert_stmt_.reset(conn_->prepareStatement(query));
}
