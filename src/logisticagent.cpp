#include "logisticagent.hpp"

LogisticAgent::LogisticAgent(QObject* parent): 
QObject(parent), updateTimer(new QTimer(this)) {
    loadMaterialMap();

    updateTimer->setSingleShot(true);
    connect(updateTimer, &QTimer::timeout, this, &LogisticAgent::startUpdating);

    loop = new QEventLoop(this);

    /** CAMERA */
    camera = new Camera();
    camThread = new QThread(this);
    camThread->setObjectName("Camera Thread");
    camera->moveToThread(camThread);
    connect(camThread, &QThread::started, camera, &Camera::run);
    connect(camThread, &QThread::finished, camera, &QObject::deleteLater);
    connect(camera, &Camera::cameraMessage, this, &LogisticAgent::message);
    connect(camera, &Camera::sendImage, this, &LogisticAgent::receiveImage);
    connect(camera, &Camera::sendDetectedClass, this, &LogisticAgent::receiveDetectedClass);
    connect(camera, &Camera::sendDetectedAmount, loop, [&](int amount) {
        if(amount > detectedAmounts || amount < detectedAmounts) {
            this->detectedAmounts = amount;
            if (maxDetectedAmount < detectedAmounts) {
                this->maxDetectedAmount = amount;
                emit updateMaterialList(QString("Bipolarzelle"), maxDetectedAmount);
            }
        }
        loop->quit();
    });
    connect(camera, &Camera::isInitialized, [&](bool initialized) {
        this->camInitialized = initialized;
    });
    connect(camera, &Camera::isActive, [&](bool active) {
        this->camActive = active;
    });
    connect(this, &LogisticAgent::startCamera, camera, &Camera::startCamera);
    connect(this, &LogisticAgent::stopCamera, camera, &Camera::stopCamera);
    connect(this, &LogisticAgent::shootImage, camera, &Camera::shootImage);
    connect(this, &LogisticAgent::stopSingleImg, camera, &Camera::stopSingleImg);

    /** RFID */
    rfid = new RFID();
    rfidThread = new QThread(this);
    rfidThread->setObjectName("RFID Thread");
    rfid->moveToThread(rfidThread);
    connect(rfidThread, &QThread::started, rfid, &RFID::run);
    connect(rfidThread, &QThread::finished, rfid, &QObject::deleteLater);
    connect(rfid, &RFID::rfidMessage, this, &LogisticAgent::message);
    connect(rfid, &RFID::isInitialized, [&](bool initialized) {
        this->rfidInitialized = initialized;
    });
    connect(rfid, &RFID::isActive, [&](bool active) { 
        this->rfidActive = active;
    });
    connect(rfid, &RFID::inShelf, [&](bool inShelf, int number) { 
        this->inShelf = inShelf;
        this->shelfNumber = number;

        if(inShelf) {
            this->rfidActive = false;
        } else {
            this->rfidActive = false;
        }
    });
    connect(this, &LogisticAgent::startRFID, rfid, &RFID::startRFID);
    connect(this, &LogisticAgent::stopRFID, rfid, &RFID::stopRFID);
    
    /** LOADCELL */
    loadCell = new LoadCell();
    loadCellThread = new QThread(this);
    loadCellThread->setObjectName("LoadCell Thread");
    loadCell->moveToThread(loadCellThread);
    connect(loadCellThread, &QThread::started, loadCell, &LoadCell::run);
    connect(loadCellThread, &QThread::finished, loadCell, &QObject::deleteLater);
    connect(loadCell, &LoadCell::loadcellMessage, this, &LogisticAgent::message);
    connect(loadCell, &LoadCell::isInitialized, [&](bool initialized) { 
        this->loadcellInitialized = initialized;
    });
    connect(loadCell, &LoadCell::isActive, [&](bool active) {
        this->loadcellActive = active; 
    });
    connect(loadCell, &LoadCell::loadCellValue, [&](double value) {
        this->currentLoadCell = value;
    });
    connect(this, &LogisticAgent::startLoadCell, loadCell, &LoadCell::startTimer);
    connect(this, &LogisticAgent::stopLoadCell, loadCell, &LoadCell::stopLoadCell);
    connect(this, &LogisticAgent::startLoadCellOnce, loadCell, &LoadCell::readLoadCellOnce);
    connect(this, &LogisticAgent::setShelf, loadCell, &LoadCell::setShelf);
    
    /** DATABASEHANDLER */
    dbHandler = new DatabaseHandler();
    dbHandler->connect();
    connect(dbHandler, &DatabaseHandler::statusMessage, this, &LogisticAgent::message);

    /** PREDICTION MODULE */
    predModule = new PredictionModule();
    connect(predModule, &PredictionModule::message, this, &LogisticAgent::message);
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
    delete dbHandler;
}

