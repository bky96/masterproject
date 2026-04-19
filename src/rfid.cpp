#include "rfid.hpp"

RFID::RFID(QObject* parent): 
QObject(parent), consumeTimer(new QTimer(this)) {
    // consumeTimer->setSingleShot(true);
    // connect(consumeTimer, &QTimer::timeout, this, &RFID::startRFID);
    client = new MQTTClient(MQTT_URL, RFID_CLIENTID, RFID_TOPIC);
    connect(client, SIGNAL(mqttMessage(QString)), this, SLOT(clientMessage(QString)));
    this->isRfidInitialized = true;
}

RFID::~RFID() {
    std::cout << "RFID destroyed!" << std::endl;
    delete client;
    delete consumeTimer;
}

void RFID::run() {
    std::cout << "Starting RFID::run()..." << std::endl;
    checkConnection();
}

void RFID::startRFID() {
    checkConnection();
    if(!rfidActive) {
        rfidActive = true;
        emit isActive(rfidActive);
        std::cout << "Starting RFID::startRFID()..." << std::endl;
        client->consumeMessageOnce(); //QTimer::singleShot(3000, client, &MQTTClient::consumeMessageOnce);
    }
//    QTimer::singleShot(3000, this, &RFID::startRFID);
//    std::cout << "Starting RFID..." << std::endl;
//    if(!clientConnected) {
//        emit rfidMessage("Establishing connection to MQTT Server...");
//        clientConnected = client->establishConnection();
}

void RFID::stopRFID() {
    std::cout << "Stopping RFID::stopRFID()..." << std::endl;
    rfidActive = false;
    emit isActive(false);
}

void RFID::clientMessage(QString msg) {
    
    if(msg.isEmpty()) {
        std::cout << "msg was empty" << std::endl;
        emit inShelf(false);
        return;
    }
    int jsonStart = msg.indexOf('{');
    if(jsonStart != -1) {
        QJsonParseError jsonError;
        QString jsonStr = msg.mid(jsonStart);
        QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonStr.toUtf8(), &jsonError);
        if(jsonError.error != QJsonParseError::NoError) {
            std::cerr << "Error parsing JSON: " << jsonError.errorString().toStdString() << std::endl;
            emit rfidMessage("Error occured while parsing JSON!");
            emit inShelf(false);
            return;
        }
        if(jsonDoc.isObject()) {
            QJsonObject jsonObj = jsonDoc.object();
            QString keyValue = jsonObj.value(QString::fromStdString(key)).toString();
            emit rfidMessage("Box with the uid: " + keyValue + " is in shelf!");
            std::cout << keyValue.toStdString() << std::endl;
            emit inShelf(true);
            return;
        }
    } else {
        emit rfidMessage("Received message is not in JSON format!");
        std::cout << "couldnt parse json" << std::endl;
        emit inShelf(false);
        return;
    }
}

void RFID::checkConnection() {
    if(!clientConnected) {
        this->isRfidInitialized = true;
        emit isInitialized(isRfidInitialized);
        std::cout << "Establishing rfid connection..." << std::endl;
        clientConnected = client->establishConnection();
    } else {
        std::cout << "RFID already connected!" << std::endl;
    }
}