#ifndef RFID_HPP
#define RFID_HPP

#include <iostream>
#include <atomic>
#include <vector>
#include <string>
#include <map>

#include <QObject>
#include <QTimer>
#include <QJsonArray>
#include <QJsonObject>
#include <QByteArray>
#include <QJsonDocument>
#include <QJsonParseError>

#include "mqttclient.hpp"
#include "mqtt/string_collection.h"

#define MQTT_RFID_URL "mqtt://10.42.0.1"
#define RFID_CLIENTID "rfidClient"
#define BOX_UID "E00401532085CD9C" 

/**
 * @brief RFID Klasse fuer die RFID Antennen im Lager
 */
class RFID: public QObject {
    Q_OBJECT

private:
    MQTTClient* client = nullptr;
    
    QTimer* consumeTimer = nullptr;    
    
    std::atomic<bool> rfidActive = false;
    std::atomic<bool> isRfidInitialized = false;
    std::atomic<bool> clientConnected = false;

    std::vector<std::string> rfidTopic{"F5","F6"};
    std::vector<int> qos {0,0};
    
    const std::string key = "uid";
    
    /** 
     *  Map fuer die Faecher
     * key = Topic von den RFIDs
     * key = Fachnummer
     */ 
    const std::map<std::string, int> shelf {{"F5", 5},{"F6", 6}};

    int counter = 0;

public:
    /**
     * @brief Konstruktor
     */
    RFID(QObject* parent = nullptr);

    /**
     * @brief Destruktor
     */
    ~RFID();
    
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
     * @brief RFID starten
     */
    void startRFID();
    
    /**
     * @brief RFID stoppen
     */
    void stopRFID();

signals:
    /**
     * @brief Nachricht von der RFID senden
     * @param QString Nachricht
     */
    void rfidMessage(QString);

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
     * @brief Senden wo die Bipolarkiste gefunden wurde
     * @param bool true= gefunden, false=nicht gefunden
     * @param int Die Zahl vom Lagerfach
     */
    void inShelf(bool, int);
};

#endif // RFID_HPP