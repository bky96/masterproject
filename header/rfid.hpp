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

    std::vector<std::string> rfidTopic{"F5","F6"};
    std::vector<int> qos {0,0};
    
    const std::string key = "uid";
    const std::map<std::string, int> shelf {{"F5", 5},{"F6", 6}};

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

    int testRun();

public slots:
    void clientMessage(QString topic, QString msg);
    void startRFID();
    void stopRFID();

signals:
    void rfidMessage(QString);
    void isInitialized(bool);
    void isActive(bool);
    void inShelf(bool, int);
};

#endif // RFID_HPP