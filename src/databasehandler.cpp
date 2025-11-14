#include "databasehandler.hpp"

bool DatabaseHandler::connect() {
    try
    {
        dataBase = new pqxx::connection{dbURI};
        dB_connected = dataBase->is_open();
        std::cout << std::boolalpha << "Connected to database: " << dB_connected << std::endl;
        return dB_connected;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        return false;
    }
}

void DatabaseHandler::disconnect() {
    if (dB_connected) {
        std::cout << "Disconnected from database!" << std::endl;
        dB_connected = false;
    }
}

bool DatabaseHandler::isConnected() {
    return dB_connected;
}

void DatabaseHandler::executeQueryCommand(const std::string& queryMessage) {
    if (dB_connected) {
        try
        {
            pqxx::work worker(*dataBase);
            worker.exec(queryMessage.c_str());
            worker.commit();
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
    if (dB_connected) 
    {
        try
        {
            QString message = "\n ";
            pqxx::work worker(*dataBase);
            if(columns.empty())
            {
                pqxx::result result = worker.exec("SELECT * FROM " + tableName);
                for(auto const &row: result)
                {
                    for(auto const &field: row) {
                        message += printTableElement(field);
                        message += "\t ";
                    }
                    message += "\n";
                }
                emit statusMessage(message);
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
                    for(auto const &field: row) {
                        message += printTableElement(field);
                        message += "\t ";
                    }
                    message += "\n";
                }
                emit statusMessage(message);         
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

void DatabaseHandler::writeToCSV(const std::string& tableName, std::vector<std::string> columns) {
    if (dB_connected)
    {
        try
        {
            pqxx::work worker(*dataBase);
            std::ofstream outFile(FILEPATH);
            if(!outFile.is_open()) {
                std::cerr << "Failed to open file: " << FILEPATH << std::endl;
                return;
            }

            if(columns.empty()) {
                pqxx::result result =  worker.exec("SELECT * FROM " + tableName);
                
                for(auto const &row: result) {
                    for (auto const &field: row) {
                        outFile << field.c_str() << "; ";
                    }
                    outFile << "\n";
                }
            } else {
                pqxx::result result = worker.exec( "SELECT " 
                    + std::accumulate(std::next(columns.begin()), columns.end(), columns.front(),
                    [](std::string a, std::string b) { return a + ", " + b; }) 
                    + " FROM " 
                    + tableName);

                for(auto const &row:result) {
                    for (auto const &field: row) {
                        outFile << field.c_str() << "; ";
                    }
                    outFile << "\n";
                }
            }
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }
        
    }
}

void DatabaseHandler::addAmountToMaterial(const std::string& tableName, int32_t materialID, int amount, int32_t userID) {
    /*TODO Implementing*/
    if(dB_connected) {
        try
        {
            executeQueryCommand(
                "INSERT INTO " + tableName + "( material_id, change_amount, user_id)" +
                "VALUES ("+ std::to_string(materialID) + ", " + std::to_string(amount) + ", " + std::to_string(userID) + ");"
            );
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }
        
    } else {
        std::cerr << "Establish a connection to the database first." << std::endl;
    }
}

void DatabaseHandler::removeAmountFromMaterial(const std::string& tableName, int32_t materialID, int amount, int32_t userID) {
    /*TODO Implementing*/
    if(dB_connected) {
        try
        {
            executeQueryCommand(
                "INSERT INTO " + tableName + "( material_id, change_amount, user_id)" +
                "VALUES (" + std::to_string(materialID) + ", -" + std::to_string(amount) + ", " + std::to_string(userID) + ");"
            );
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }
        
    } else {
        std::cerr << "Establish a connection to the database first." << std::endl;
    }
}