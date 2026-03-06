#include "logisticagent.hpp"

LogisticAgent::LogisticAgent(QObject* parent): QThread(parent), currentState(AgentState::IDLE), camRunning(false), camInitialized(false) {
    
    /** CAMERA */
    camThread = new QThread();
    camThread->setObjectName("Camera Thread");
    camera = new Camera();
    camera->moveToThread(camThread);
    camThread->start();
    connect(camThread, &QThread::finished, camera, &QThread::quit);
    connect(camera, SIGNAL(cameraMessage(QString)), this, SLOT(sensorMessage(QString)));
    connect(camera, SIGNAL(sendImage(QImage*)), this, SLOT(receiveImage(QImage*)));
    
    // connect(camera, &Camera::initialized, [=](bool initialized){
    //     this->camInitialized = initialized;
    // });
    // connect(ui->pB_startStopCam, &QPushButton::clicked, this, &MainWindow::startStopCamera_clicked);
    // connect(this, SIGNAL(startCamera()), camera, SLOT(startCamera()));
    // connect(this, SIGNAL(stopCamera()), camera, SLOT(stopCamera()));

    /** RFID */
    rfidThread = new QThread();
    rfidThread->setObjectName("RFID Thread");
    rfid = new RFID();
    rfid->moveToThread(rfidThread);
    rfidThread->start();
    rfid->start();
    connect(rfid, SIGNAL(rfidMessage(QString)), this, SLOT(sensorMessage(QString)));

    /** LOADCELL */
    loadCellThread = new QThread();
    loadCellThread->setObjectName("LoadCell Thread");
    loadCell = new LoadCell();
    loadCell->moveToThread(loadCellThread);
    loadCellThread->start();
    loadCell->start();
    connect(loadCell, SIGNAL(loadcellMessage(QString)), this, SLOT(sensorMessage(QString)));

}

LogisticAgent::~LogisticAgent() { }

void LogisticAgent::updateState() {
}

void LogisticAgent::sensorMessage(QString msg) {
    emit agentMessage(msg);
    emit agentMessage("========================");
}