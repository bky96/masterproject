#ifndef LOADCELL_HPP
#define LOADCELL_HPP

#include <iostream>
#include <atomic>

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
#define LOADCELL_CLIENTID "loadCellClient"
#define LOADCELL_TOPIC "regal/esp32_01/status"

/**
 * @brief A class that handles all the operations related to the load cell
 */
class LoadCell: public QObject {
    Q_OBJECT

private:
    MQTTClient* client = nullptr;

    QTimer* consumeTimer = nullptr;
    
    std::atomic<bool> loadcellActive = false;
    std::atomic<bool> loadcellInitialized = false;
    std::atomic<bool> clientConnected = false;

    const std::string key = "W_left";
    
    double prevWeight = 0.0;

public:
    /**
     * @brief Constructs a LoadCell object
     */
    LoadCell(QObject* parent = nullptr);

    /**
     * @brief Destroys a LoadCell object
     */
    ~LoadCell();
    
    void run();
    
    void checkConnection();

public slots:
    void clientMessage(QString msg);
    void startLoadCell();
    void stopLoadCell();
    void readLoadCellOnce();
    void startTimer();
    
signals:
    void loadcellMessage(QString);
    void isInitialized(bool);
    void isActive(bool);
    void loadCellValue(double);
};

#endif // LOADCELL_HPP