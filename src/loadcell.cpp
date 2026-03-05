#include "loadcell.hpp"

LoadCell::LoadCell(QObject* parent): QThread(parent) {
    client = new MQTTClient(MQTT_URL, LOADCELL_CLIENTID, LOADCELL_TOPIC);
    connect(client, SIGNAL(mqttMessage(QString)), this, SLOT(clientMessage(QString)));
}

LoadCell::~LoadCell() {
    std::cout << "LoadCell destroyed!" << std::endl;
    client->disconnect();
    delete client;
}

void LoadCell::run() {
    client->consumeMessage("EXIT");
}

void LoadCell::readWeight() {}

void LoadCell::clientMessage(QString msg) {         
    emit loadcellMessage(msg);
    emit loadcellMessage("=================================");
}