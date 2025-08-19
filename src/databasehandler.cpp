#include "databasehandler.hpp"

DatabaseHandler::DatabaseHandler() : m_connected(false) 
{}

DatabaseHandler::~DatabaseHandler() {
    std::cout << "DatabaseHandler destroyed!" << std::endl;
    disconnect();
}

bool DatabaseHandler::connect() {
    m_connected = db.open("localhost", "admin", "admin", 5432U, "postgres");
    std::cout << std::boolalpha << "Connected to database: " << m_connected << std::endl;
    return m_connected;
}

void DatabaseHandler::disconnect() {
    if (m_connected) {
        std::cout << "Disconnected from database: " << m_dbURI << std::endl;
        m_connected = false;
    }
}

bool DatabaseHandler::isConnected() const {
    return m_connected;
}

std::string DatabaseHandler::printTable() {
    std::string response;
    if (m_connected)
    {
        db.query("select * from materials", 0, id,
		    [](const qtl::indicator<int32_t>& id, const std::string& name, const qtl::postgres::timestamp& create_time, const std::vector<int32_t>& v, const std::tuple<int, int>& pt) {
			printf("ID=\"%d\", Name=\"%s\"\n",
				id.data, name.data());
		});
        response = "Table printed successfully.";
    }
    else 
        response = "Establish a connection to the database first.";

    return response;
}