void LogisticAgent::run() {
    if(!agentActive) {
        emit agentMessage("Starting logistic agent...");
        agentActive = true;
        QTimer::singleShot(0, this, &LogisticAgent::startUpdating);
    }  
}

void LogisticAgent::startUpdating() {  
    switch (agentState) {

        case AgentState::IDLE:
            emit sendAgentState(QString("IDLE"));
            executeIdleState();
            break;

        case AgentState::SCANNING:
            emit sendAgentState(QString("SCANNING"));
            executeScanningState();
            break;
    
        case AgentState::PROCESSING:
            emit sendAgentState(QString("PROCESSING"));
            executeProcessingState();
            break;

        case AgentState::DONE:
            emit sendAgentState(QString("DONE"));
            executeDoneState();
            break;

        case AgentState::FAILED:
            emit sendAgentState(QString("FAILED"));
            executeErrorState();
            break;

        default:
            std::cerr << "INVALID STATE!" << std::endl;
            break;
    }
    //singleShots intervals
    if(agentActive) {
        int nextInterval = 3000;
        if (agentState == AgentState::IDLE) nextInterval = 3000;
        else if (agentState == AgentState::SCANNING) nextInterval = 3000;
        else if (agentState == AgentState::PROCESSING) nextInterval = 3000;
        else nextInterval = 3000;
        QTimer::singleShot(nextInterval, this, &LogisticAgent::startUpdating);
    }
}

void LogisticAgent::executeIdleState() {
    stateResponse = false;
    //printStatus("Idle State");
    if(mutex.try_lock()) {
        if(!camInitialized) {
            std::cout << "STARTING CAMERA" << std::endl;
            camThread->start();
        }
        if(!rfidInitialized) {
            std::cout << "STARTING RFID" << std::endl;
            rfidThread->start();
        }            
        if(!loadcellInitialized){
            std::cout << "STARTING LOADCELL" << std::endl;
            loadCellThread->start();
        }
        
        if(camInitialized && rfidInitialized && loadcellInitialized) {
            std::cout << "Camera, RFID and LoadCell is initialized" << std::endl;
            nextState = AgentState::SCANNING;        
            emit startLoadCellOnce();
            std::cout << "Received current loadcell value: " << currentLoadCell << std::endl;
        } else {
            nextState = AgentState::IDLE;
            emit agentMessage("Sensors not initialized, retrying..." + QString::number(idleTry)); 
            std::cout << "Sensors not initialized, retrying ..." << std::endl;
            
            std::cout << std::boolalpha << "camInitialized: " << camInitialized << std::endl
            << "rfidInitialized: " <<  rfidInitialized
            << "loadcellInitialized: " <<  loadcellInitialized << std::endl;
            
            if(idleTry >= MAX_TRIES) {
                nextState = AgentState::FAILED;
                idleTry = 0;
            } else {
                idleTry++;
            }
        }
        mutex.unlock();
    }
    agentState = nextState;
}

void LogisticAgent::executeScanningState() {
    currentStockAmount = dbHandler->getDataFromTable<int>("materials","stock_amount").at(0);
    refLoadCell = currentLoadCell;
    if(mutex.try_lock()) {
        emit shootImage();
        if(detectedAmounts > 0 ) {
            emit updateMaterialList(QString("Bipolarzelle"), maxDetectedAmount);
            nextState = AgentState::PROCESSING;
            emit stopSingleImg();
        } else {
            emit agentMessage("Nothing detected scanning in 5 seconds again!");
            nextState = AgentState::SCANNING;
        }
        mutex.unlock();
    }
    agentState = nextState;
}

void LogisticAgent::executeProcessingState() {
    //KRITISCHER PFAD - Einsatz von MUTEX
    if(mutex.try_lock()) {
        if(!camActive) emit startCamera();
        // READING RFID UNTIL BOX IS PLACED IN SHELF
        if(!rfidActive) {
            scanningForBox();
        }
        if(inShelf) {
            std::cout << "Detected amounts: " << detectedAmounts << std::endl;
            if(detectedAmounts == 0) {
            std::cout << "Alle materialien wurden entfernt, starte Waegezellen" << std::endl;
            std::cout << "Starte mit den Waegezellen" << std::endl;
            emit setShelf(shelfNumber);
            emit startLoadCell();
            if(determineStockMovement()) {
                printStatus("Processing DONE");
                nextState = AgentState::DONE;
            } else {
                std::cout << "Stock movement not detected" << std::endl; 
                nextState = AgentState::PROCESSING;
            }
            } else { std::cout << "Warte bis alle Materialien entfernt wurden" << std::endl;}
        } else {
            std::cout << std::boolalpha << "Box not in shelf: " << inShelf << std::endl;
            nextState = AgentState::PROCESSING;
        }   
        mutex.unlock();
    }
    agentState = nextState;
}

