#include "loadcell.hpp"

LoadCell::LoadCell(QObject* parent): 
QObject(parent), consumeTimer(new QTimer(this)) {
    client = new MQTTClient(MQTT_URL, LOADCELL_CLIENTID, LOADCELL_TOPIC);
    connect(client, SIGNAL(mqttMessage(QString)), this, SLOT(clientMessage(QString)));
    this->loadcellInitialized = true;
}

LoadCell::~LoadCell() {
    std::cout << "LoadCell destroyed!" << std::endl;
    delete client;
    delete consumeTimer;
}

void LoadCell::run() {
    std::cout << "LOADCELL IS RUNNING ..." << std::endl;
    checkConnection();
}

void LoadCell::startLoadCell() {
    checkConnection();
    if(!loadcellActive) {
        loadcellActive = true;
        emit isActive(loadcellActive);
        std::cout << "Starting LoadCell::startLoadCell()..." << std::endl;
        client->consumeMessageOnce();
    }
}

void LoadCell::stopLoadCell() {
    std::cout << "Stopping LoadCell::stopLoadCell()..." << std::endl;
    loadcellActive = false;
    emit isActive(loadcellActive);
}

void LoadCell::clientMessage(QString msg) {    
    
    if(msg.isEmpty()) {
        std::cout << "msg was empty" << std::endl;
        emit loadCellValue(prevWeight);
        return;
    }     
    int jsonStart = msg.indexOf('{');
    if(jsonStart != -1) {
        QJsonParseError jsonError;
        QString jsonStr = msg.mid(jsonStart);
        QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonStr.toUtf8(), &jsonError);
        if(jsonError.error != QJsonParseError::NoError) {
            std::cerr << "Error parsing JSON: " << jsonError.errorString().toStdString() << std::endl;
            emit loadcellMessage("Error occured while parsing JSON!");
            emit loadCellValue(prevWeight);
            return;
        }
        if(jsonDoc.isObject()) {
            QJsonObject jsonObj = jsonDoc.object();
            double keyValue = jsonObj.value(QString::fromStdString(key)).toDouble();
            emit loadcellMessage("Detecting current load value: " + QString::number(keyValue));
            emit loadCellValue(keyValue);
            prevWeight = keyValue;
            return;
        }
    } else {
        emit loadcellMessage("Received message is not in JSON format!");
        emit loadCellValue(prevWeight);
        return;
    }
}

void LoadCell::checkConnection() {
    if(!clientConnected) {
        this->loadcellInitialized = true;
        emit isInitialized(loadcellInitialized);
        std::cout << "Establishing loadcell connection ..." << std::endl;
        clientConnected = client->establishConnection();
        emit isActive(clientConnected);
    } else {
        std::cout << "Loadcell already connected!" << std::endl;
    } 
}