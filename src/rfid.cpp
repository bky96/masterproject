#include "rfid.hpp"

RFID::RFID(QObject* parent): 
QObject(parent), consumeTimer(new QTimer(this)) {
    client = new MQTTClient(MQTT_RFID_URL, RFID_CLIENTID);
    connect(client, SIGNAL(mqttMessage(QString, QString)), this, SLOT(clientMessage(QString, QString)));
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
        client->consumeMessageOnce();
    }
}

void RFID::stopRFID() {
    std::cout << "Stopping RFID::stopRFID()..." << std::endl;
    rfidActive = false;
    emit isActive(false);
}

void RFID::clientMessage(QString topic, QString msg) {
    if(msg.isEmpty()) {
        std::cout << "msg was empty" << std::endl;
        emit inShelf(false, -1);
        return;
    }
    std::cout << msg.toStdString() << std::endl;
    int jsonStart = msg.indexOf('{');
    if(jsonStart != -1) {
        QJsonParseError jsonError;
        QString jsonStr = msg.mid(jsonStart);
        QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonStr.toUtf8(), &jsonError);
        if(jsonError.error != QJsonParseError::NoError) {
            std::cerr << "Error parsing JSON: " << jsonError.errorString().toStdString() << std::endl;
            emit rfidMessage("Error occured while parsing JSON!");
            rfidActive = false;
            emit isActive(false);
            emit inShelf(false, -1);
            return;
        }
        if(jsonDoc.isObject()) {
            QJsonObject jsonObj = jsonDoc.object();
            QString keyValue = jsonObj.value(QString::fromStdString(key)).toString();
            std::cout << "IN TOPIC: " << topic.toStdString() << " " << keyValue.toStdString() << std::endl;
            if (keyValue.contains(QString(BOX_UID))) {
                emit rfidMessage("Box with the uid: " + keyValue + " was found in shelf " + topic + "!");
                std::cout << keyValue.toStdString() << std::endl;
                emit inShelf(true, shelf.at(topic.toStdString()));
                return;
            }
            else {
                std::cout << "Box not found!" << std::endl;
                rfidActive = false;
                emit isActive(false);
                emit inShelf(false, -1);
            }
        }
    } else {
        emit rfidMessage("Received message is not in JSON format!");
        std::cout << "couldnt parse json" << std::endl;
        rfidActive = false;
        emit isActive(false);
        emit inShelf(false, -1);
        return;
    }
}

void RFID::checkConnection() {
    if(!clientConnected) {
        this->isRfidInitialized = true;
        emit isInitialized(isRfidInitialized);
        std::cout << "Establishing rfid connection..." << std::endl;
        clientConnected = client->establishConnection(rfidTopic,qos);
    } else {
        std::cout << "RFID already connected!" << std::endl;
    }
}

int RFID::testRun() {
    int fach = 0;
    if(isRfidInitialized) {
        int fach = 0;
        client->establishConnection(rfidTopic,qos);
        client->consumeMessage("E00401532085CD9C");
    } else {
        std::cout << "RFID not initialized" << std::endl;
    }
    return fach;
}