#include "logisticagent.hpp"

LogisticAgent::LogisticAgent(QObject* parent): detectedAmounts(0),
QThread(parent), currentState(AgentState::IDLE), stopAgent(false), 
camInitialized(false), rfidInitialized(false), loadcellInitialized(false),
responseState(false), loadcellActive(false), camActive(false), rfidActive(false),
inShelf(false), currentLoadCell(0), prevLoadCell(0), idleTry(0) {
    
    /** CAMERA */
    camThread = new QThread();
    camThread->setObjectName("Camera Thread");
    camera = new Camera();
    camera->moveToThread(camThread);
    camThread->start();
    connect(camThread, &QThread::finished, camera, &QThread::quit);
    connect(camera, SIGNAL(cameraMessage(QString)), this, SLOT(sensorMessage(QString)));
    connect(camera, SIGNAL(sendImage(QImage*)), this, SLOT(receiveImage(QImage*)));
    connect(camera, SIGNAL(sendDetectedAmount(int)), this, SLOT(receiveDetection(int)));
    connect(camera, &Camera::isInitialized, [=](bool initialized){ this->camInitialized = initialized;});
    connect(camera, &Camera::isActive, [=](bool active){this->camActive = active;});
    connect(this, SIGNAL(startCamera()), camera, SLOT(startCamera()));
    connect(this, SIGNAL(stopCamera()), camera, SLOT(stopCamera()));
    connect(this, SIGNAL(shootImage()), camera, SLOT(shootImage()));
    camera->start();

    /** RFID */
    rfidThread = new QThread();
    rfidThread->setObjectName("RFID Thread");
    rfid = new RFID();
    rfid->moveToThread(rfidThread);
    rfidThread->start();
    connect(rfid, SIGNAL(rfidMessage(QString)), this, SLOT(sensorMessage(QString)));
    connect(rfid, &RFID::isInitialized, [=](bool initialized){ this->rfidInitialized = initialized;});
    connect(rfid, &RFID::isActive, [=](bool active){ this->rfidActive = active; });
    connect(rfid, &RFID::inShelf, [=](bool inShelf){ this->inShelf = inShelf;});
    connect(this, SIGNAL(startConsumingRFID(const std::string&)), rfid, SLOT(startConsuming(const std::string&)));
    connect(this, SIGNAL(stopConsumingRFID()), rfid, SLOT(stopConsuming()));
    rfid->start();

    /** LOADCELL */
    loadCellThread = new QThread();
    loadCellThread->setObjectName("LoadCell Thread");
    loadCell = new LoadCell();
    loadCell->moveToThread(loadCellThread);
    loadCellThread->start();
    connect(loadCell, SIGNAL(loadcellMessage(QString)), this, SLOT(sensorMessage(QString)));
    connect(loadCell, &LoadCell::isInitialized, [=](bool initialized){ this->loadcellInitialized = initialized;});
    connect(loadCell, &LoadCell::isActive, [=](bool active){this->loadcellActive = active; });
    connect(loadCell, &LoadCell::loadCellValue, [=](double value){ this->currentLoadCell = value;});
    connect(this, SIGNAL(startConsumingLoadCell(const std::string&)), loadCell, SLOT(startConsuming(const std::string&)));
    connect(this, SIGNAL(startConsumingOnce()), loadCell, SLOT(consumeOnce()));
    connect(this, SIGNAL(stopConsumingLoadCell()), loadCell, SLOT(stopConsuming()));
    loadCell->start();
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
    while(!stopAgent) {
        startUpdating();
    }
}


