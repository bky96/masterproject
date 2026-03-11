#include "rfid.hpp"

RFID::RFID(QObject* parent): QThread(parent) {
    client = new MQTTClient(MQTT_URL, RFID_CLIENTID, RFID_TOPIC);
    connect(client, SIGNAL(mqttMessage(QString)), this, SLOT(clientMessage(QString)));
    emit isInitialized(true);
}

RFID::~RFID() {
    std::cout << "RFID destroyed!" << std::endl;
    delete client;
}

void RFID::run() {
    clientConnected = client->establishConnection();
    if(clientConnected) {
        emit isInitialized(true);
    } else {
        emit rfidMessage("Failed to connect to MQTT Server!");
        emit isInitialized(false);
    } 
}

void RFID::readTag() {}

void RFID::clientMessage(QString msg) {
    emit rfidMessage("(RFID)\t" + msg);
}

void RFID::startConsuming(const std::string& exitMessage) {
    emit isActive(true);
    client->consumeMessage(exitMessage);
    emit isActive(false);
}