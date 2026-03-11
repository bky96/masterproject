#ifndef LOAD_CELL_HPP
#define LOAD_CELL_HPP

#include <iostream>
#include <QThread>
#include "mqttclient.hpp"
#define MQTT_URL "mqtt://localhost:1885"
//#define MQTT_URL "mqtt://10.42.0.1"
#define LOADCELL_CLIENTID "loadCellClient"
#define LOADCELL_TOPIC "regal/esp32_01/status"

/**
 * @brief A class that handles all the operations related to the load cell
 */
class LoadCell: public QThread {
    Q_OBJECT

private:
    MQTTClient* client;
    bool clientConnected;

public:
    /**
     * @brief Constructs a LoadCell object
     */
    LoadCell(QObject* parent = nullptr);

    /**
     * @brief Destroys a LoadCell object
     */
    ~LoadCell();

    void run() override;

    /**
     * @brief Reads the weight from the load cell
     */
    void readWeight();
    
public slots:
    void clientMessage(QString msg);
    void startConsuming(const std::string& exitMessage);
    
signals:
    void loadcellMessage(QString);
    void isInitialized(bool);
    void isActive(bool);
};

#endif // LOAD_CELL_HPP