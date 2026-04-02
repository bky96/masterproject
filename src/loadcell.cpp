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

void LoadCell::startConsuming(const std::string& exitMessage) {
    emit isActive(true);
    client->consumeMessage(exitMessage);
}

void LoadCell::consumeOnce() {
    client->consumeMessageOnce();
}

void LoadCell::clientMessage(QString msg) {         
    int jsonStart = msg.indexOf('{');
    if(jsonStart != -1) {
        QJsonParseError jsonError;
        QString jsonStr = msg.mid(jsonStart);
        QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonStr.toUtf8(), &jsonError);
        if(jsonError.error != QJsonParseError::NoError) {
            std::cerr << "Error parsing JSON: " << jsonError.errorString().toStdString() << std::endl;
            emit loadcellMessage("Error occured while parsing JSON!");
        }
        if(jsonDoc.isObject()) {
            QJsonObject jsonObj = jsonDoc.object();
            double keyValue = jsonObj.value(QString::fromStdString(key)).toDouble();
            emit loadcellMessage("Detecting current load value: " + QString::number(keyValue));
            emit loadCellValue(keyValue);
        }
    } else {
        emit loadcellMessage("Received message is not in JSON format!");
    }
}

void LoadCell::stopConsuming() {
// TODO: Add functionality to stop consuming messages from MQTT Server
    client->stopConsuming();
    emit isActive(false);
}