void LogisticAgent::startUpdating() {
    
    switch (currentState) {
    case AgentState::IDLE:
        emit sendAgentState(QString("IDLE"));
        //emit agentMessage("Agent is in IDLE state.");
        QThread::msleep(5000);
        responseState = executeIdleState();
        if (responseState) {
            currentState = AgentState::SCANNING;
        } else {
            if(idleTry >= MAX_TRIES) {
                currentState = AgentState::ERROR;
            }else{
                idleTry++;
            }
        }
        break;

    case AgentState::SCANNING:
        emit sendAgentState(QString("SCANNING"));
        //emit agentMessage("Agent is in SCANNING state.");
        QThread::msleep(500);
        responseState = executeScanningState();
        if(responseState) currentState = AgentState::PROCESSING;
        else currentState = AgentState::IDLE;
        break;
    
    case AgentState::PROCESSING:
        emit sendAgentState(QString("PROCESSING"));
        //emit agentMessage("Agent is in PROCESSING state.");
        QThread::msleep(500);
        responseState = executeProcessingState();
        if(responseState) currentState = AgentState::IDLE;
        break;
        
    case AgentState::ERROR:
        emit sendAgentState(QString("ERROR"));
        //emit agentMessage("Agent is in ERROR state.");
        QThread::msleep(500);
        responseState = executeErrorState();
        break;

    default:
        std::cerr << "INVALID STATE!" << std::endl;
        break;
    }
}

bool LogisticAgent::executeIdleState() {
    //std::cout << "Executing IDLE state!" << std::endl;
    //if(camActive) emit stopCamera();
    bool stateResponse;
    if(mutex.try_lock()) {
        emit startConsumingOnce();
        std::cout << "Received current loadcell value: " << currentLoadCell << std::endl;
        prevLoadCell = currentLoadCell;
        if(camInitialized && rfidInitialized && loadcellInitialized) {
            std::cout << "Camera, RFID and LoadCell is initialized" << std::endl;
            stateResponse = true;
        } else {
            std::cout << std::boolalpha << "camInitialized: " << camInitialized << std::endl
            << "rfidInitialized: " <<  rfidInitialized << std::endl
            << "loadcellInitialized: " <<  loadcellInitialized << std::endl;
            stateResponse = false;
        }
    }
    mutex.unlock();
    return stateResponse;
}

bool LogisticAgent::executeScanningState() {
    //SCANNING STATE searches in Image if Material is being detected
    //std::cout << "Executing SCANNING state!" << std::endl;
    bool stateResponse;

    if(mutex.try_lock()) {
        //emit agentMessage("Starting to grab an Image");
        //camera->captureImage(detectAmount);
        //emit agentMessage("Amount: " + detectAmount);
        emit shootImage();
        if(detectedAmounts > 0) {
            stateResponse = true;
        } else {
            emit agentMessage("Nothing detected returning to IDLE state");
            stateResponse = false;
        }
    }
    mutex.unlock();
    return stateResponse;
}

bool LogisticAgent::executeProcessingState() {
    //std::cout << "Executing PROCESSING state!" << std::endl;
    bool stateResponse;
    //KRITISCHER PFAD - Einsatz von MUTEX
    if(mutex.try_lock()) {
        emit startCamera();
        while (true)
        {        
            if(!inShelf) {
                emit agentMessage("Waiting for box to be placed in shelf");
                emit startConsumingRFID("");
            } else {
                emit stopConsumingRFID();
                emit agentMessage("Box has been placed in shelf starting to read loadcells");
                emit startConsumingLoadCell("");
                if(currentLoadCell > prevLoadCell) {
                    emit agentMessage("Material has been added to the box");
                    stateResponse = true;
                    break;
                } else if(currentLoadCell < prevLoadCell) {
                    emit agentMessage("Material has been removed from the box");
                    stateResponse = true;
                    break;
                }
            }
        }
    }
    mutex.unlock();
    emit stopCamera();
    emit stopConsumingLoadCell();
    return stateResponse;
}

bool LogisticAgent::executeErrorState() {
    //std::cout << "Executing ERROR state!" << std::endl;
    bool stateResponse;
    mutex.try_lock();
    std::cerr << "STOPPING AGENT, PLEASE RESTART SYSTEM" << std::endl;
    stopAgent = true;
    mutex.unlock();
    return stateResponse;
}

void LogisticAgent::sensorMessage(QString msg) {
    emit agentMessage(msg);
    emit agentMessage("==============");
}

void LogisticAgent::receiveImage(QImage *img) {
    emit sendImage(img);
}

void LogisticAgent::receiveDetection(int amount) {
    this->detectedAmounts = amount;
}