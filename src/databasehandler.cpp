#include "databasehandler.hpp"

bool DatabaseHandler::connect() {
    try {
        dataBase = new pqxx::connection{dbURI};
        dB_connected = dataBase->is_open();
        std::cout << std::boolalpha << "Connected to database: " << dB_connected << std::endl;
        return dB_connected;
    }
    catch(const std::exception& e) {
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
        try {
            pqxx::work worker(*dataBase);
            worker.exec(queryMessage.c_str());
            worker.commit();
        }
        catch (std::exception& e) {
            std::cerr << "Error executing query: " << e.what() << std::endl;
        }
    } else {
        std::cerr << "Establish a connection to the database first." << std::endl;
    }
}

void DatabaseHandler::printTable(const std::string& tableName, std::vector<std::string> columns) {
    if (dB_connected) {
        try {
            QString message = "\n ";
            pqxx::work worker(*dataBase);
            if(columns.empty()) {
                pqxx::result result = worker.exec("SELECT * FROM " + tableName);
                worker.commit();
                for(auto const &row: result) {
                    for(auto const &field: row) {
                        message += printTableElement(field);
                        message += "\t ";
                    }
                    message += "\n";
                }
                emit statusMessage(message);
            } else {
                pqxx::result result = worker.exec( "SELECT " 
                    + std::accumulate(std::next(columns.begin()), columns.end(), columns.front(),
                    [](std::string a, std::string b) { return a + ", " + b; }) 
                    + " FROM " 
                    + tableName);
                worker.commit();
                for(auto const &row: result){
                    for(auto const &field: row) {
                        message += printTableElement(field);
                        message += "\t ";
                    }
                    message += "\n";
                }
                emit statusMessage(message);         
            }
        }
        catch (std::exception& e) {
            std::cerr << "Error while printing table: " << e.what() << std::endl;
        }
    } else {
        std::cerr << "Establish a connection to the database first." << std::endl;
    }
}

void DatabaseHandler::writeToCSV(const std::string& tableName, std::vector<std::string> columns) {
    if (dB_connected) {
        try {
            pqxx::work worker(*dataBase);
            std::ofstream outFile(FILEPATH);
            if(!outFile.is_open()) {
                std::cerr << "Failed to open file: " << FILEPATH << std::endl;
                return;
            }

            if(columns.empty()) {
                //Prints all columns 
                pqxx::result result = worker.exec("SELECT column_name FROM information_schema.columns WHERE table_name = '" + tableName + "'");
                for(auto const &row: result) {
                    for(auto const &field: row) {
                        outFile << field.c_str() << ";";
                    }
                }
                outFile << "\n";
                result =  worker.exec("SELECT * FROM " + tableName);
                worker.commit();
                for(auto const &row: result) {
                    for (auto const &field: row) {
                        outFile << field.c_str() << "; ";
                    }
                    outFile << "\n";
                }
            } else {
                //Prints specified columns
                for (auto it: columns) {
                    outFile << it << "; ";
                }

                outFile << "\n";
                pqxx::result result = worker.exec( "SELECT " 
                    + std::accumulate(std::next(columns.begin()), columns.end(), columns.front(),
                    [](std::string a, std::string b) { return a + ", " + b; }) 
                    + " FROM " 
                    + tableName);
                worker.commit();
                for(auto const &row:result) {
                    for (auto const &field: row) {
                        outFile << field.c_str() << "; ";
                    }
                    outFile << "\n";
                }
            }
        }
        catch(const std::exception& e) {
            std::cerr << e.what() << '\n';
        }
        
    } else {
        emit statusMessage("Establish a connection to the database first.");
    }
}

void DatabaseHandler::updateStockAmount(const std::string& tableName, int32_t materialID, int amount, int32_t userID) {
    if(dB_connected) {
        try {
            int currentStock = 0;
            pqxx::work worker(*dataBase);
            pqxx::result result = worker.exec(
                "SELECT stock_amount FROM materials WHERE id = " + std::to_string(materialID) + ";"
            );
            worker.commit();
            for(auto const &row: result) {
                currentStock = row["stock_amount"].as<int>();
            }
            int newStock = currentStock + amount;

            executeQueryCommand(
                "INSERT INTO " + tableName + "( material_id, demand, user_id)" +
                "VALUES ("+ std::to_string(materialID) + ", " + std::to_string(newStock) + ", " + std::to_string(userID) + ");"
            );
        }
        catch(const std::exception& e) {
            std::cerr << e.what() << '\n';
        }
        
    } else {
        emit statusMessage("Establish a connection to the database first.");
    }
}

