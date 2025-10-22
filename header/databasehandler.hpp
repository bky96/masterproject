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
    DatabaseHandler(): dB_connected(false), id(0) {};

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
     * @param tableName The name of the table
     * @param id The id of the material
     * @param amount The amount to add
     */
    void addAmountToMaterial(const std::string& tableName, int32_t id, int amount);

    /**
     * @brief Removes a specified amount from the material with the given ID
     * @param tableName The name of the table
     * @param id The id of the material
     * @param amount The amount to remove
     * @todo CURRENTLY IMPLEMENTING
     */
    void removeAmountFromMaterial(const std::string& tableName, int32_t id, int amount);

private:
	int32_t id;
    pqxx::connection* dataBase;
    bool dB_connected;

    /**
     * @brief Prints element in a table like structure
     * @param t The element to print
     */
    template<typename T> void printTableElement(T t) {
        std::cout << std::left << std::setw(nameWidth) << ' ' << t << "\t";
    }
};

#endif // DATABASE_HANDLER_HPP


/*
CREATE TABLE IF NOT EXISTS materials (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    type VARCHAR(50) NOT NULL,
    description TEXT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE IF NOT EXISTS stock_movements (
    id SERIAL PRIMARY KEY,
    material_id INT NOT NULL REFERENCES materials(id),
    change_amount NUMERIC(10,2) NOT NULL,   -- + = Zugang, - = Abgang
    user_id INT,                            -- optional: wer hat gebucht
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE IF NOT EXISTS users (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL
);

INSERT INTO materials (name, type, description, stock_amount)
VALUES 
    ('Bipolarplatten', 'Komponente', 'Graphit- oder Metallplatten für Brennstoffzellen, leiten Strom und verteilen Gase.', 50),
    ('Monopolarplatten', 'Komponente', 'Einseitige Platten, z. B. für spezielle elektrochemische Anwendungen.', 50),
    ('Brennstoffzellen', 'System', 'Elektrochemische Zellen, die Wasserstoff und Sauerstoff in elektrische Energie umwandeln.', 10);

INSERT INTO users (name, email) VALUES
('Alice', 'alice@example.com'),
('Bob', 'bob@example.com'),
('Charlie', 'charlie@example.com');
*/