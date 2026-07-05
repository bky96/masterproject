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

#include <QObject>
#include <QList>


#define FILEPATH "../ressources/databaseTable.csv"
#define dbURI "user=admin password=admin host=localhost port=5432 dbname=warehouse"
#define nameWidth 5

/**
 * @brief Klasse für die Datenbankverwaltung
 */
class DatabaseHandler: public QObject {
    Q_OBJECT

private:
	int32_t id;
    //Datenbank Variable
    pqxx::connection* dataBase;
    bool dB_connected;
    
    /**
     * @brief Ausgeben der Elemente
     * @param t Das Element was ausgegeben werden soll
     */
    template<typename T> QString printTableElement(T t) {
        return QString(t.c_str());
    }

public:
    /**
     * @brief Konstruktor
     */
    DatabaseHandler(): dB_connected(false), id(0) {};

    /**
     * @brief Destruktor
     */
    ~DatabaseHandler() {
        std::cout << "DatabaseHandler destroyed!" << std::endl;
        disconnect();
    };

    /**
     * @brief Verbindung zur Datenbank aufbauen
     * @return true Erfolgreich verbunden, false Nicht Erfolgreich
     */
    bool connect();

    /**
     * @brief Verbindung zur Datenbank trennen
     */
    void disconnect();

    /**
     * @brief Ueberpruefe ob die Verbindung besteht
     * @return true verbunden, false getrennt
     */
    bool isConnected();

    /**
     * @brief Tabelle und Daten ausgeben
     * @param tableName Tabellenname ausgeben
     * @param columns Spalten die ausgegeben werden sollen
     */
    void printTable(const std::string& tableName, std::vector<std::string> columns = {});

    /**
     * @brief 
     */
    void addMaterialToList(const std::string& tableName, std::vector<std::string> columns = {});

    /**
     * @brief Schnappt sich die vergangenen Daten
     * @param shiftAmount Anzahl an vergangenen Tagen
     * @return Wert von der Datenbank
     */
    int getLagData(int shiftAmount);

    /**
     * @brief Ausfuehren der Query Befehle
     * @param queryMessage Query Befehl was ausgeführt werden soll
     */
    void executeQueryCommand(const std::string& queryMessage);

    /**
     * @brief Aktualisiere die Stückzahl des Materials
     * @param tableName Name der Datenbanktabelle
     * @param materialID Die ID des Materials
     * @param amount Stückanzahl um die es aktualisiert werden soll
     */
    void updateStockAmount(const std::string& tableName, int32_t materialID, int amount);

    /**
     * @brief Lagerbewegung in Datenbank eintragen
     * @param tableName Name der Datenbanktabelle
     * @param materialID Die ID des Materials
     * @param amount Anzahl die aus dem Lager entnommen wurden
     * @param userID Welcher User hat es rausgenommen
     */
    void addStockMovement(const std::string& tablename, int32_t materialID, int amount, int32_t userID);

    /**
     * @brief Daten aus der Tabelle auslesen
     * @param tableName Tabellen Name
     * @param column Tabellenspalte
     * @return <T> Dynamischer Datentyp, da in der Datenbank Zahlen und Strings vorhanden sind
     */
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
    /**
     * @brief Ausgabe der Datenbankmessage
     * @param QString Nachricht von der Klasse
     */
    void statusMessage(QString);
};

#endif // DATABASE_HANDLER_HPP