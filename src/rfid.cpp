#include "rfid.hpp"

RFID::RFID(QObject* parent): QThread(parent) {
    client = new MQTTClient(MQTT_URL, RFID_CLIENTID, RFID_TOPIC);
    connect(client, SIGNAL(mqttMessage(QString)), this, SLOT(clientMessage(QString)));
}

RFID::~RFID() {
    std::cout << "RFID destroyed!" << std::endl;
    client->disconnect();
    delete client;
}

void RFID::run() {
    client->consumeMessage("EXIT");
}

void RFID::readTag() {}

void RFID::clientMessage(QString msg) {
    emit rfidMessage(msg);
    emit rfidMessage("=================================");
}