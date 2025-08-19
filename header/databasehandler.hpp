#ifndef DATABASE_HANDLER_HPP
#define DATABASE_HANDLER_HPP

#include <iostream>
#include <string>
#include <postgres.h>
#include "qtl_postgres.hpp"

class DatabaseHandler {
public:
    DatabaseHandler();
    ~DatabaseHandler();

    bool connect();
    void disconnect();
    bool isConnected() const;
    std::string printTable();

private:
	int32_t id;
    qtl::postgres::database db;
    std::string m_dbURI;
    bool m_connected;
};

#endif // DATABASE_HANDLER_HPP