
#include "MariadbInstantSink.h"
#include "Measurement.h"
#include "MeasurementQueue.h"
#include "Registry.h"
#include <chrono>
#include <conncpp/Connection.hpp>
#include <cstdio>
#include <ctime>
#include <exception>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

static std::string ToMariadbDateTime(std::chrono::system_clock::time_point tp) {
    using namespace std::chrono;
    auto secs = floor<seconds>(tp);
    auto micros = duration_cast<microseconds>(tp - secs).count();
    std::time_t tt = system_clock::to_time_t(secs);
    std::tm tm{};
    gmtime_r(&tt, &tm);
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%04d-%02d-%02d %02d:%02d:%02d.%06lld",
                  tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday, tm.tm_hour,
                  tm.tm_min, tm.tm_sec, static_cast<long long>(micros));
    return buf;
}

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
            insert_stmt_->setDateTime(5, ToMariadbDateTime(m.timestamp));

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

        // Timestamps are sent as UTC
        std::unique_ptr<sql::Statement> stmt(conn_->createStatement());
        stmt->execute("SET time_zone = '+00:00'");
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

    std::ostringstream sql;

    sql << "CREATE TABLE IF NOT EXISTS " << config_.table << " ("
        << "source VARCHAR(255) NOT NULL,"
        << "field VARCHAR(255) NOT NULL,"
        << "field_type VARCHAR(16) NOT NULL,"
        << "value VARCHAR(255) NOT NULL,"
        << "timestamp TIMESTAMP(6) NOT NULL,"
        << "PRIMARY KEY (source, field)"
        << ") ENGINE=" << config_.engine;

    std::unique_ptr<sql::Statement> stmt(conn_->createStatement());
    stmt->execute(sql.str());

    table_exists_ = true;
}

void MariadbInstantSink::EnsurePreparedInsert() {
    if (insert_stmt_)
        return;

    std::ostringstream sql;

    sql << "INSERT INTO " << config_.table
        << " (source, field, field_type, value, timestamp) "
        << "VALUES (?, ?, ?, ?, ?) "
        << "ON DUPLICATE KEY UPDATE "
        << "value = VALUES(value), "
        << "timestamp = VALUES(timestamp)";

    insert_stmt_.reset(conn_->prepareStatement(sql.str()));
}
