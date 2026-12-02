#ifndef H_MARIADB_INSTANT_SINK
#define H_MARIADB_INSTANT_SINK

#include "Registry.h"
#include "Sink.h"
#include <conncpp.hpp>
#include <conncpp/Statement.hpp>
#include <memory>

const std::string default_host = "localhost";

// Stores the current values for each field.  No history.
class MariadbInstantSink : public Sink {
  public:
    MariadbInstantSink(const Registry &registry, const SinkConfig &config);
    void Process(const Batch &batch) override;

  private:
    void EnsureConnected();
    void EnsureTableExists();
    void EnsurePreparedInsert();

    const Registry &registry_;
    const SinkConfig config_;
    std::unique_ptr<sql::Connection> conn_;
    std::unique_ptr<sql::PreparedStatement> insert_stmt_;
    bool table_exists_ = false;
};

#endif // !H_MARIADB_INSTANT_SINK
