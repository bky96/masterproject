#ifndef DATABASE_HANDLER_HPP
#define DATABASE_HANDLER_HPP

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <iomanip>
#include "pqxx/pqxx"

#define dbURI "user=admin password=admin host=localhost port=5432 dbname=test_db"
#define nameWidth 5

/**
 * @brief A class that handles all the database operations
 */
class DatabaseHandler {
public:
    /**
     * @brief Constructs a DatabaseHandler object
     */
    DatabaseHandler() {
        this->m_connected = false;
        this->id = 0;
    };

    /**
     * @brief Destroys the DatabaseHandler object
     */
    ~DatabaseHandler() {
        std::cout << "DatabaseHandler destroyed!" << std::endl;
        disconnect();
    };

    /**
     * @brief Establishes a connection to the PostgreSQL database
     * @return true if connected sucessfully, false if not
     */
    bool connect();

    /**
     * @brief Disconnects from the PostgreSQL database
     */
    void disconnect();

    /**
     * @brief Checks if the connection to the PostgreSQL database is active
     * @return true if connected, false if not
     */
    bool isConnected();

    /**
     * @brief Prints the table and its contents
     * @param tableName The name of the table to print
     * @param columns The columns to print (if empty, all columns are printed)
     */
    void printTable(const std::string& tableName, std::vector<std::string> columns);

    /**
     * @brief Executes a SQL query command
     * @param queryMessage The SQL query to execute
     */
    void executeQueryCommand(const std::string& queryMessage);

    /**
     * @brief Adds a specified amount to the material with the given ID
     * @param id The id of the material
     * @param amount The amount to add
     * @todo CURRENTLY IMPLEMENTING
     */
    void addAmountToMaterial(int32_t id, int amount);

    /**
     * @brief Removes a specified amount from the material with the given ID
     * @param id The id of the material
     * @param amount The amount to remove
     * @todo CURRENTLY IMPLEMENTING
     */
    void removeAmountFromMaterial(int32_t id, int amount);

private:
	int32_t id;
    std::string m_dbURI;
    pqxx::connection* dataBase;
    bool m_connected;

    /**
     * @brief Prints element in a table like structure
     * @param t The element to print
     */
    template<typename T> void printTableElement(T t) {
        std::cout << std::left << std::setw(nameWidth) << ' ' << t << "\t";
    }
};

#endif // DATABASE_HANDLER_HPP