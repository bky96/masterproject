#include "loadcell.hpp"

LoadCell::LoadCell(QObject* parent): 
QObject(parent), consumeTimer(new QTimer(this)) {
    consumeTimer->setInterval(3000);
    connect(consumeTimer, &QTimer::timeout, this, &LoadCell::startLoadCell);
    client = new MQTTClient(MQTT_URL, LOADCELL_CLIENTID, loadcellTopic);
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
    client->consumeMessageOnce();
}

void LoadCell::startTimer() {
    if(!loadcellActive) {
        std::cout << "Starting LoadCell timer..." << std::endl;
        consumeTimer->start();
        loadcellActive = true;
        emit isActive(loadcellActive);
    }
}

void LoadCell::readLoadCellOnce() {
    checkConnection();
    std::cout << "Reading loadcell once" << std::endl;
    client->consumeMessageOnce();
}

void LoadCell::stopLoadCell() {
    std::cout << "Stopping LoadCell::stopLoadCell()..." << std::endl;
    consumeTimer->stop();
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
            qDebug() << jsonObj;
            double keyValue = jsonObj.value(QString::fromStdString(leftLoadcell)).toDouble();
            std::cout << "Detecting current load value: " << keyValue << std::endl;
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