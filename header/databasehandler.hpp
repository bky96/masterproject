#ifndef DATABASE_HANDLER_HPP
#define DATABASE_HANDLER_HPP

#include <iostream>
#include <stdexcept>
#include <string>
#include "pqxx/pqxx"

class DatabaseHandler {
public:
    DatabaseHandler();
    ~DatabaseHandler();

    bool connect();
    void disconnect();
    bool isConnected() const;
    void printTable(const std::string& tableName);
    void executeQueryCommand(const std::string& queryMessage);
    // NEEDS TO BE IMPLEMENTED
    void addAmountToMaterial(int32_t id, int amount);
    void removeAmountToMaterial(int32_t id, int amount);

private:
	int32_t id;
    std::string m_dbURI;
    pqxx::connection* dataBase;
    bool m_connected;
};

#endif // DATABASE_HANDLER_HPP