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

//#define MQTT_URL "mqtt://10.42.0.1"
#define MQTT_LOADCELL_URL "mqtt://10.42.0.1"
#define LOADCELL_CLIENTID "loadCellClient"

/**
 * @brief A class that handles all the operations related to the load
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
    void clientMessage(QString topic, QString msg);
    void startLoadCell();
    void stopLoadCell();
    void readLoadCellOnce();
    void startTimer();
    void setShelf(int);
    
signals:
    void loadcellMessage(QString);
    void isInitialized(bool);
    void isActive(bool);
    void loadCellValue(double);
};

#endif // LOADCELL_HPP