void LogisticAgent::executeDoneState() {
    emit agentMessage("PROCESS FINISHED SUCCESSFULLY!");
    emit agentMessage("RESETTING PROGRESS AND STATE BACK TO IDLE ...");
    resetSensors();
    nextState = AgentState::IDLE;
    agentState = nextState;
}

void LogisticAgent::executeErrorState() {
    stateResponse = false;
    std::cerr << "STOPPING AGENT, PLEASE RESTART SYSTEM" << std::endl;
    stopAgent = true;
    //CURRENTLY STUCK IN ERROR STATE NO RECOVER
}

int LogisticAgent::scanningForBox() {
    qDebug() << "RFID is starting...";    
    emit startRFID();
    return 0;
}

bool LogisticAgent::determineStockMovement() {
    std::cout << "Get current Loadcell: " << currentLoadCell << std::endl << "Previous Loadcell: " << refLoadCell << std::endl;
    try {
        if(currentLoadCell > refLoadCell + LOADCELL_DEVIATION) {
            emit agentMessage("Material has been added to the box");
            dbHandler->updateStockAmount("materials", detectedClassID, detectedAmounts);
            return true;
        } else if(currentLoadCell < refLoadCell - LOADCELL_DEVIATION) {
            emit agentMessage("Material has been removed from the box");
            dbHandler->addStockMovement("stock_movements", detectedClassID, detectedAmounts, 1);
            for(int i = 7; i > 0; i--) predModule->pushToList(static_cast<float>(dbHandler->getLagData(i)));
            predModule->predictShortage(30, currentStockAmount);
            return true;
        } else {
            emit agentMessage("No change in loadcell value");
            return false;
        }
    } catch(const std::exception& e) {
        std::cerr << "Error occured: " << e.what() << "!" << std::endl;
        return false;
    }
}

void LogisticAgent::message(QString msg) {
    emit agentMessage(msg);
}

void LogisticAgent::receiveImage(const QImage &img) {
    emit sendImage(img);
}

void LogisticAgent::receiveDetectedClass(int classID) {
    detectedClassID = classID;
    std::string materialName = std::get<0>(materialMap[classID]);
}

void LogisticAgent::loadMaterialMap() {
    std::ifstream file("../resources/classes.txt");
    if(!file.is_open()) {
        std::cerr << "Could not open material file!" << std::endl;
        return;
    }
    std::string line;
    int id = 0;
    while(std::getline(file, line)) {
        std::cout << "Loaded Material: " << line << " with ID: " << id << std::endl;
        materialMap[id] = std::make_tuple(line,0);
        id++;
    }
    file.close();
}

void LogisticAgent::resetSensors() {
    std::cout << "Sending emit stopCamera()" << std::endl;
    emit stopCamera();
    std::cout << "Sending emit stopRFID()" << std::endl;
    emit stopRFID();
    std::cout << "Sending emit stopLoadCell()" << std::endl;
    emit stopLoadCell();
    camActive = false;
    rfidActive = false;
    loadcellActive = false;
    inShelf = false;
    refLoadCell = currentLoadCell;
}

void LogisticAgent::printStatus(const char* state) {
    std::cout << std::boolalpha
    << "Sensor and variable status " << state << std::endl
    << "================================" << std::endl 
    << "Camera active: " << camActive << std::endl
    << "RFID active: " << rfidActive << std::endl
    << "LoadCell active: " << loadcellActive << std::endl
    << "InShelf: " << inShelf << std::endl
    << "Detected Amounts: " << detectedAmounts << std::endl
    << "CamInitialized: " << camInitialized << std::endl
    << "RFIDInitialized: " << rfidInitialized << std::endl
    << "loadCellInitialized: " << loadcellInitialized << std::endl
    << "currentLoadCell: " << currentLoadCell << std::endl
    << "prevLoadCell: " << refLoadCell << std::endl
    << "================================" << std::endl;
}

void LogisticAgent::stopAgentSlot() {
    stopAgent = true;
}