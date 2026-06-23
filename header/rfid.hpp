#ifndef RFID_HPP
#define RFID_HPP

#include <iostream>
#include <atomic>
#include <vector>
#include <string>

#include <QObject>
#include <QTimer>
#include <QJsonArray>
#include <QJsonObject>
#include <QByteArray>
#include <QJsonDocument>
#include <QJsonParseError>

#include "mqttclient.hpp"

//#define MQTT_URL "mqtt://localhost:1885"
#define MQTT_URL "mqtt://10.42.0.1"
#define RFID_CLIENTID "rfidClient"
#define BOX_UID "E00401532085CD9C" 
/**
 * @brief A class that handles all the operations related to RFID
 */
class RFID: public QObject {
    Q_OBJECT

private:
    MQTTClient* client = nullptr;
    
    QTimer* consumeTimer = nullptr;    
    
    std::atomic<bool> rfidActive = false;
    std::atomic<bool> isRfidInitialized = false;
    std::atomic<bool> clientConnected = false;

    const std::string rfidTopic = "F5";
    const std::string key = "uid";
    
    int counter = 0;

public:
    /**
     * @brief Constructs an RFID object
     */
    RFID(QObject* parent = nullptr);

    /**
     * @brief Destroys an RFID object
     */
    ~RFID();

    void run();

    void checkConnection();

public slots:
    void clientMessage(QString msg);
    void startRFID();
    void stopRFID();

signals:
    void rfidMessage(QString);
    void isInitialized(bool);
    void isActive(bool);
    void inShelf(bool);
};

#endif // RFID_HPP