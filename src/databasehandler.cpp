#include "databasehandler.hpp"

bool DatabaseHandler::connect() {
    try
    {
        dataBase = new pqxx::connection{ dbURI};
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

bool DatabaseHandler::isConnected() {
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

void DatabaseHandler::printTable(const std::string& tableName, std::vector<std::string> columns) {
    if (m_connected) 
    {
        try
        {
            pqxx::work worker(*dataBase);
            if(columns.empty())
            {
                pqxx::result result = worker.exec("SELECT * FROM " + tableName);
                for(auto const &row: result)
                {
                    for(auto const &field: row) printTableElement(field);
                    std::cout << std::endl;
                }
            } 
            else
            {
                pqxx::result result = worker.exec( "SELECT " 
                    + std::accumulate(std::next(columns.begin()), columns.end(), columns.front(),
                    [](std::string a, std::string b) { return a + ", " + b; }) 
                    + " FROM " 
                    + tableName);
                for(auto const &row: result)
                {
                    for(auto const &field: row) printTableElement(field);
                    std::cout << std::endl;
                }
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

void DatabaseHandler::addAmountToMaterial(int32_t id, int amount) {
    /*TODO Implementing*/
}

void DatabaseHandler::removeAmountFromMaterial(int32_t id, int amount) {
    /*TODO Implementing*/
}