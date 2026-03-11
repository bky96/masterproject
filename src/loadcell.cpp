#include "loadcell.hpp"

LoadCell::LoadCell(QObject* parent): QThread(parent), clientConnected(false) {
    client = new MQTTClient(MQTT_URL, LOADCELL_CLIENTID, LOADCELL_TOPIC);
    connect(client, SIGNAL(mqttMessage(QString)), this, SLOT(clientMessage(QString)));
    emit isInitialized(true);
}

LoadCell::~LoadCell() {
    std::cout << "LoadCell destroyed!" << std::endl;
    delete client;
}

void LoadCell::run() {
    clientConnected = client->establishConnection();
    if(clientConnected) {
        emit isInitialized(true);
    } else {
        emit loadcellMessage("Failed to connect to MQTT Server!");
        emit isInitialized(false);
    } 
}

void LoadCell::readWeight() {}

void LoadCell::clientMessage(QString msg) {         
    emit loadcellMessage("(LoadCell)\t" + msg);
}

void LoadCell::startConsuming(const std::string& exitMessage) {
    emit isActive(true);
    client->consumeMessage(exitMessage);
    emit isActive(false);
}