#include "logisticagent.hpp"

LogisticAgent::LogisticAgent(QObject* parent): 
QThread(parent), currentState(AgentState::IDLE), camInitialized(false), 
responseState(false), loadcellActive(false), camActive(false) {
    
    /** CAMERA */
    camThread = new QThread();
    camThread->setObjectName("Camera Thread");
    camera = new Camera();
    camera->moveToThread(camThread);
    camThread->start();
    connect(camThread, &QThread::finished, camera, &QThread::quit);
    connect(camera, SIGNAL(cameraMessage(QString)), this, SLOT(sensorMessage(QString)));
    connect(camera, SIGNAL(sendImage(QImage*)), this, SLOT(receiveImage(QImage*)));
    connect(camera, &Camera::initialized, [=](bool initialized){ this->camInitialized = initialized;});
    //connect(ui->pB_startStopCam, &QPushButton::clicked, this, &MainWindow::startStopCamera_clicked);
    // connect(this, SIGNAL(startCamera()), camera, SLOT(startCamera()));
    // connect(this, SIGNAL(stopCamera()), camera, SLOT(stopCamera()));

    /** RFID */
    rfidThread = new QThread();
    rfidThread->setObjectName("RFID Thread");
    rfid = new RFID();
    rfid->moveToThread(rfidThread);
    rfidThread->start();
    connect(rfid, SIGNAL(rfidMessage(QString)), this, SLOT(sensorMessage(QString)));
    connect(rfid, &RFID::isActive, [=](bool active){ this->rfidActive = active; });
    
    /** LOADCELL */
    loadCellThread = new QThread();
    loadCellThread->setObjectName("LoadCell Thread");
    loadCell = new LoadCell();
    loadCell->moveToThread(loadCellThread);
    loadCellThread->start();
    connect(loadCell, SIGNAL(loadcellMessage(QString)), this, SLOT(sensorMessage(QString)));
    connect(loadCell, &LoadCell::isActive, [=](bool active){this->loadcellActive = active; });
}

LogisticAgent::~LogisticAgent() { 
    if(rfidThread != nullptr) {
        rfidThread->quit();
        rfidThread->wait();
        delete rfidThread;
    }
    delete rfid;
    
    if(loadCellThread != nullptr) {
        loadCellThread->quit();
        loadCellThread->wait();
        delete loadCellThread;
    }
    delete loadCell;
    
    if(camThread != nullptr) {
        camThread->quit();
        camThread->wait();
        delete camThread;
    }
    delete camera;
}

void LogisticAgent::run() {
    while(currentState != AgentState::ERROR) {
        startUpdating();
    }
}


void LogisticAgent::startUpdating() {
    
    switch (currentState) {
    case AgentState::IDLE:
        emit agentMessage("Agent is in IDLE state.");
        QThread::msleep(3000);
        responseState = executeIdleState();
        if(responseState)
            currentState = AgentState::SCANNING;
        else
            currentState = AgentState::ERROR;
        break;

    case AgentState::SCANNING:
        emit agentMessage("Agent is in SCANNING state.");
        QThread::msleep(3000);
        responseState = executeScanningState();
        if(responseState)
            currentState = AgentState::PROCESSING;
        else
            currentState = AgentState::ERROR;
        break;
    
    case AgentState::PROCESSING:
        emit agentMessage("Agent is in PROCESSING state.");
        QThread::msleep(3000);
        responseState = executeProcessingState();
        if(responseState)
            currentState = AgentState::IDLE;
        else
            currentState = AgentState::ERROR;
        break;
        
    case AgentState::ERROR:
        emit agentMessage("Agent is in ERROR state.");
        QThread::msleep(3000);
        responseState = executeErrorState();
        if(responseState)
            currentState = AgentState::IDLE;
        break;

    default:
        std::cerr << "INVALID STATE!" << std::endl;
        break;
    }
}

bool LogisticAgent::executeIdleState() {
    emit agentMessage("Executing IDLE state!");
    return true;
}

bool LogisticAgent::executeScanningState() {
    emit agentMessage("Executing SCANNING state!");
    return true;
}

bool LogisticAgent::executeProcessingState() {
    emit agentMessage("Executing PROCESSING state!");
    
    //KRITISCHER PFAD - Einsatz von MUTEX
    mutex.try_lock();
    while (rfidActive) { 
        rfid->start();
    }
    while (loadcellActive) {
        loadCell->start();
    }
    mutex.unlock();

    return true;
}

bool LogisticAgent::executeErrorState() {
    emit agentMessage("Executing ERROR state!");
    return true;
}

void LogisticAgent::sensorMessage(QString msg) {
    emit agentMessage(msg);
    emit agentMessage("\n");
}

void LogisticAgent::receiveImage(QImage *img) {
    emit sendImage(img);
}
