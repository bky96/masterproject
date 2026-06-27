#ifndef DATABASEHANDLER_HPP
#define DATABASEHANDLER_HPP

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>
#include <sstream>

#include "pqxx/pqxx"
#include "inventorymanager.hpp"

#include <QObject>
#include <QList>


#define FILEPATH "../ressources/databaseTable.csv"
#define dbURI "user=admin password=admin host=localhost port=5432 dbname=warehouse"
#define nameWidth 5

/**
 * @brief A class that handles all the database operations
 */
class DatabaseHandler: public QObject {
    Q_OBJECT

private:
	int32_t id;
    pqxx::connection* dataBase;
    bool dB_connected;
    std::vector<float> historyData;
    /**
     * @brief Prints element in a table like structure
     * @param t The element to print
     */
    template<typename T> QString printTableElement(T t) {
        return QString(t.c_str());
    }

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
    void printTable(const std::string& tableName, std::vector<std::string> columns = {});

    /**
     * @brief Writes the contents of a table to a CSV file
     * @param tableName Name of the table
     * @param columns The columns to write (if empty, all columns are written)
     */
    void writeToCSV(const std::string& tableName, std::vector<std::string> columns = {});

    
    void addMaterialToList(const std::string& tableName, std::vector<std::string> columns = {});

    // INPUT DATA FOR PREDICTION MODELL
    int getLagData(int shiftAmount);

    /**
     * @brief Executes a SQL query command
     * @param queryMessage The SQL query to execute
     */
    void executeQueryCommand(const std::string& queryMessage);

    /**
     * @brief Updates the stock amount for the material with the given ID
     * @param tableName The name of the table
     * @param materialID The id of the material
     * @param amount The amount to update
     * @param userID The id of the user performing the operation
     */
    void updateStockAmount(const std::string& tableName, int32_t materialID, int amount);

    void addStockMovement(const std::string& tablename, int32_t materialID, int amount, int32_t userID);

    template<typename T>
    std::vector<T> getDataFromTable(const std::string& tableName, const std::string& column) {
        if (dB_connected) {
            std::vector<T> data;
            try
            {
                pqxx::work worker(*dataBase);
                pqxx::result result;
                std::string query = "SELECT " + column + " FROM " + tableName;
                result = worker.exec(query.c_str());
                worker.commit();
                for(auto const &row: result) {
                    data.push_back(row[column].as<T>());
                }
            }
            catch(const std::exception& e)
            {
                std::cerr << e.what() << '\n';
            }
            return data;
        }
        return std::vector<T>();
    }

public slots:


signals:
    void statusMessage(QString);
};

#endif // DATABASE_HANDLER_HPP