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

void RFID::startConsuming(const std::string& exitMessage) {
    emit isActive(true);
    client->consumeMessageOnce();   
}


void RFID::clientMessage(QString msg) {
    int jsonStart = msg.indexOf('{');
    if(jsonStart != -1) {
        QJsonParseError jsonError;
        QString jsonStr = msg.mid(jsonStart);
        QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonStr.toUtf8(), &jsonError);
        if(jsonError.error != QJsonParseError::NoError) {
            std::cerr << "Error parsing JSON: " << jsonError.errorString().toStdString() << std::endl;
            emit rfidMessage("Error occured while parsing JSON!");
        }
        if(jsonDoc.isObject()) {
            QJsonObject jsonObj = jsonDoc.object();
            QString keyValue = jsonObj.value(QString::fromStdString(key)).toString();
            emit rfidMessage("Box with the uid: " + keyValue + " is in shelf!");
            emit inShelf(true);
        }
    } else {
        emit rfidMessage("Received message is not in JSON format!");
    }
}

void RFID::stopConsuming() {
    client->stopConsuming();
    emit isActive(false);
}