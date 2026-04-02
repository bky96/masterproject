#ifndef RFID_HPP
#define RFID_HPP

#include <iostream>

#include <QThread>
#include <QJsonArray>
#include <QJsonObject>
#include <QByteArray>
#include <QJsonDocument>
#include <QJsonParseError>


#include "mqttclient.hpp"
//#define MQTT_URL "mqtt://localhost:1885"
#define MQTT_URL "mqtt://10.42.0.1"
#define RFID_CLIENTID "rfidClient"
#define RFID_TOPIC "F5"

/**
 * @brief A class that handles all the operations related to RFID
 */
class RFID: public QThread {
    Q_OBJECT

private:    
    MQTTClient* client;
    bool clientConnected;
    const std::string key = "uid";

public:
    /**
     * @brief Constructs an RFID object
     */
    RFID(QObject* parent = nullptr);

    /**
     * @brief Destroys an RFID object
     */
    ~RFID();

    void run() override;

    /**
     * @brief Method to start scanning for Tags
     */
    void readTag();

public slots:
    void clientMessage(QString msg);
    void startConsuming(const std::string& exitMessage);
    void stopConsuming();

signals:
    void rfidMessage(QString);
    void isInitialized(bool);
    void isActive(bool);
    void inShelf(bool);
};

#endif // RFID_HPP