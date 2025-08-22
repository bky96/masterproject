#include "databasehandler.hpp"

DatabaseHandler::DatabaseHandler() : m_connected(false), id(0)
{
}

DatabaseHandler::~DatabaseHandler() {
    std::cout << "DatabaseHandler destroyed!" << std::endl;
    disconnect();
}

bool DatabaseHandler::connect() {
    try
    {
        dataBase = new pqxx::connection{
            "user=admin "
            "password=admin "
            "host=localhost "
            "port=5432 "
            "dbname=test_db"
        };
        m_connected = dataBase->is_open();
        std::cout << std::boolalpha << "Connected to database: " << m_connected << std::endl;
        return m_connected;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        return false;
    }
}

void DatabaseHandler::disconnect() {
    if (m_connected) {
        std::cout << "Disconnected from database!" << std::endl;
        m_connected = false;
    }
}

bool DatabaseHandler::isConnected() const {
    return m_connected;
}

void DatabaseHandler::executeQueryCommand(const std::string& queryMessage) {
    if (m_connected) {
        try
        {
            pqxx::work worker(*dataBase);
            worker.exec(queryMessage.c_str());
        }
        catch (std::exception& e)
        {
            std::cerr << "Error executing query: " << e.what() << std::endl;
        }
    } else {
        std::cerr << "Establish a connection to the database first." << std::endl;
    }
}

void DatabaseHandler::printTable(const std::string& tableName) {
    if (m_connected) 
    {
        try
        {
            pqxx::work worker(*dataBase);
            pqxx::result result = worker.exec("SELECT * FROM " + tableName);
            for(auto const &row: result)
            {
                for(auto const &field: row) std::cout << field.c_str() << '\t';
                std::cout << std::endl;
            }
        }
        catch (std::exception& e)
        {
            std::cerr << "Error while printing table: " << e.what() << std::endl;
        }
    } else {
        std::cerr << "Establish a connection to the database first." << std::endl;
    }
}