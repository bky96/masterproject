#include "loadcell.hpp"

LoadCell::LoadCell(QObject* parent): QThread(parent), clientConnected(false) {
    client = new MQTTClient(MQTT_URL, LOADCELL_CLIENTID, LOADCELL_TOPIC);
    connect(client, SIGNAL(mqttMessage(QString)), this, SLOT(clientMessage(QString)));
}

LoadCell::~LoadCell() {
    std::cout << "LoadCell destroyed!" << std::endl;
    delete client;
}

void LoadCell::run() {
    clientConnected = client->establishConnection();
    if(clientConnected) {
        emit isActive(true);
        client->consumeMessage("EXIT");
        emit isActive(false);
    } else {
        emit loadcellMessage("Failed to connect to MQTT Server!");
    } 
}

void LoadCell::readWeight() {}

void LoadCell::clientMessage(QString msg) {         
    emit loadcellMessage("(LoadCell)\t" + msg);
}