void DatabaseHandler::addMaterialToList(const std::string& tableName, std::vector<std::string> columns) {
    if (dB_connected) {
        std::vector<double> amount;
        std::vector<std::string> timestamp;

        try {
            pqxx::work worker(*dataBase);
            pqxx::result result;
            if(columns.empty()) {
                result = worker.exec("SELECT * FROM " + tableName);
            } else {
                result = worker.exec( "SELECT "
                    + std::accumulate(std::next(columns.begin()), columns.end(), columns.front(),
                    [](std::string a, std::string b) { return a + ", " + b; }) 
                    + " FROM " 
                    + tableName);
            }
            worker.commit();
            for(auto const &row: result) {
                amount.push_back(row["change_amount"].as<double>());
                timestamp.push_back(row["created_at"].as<std::string>());
            }
            for(auto it: amount) {
                std::cout << "Amount: " << it << std::endl;
            }
            for(auto it: timestamp) {
                std::cout << "Timestamp: " << it.c_str() << std::endl;
            }
            std::cout << "------------------------" << std::endl;
        }
        catch(const std::exception& e){
            std::cerr << e.what() << '\n';
        }
    } else {
        emit statusMessage("Establish a connection to the database first.");
    }
}

int DatabaseHandler::getLagData(int shiftAmount) {
    int lagDemand;
    if(dB_connected) {
        try{
            std::cout << "Interval Data: " << shiftAmount << " day" << std::endl;
            pqxx::work worker(*dataBase);
            pqxx::result result;
            result = worker.exec("SELECT FLOOR(AVG(demand)) FROM stock_movements WHERE created_at::date = (CURRENT_DATE - INTERVAL '" + std::to_string(shiftAmount) + " day ')");
            worker.commit();
            for(auto const &row: result){
                for(auto const &field : row) {
                    lagDemand = field.as<float>();
                    //std::cout <<"Database data" << lagDemand << std::endl;
                }
            }
            return lagDemand;
        } catch(const std::exception& e){
            std::cerr << e.what() << '\n';
        }
    }
    return 0;
}


float DatabaseHandler::getMeanWeek() {
    std::vector<float> meanWeek;
    if(dB_connected) {
        try{
            pqxx::work worker(*dataBase);
            pqxx::result result;
            result = worker.exec(
                "SELECT AVG(ABS(demand)) OVER (ORDER BY created_at RANGE BETWEEN INTERVAL '6 day' PRECEDING AND CURRENT ROW) AS avg_range FROM stock_movements;"
            );
            worker.commit();
            for(auto const &row: result){
                meanWeek.push_back(row["avg_range"].as<float>());
            }
            //for (auto it : meanWeek) {
            //    std::cout << it << std::endl;
            //}
            return meanWeek.back();
        } catch(const std::exception& e){
            std::cerr << e.what() << '\n';
        }
    }
    return 0.0;
}

float DatabaseHandler::getStdWeek() {
    std::vector<float> stdWeek;
    if(dB_connected) {
        try{
            pqxx::work worker(*dataBase);
            pqxx::result result;
            result = worker.exec(
                "SELECT STDDEV(ABS(demand)) OVER (ORDER BY created_at RANGE BETWEEN INTERVAL '6 day' PRECEDING AND CURRENT ROW) AS std_range FROM stock_movements;"
            );
            worker.commit();
            for(auto const &row: result){
                for(auto const &field: row) {
                    if (!field.is_null()) stdWeek.push_back(field.as<float>());
                }
            }
            //for (auto it : stdWeek) {
            //    std::cout << it << std::endl;
            //}
            return stdWeek.back();   
        } catch(const std::exception& e){
            std::cerr << e.what() << '\n';
        }
    }
    return 0.0;
}