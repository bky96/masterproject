#ifndef LOADCELL_HPP
#define LOADCELL_HPP

#include <iostream>
#include <atomic>
#include <string>
#include <QObject>
#include <QTimer>
#include <QJsonArray>
#include <QJsonObject>
#include <QByteArray>
#include <QJsonDocument>
#include <QJsonParseError>

#include "mqttclient.hpp"

#define MQTT_LOADCELL_URL "mqtt://10.42.0.1"
#define LOADCELL_CLIENTID "loadCellClient"

/**
 * @brief Loadcell Klasse fuer die Waegezellen im Lager
 */
class LoadCell: public QObject {
    Q_OBJECT

private:

    MQTTClient* client = nullptr;

    QTimer* consumeTimer = nullptr;
    
    std::atomic<bool> loadcellActive = false;
    std::atomic<bool> loadcellInitialized = false;
    std::atomic<bool> clientConnected = false;

    std::vector<std::string> loadcellTopic {"regal/esp32_01/status"};
    std::vector<int> qos {0};
    int boxAtShelf = 0;
    const std::string leftLoadcell = "W_left";
    const std::string rightLoadCell = "W_right";

    double prevLeftWeight = 0.0;
    double prevRightWeight = 0.0;
public:
    /**
     * @brief Konstruktor
     */
    LoadCell(QObject* parent = nullptr);

    /**
     * @brief Destruktor
     */
    ~LoadCell();
    
    /**
     * @brief Startpunkt Thread
     */
    void run();
    
    /**
     * @brief Verbindung ueberpruefen
     */
    void checkConnection();

public slots:

    /**
     * @brief Nachrichten vom MQTT Client
     * @param topic Topic
     * @param msg Nachricht vom Client
     */
    void clientMessage(QString topic, QString msg);

    /**
     * @brief Waegezellen starten
     */
    void startLoadCell();
    
    /**
     * @brief Waegezellen stoppen
     */
    void stopLoadCell();

    /**
     * @brief Eine Nachricht von der Waegezelle erhalten
     */
    void readLoadCellOnce();

    /**
     * @brief Waegezelle starten alle 3s werte auslesen
     */
    void startTimer();

    /**
     * @brief Fach angeben wo die Bipolarkiste ist
     * @param int 5 = Fach5; 6= Fach 6
     */
    void setShelf(int);
    
signals:
    /**
     * @brief Nachricht von der Waegezelle senden
     * @param QString Nachricht
     */
    void loadcellMessage(QString);

    /**
     * @brief Signalisieren ob Klasse initialisiert wurde
     * @param bool true = initialisiert; false= nicht initialisiert
     */
    void isInitialized(bool);

    /**
     * @brief Signalisiere ob Klasse aktive Nachrichten ließt
     * @param bool true = aktiv; false = nicht aktiv
     */
    void isActive(bool);

    /**
     * @brief Extrahiertes Gewicht aus der MQTT Nachricht
     * @param double Waegezellen gewicht
     */
    void loadCellValue(double);
};

#endif // LOADCELL_HPP