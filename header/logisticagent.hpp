#ifndef LOGISTICAGENT_HPP
#define LOGISTICAGENT_HPP

#include <iostream>
#include <string>
#include <map>
#include <tuple>
#include <fstream>
#include <atomic>

#include <QThread>
#include <QTimer>
#include <QString>
#include <QImage>
#include <QMutex>

#include <QEventLoop>

#include "camera.hpp"
#include "rfid.hpp"
#include "loadcell.hpp"
#include "databasehandler.hpp"
#include "predictionmodule.hpp"

#define MAX_TRIES 10
#define LOADCELL_DEVIATION 5 //Gewichtabweichung von 5g

enum class AgentState {
    IDLE,
    SCANNING,
    PROCESSING,
    DONE,
    FAILED
};

/**
 * @brief LogisticAgent class 
 */
class LogisticAgent : public QObject {
    Q_OBJECT

private:
    //SENSOREN
    Camera *camera = nullptr;
    RFID *rfid = nullptr;
    LoadCell *loadCell = nullptr;
    //DATENBANK
    DatabaseHandler *dbHandler = nullptr;
    //VORHERSAGEMODELL
    PredictionModule *predModule = nullptr;

    //INITIAL ZUSTAND DES AGENTEN
    AgentState agentState = AgentState::IDLE;
    AgentState nextState = AgentState::IDLE;
    
    //THREADHANDLING
    QThread *camThread = nullptr; 
    QThread *rfidThread = nullptr; 
    QThread *loadCellThread = nullptr;
    QTimer *updateTimer = nullptr;
    QEventLoop *loop = nullptr;
    QMutex mutex;

    int agentExecution = 0;
    int idleTry = 0;
    int detectedAmounts = 0;
    int detectedClassID = 0;
    int shelfNumber = 0;
    int maxDetectedAmount = 0;

    bool stateResponse = false;

    double refLoadCell = 0.0;
    double currentLoadCell = 0.0; 

    int currentStockAmount;

    std::atomic<bool> inShelf = false;
    std::atomic<bool> agentActive = false;
    std::atomic<bool> stopAgent = false;
    std::atomic<bool> camActive = false; 
    std::atomic<bool> camInitialized = false;
    std::atomic<bool> rfidActive = false;
    std::atomic<bool> rfidInitialized = false;    
    std::atomic<bool> loadcellActive = false;
    std::atomic<bool> loadcellInitialized = false;
    std::atomic<bool> responseState = false;

    std::map<int, std::tuple<std::string, int>> materialMap;

    /**
     * @brief Feststellen ob Lager entnahme oder Zunahme stattfand
     */
    bool determineStockMovement();

    /**
     * @brief 
     */
    void loadMaterialMap();
    void printStatus(const char* state);

    /**
     * @brief IDLE Zustand ausfuehren
     */
    void executeIdleState();

    /**
     * @brief SCANNING zustand ausfuehren
     */
    void executeScanningState();

    /**
     * @brief PROCESSING Zustand ausfuehren
     */
    void executeProcessingState();

    /**
     * @brief Nach Bipolarkiste scannen
     */
    int scanningForBox();

    /**
     * @brief DONE Zustand ausfuehren
     */
    void executeDoneState();

    /**
     * @brief ERRO Zustand ausfuehren
     */
    void executeErrorState();

public:
    /** @brief Constructs a Agent */
    LogisticAgent(QObject* parent = nullptr);

    /** @brief Destroys the Agent */
    ~LogisticAgent();

    /**
     * @brief (UPDATE STATE) Routine
     */
    void startUpdating();

    /**
     * @brief Startet den AGENT THREAD 
     * */
    void run();

    /**
     * @brief Sensoren
     */
    void resetSensors();

public slots:
    /**
     * @brief Nachrichten von Sensoren erhalten 
     * @param msg Sensor Nachricht
     */
    void message(QString msg);

    /**
     * @brief Bild von der Kamera erhalten
     * @param QImage& Bildsignal von Kamera Klasse
     */
    void receiveImage(const QImage&);
    
    /**
     * @brief Objektklasse erhalten
     * @param classID ID der Klasse
     */
    void receiveDetectedClass(int classID);
    
    /**
     * @brief AGENT stoppen
     */
    void stopAgentSlot();

signals:
    /**
     * @brief Material1
     */
    void updateMaterialList(QString, int);
    /**
     * @brief Den Agentenstatus senden
     * @param QString Agenten status
     */
    void sendAgentState(QString);
    /**
     * @brief Agenten Nachricht senden
     * @param QString Agenten Nachricht
     */
    void agentMessage(QString);
    /**
     * @brief Kamerabild an die GUI uebertragen
     * @param QImage Kamerabild
     */
    void sendImage(const QImage&);
    
    //// START STOP ROUTINEN FUER DIE jeweiligen Sensoren
    void startRFID();
    void stopRFID();
    void shootImage();
    void stopSingleImg();
    void startCamera();
    void stopCamera();
    void startLoadCell();
    void startLoadCellOnce();
    void stopLoadCell();

    /** 
    * @brief Fach der Bipolarkiste
    * @param int Fachnummer
    */
    void setShelf(int);
};

#endif // LOGISTICAGENT_HPP