#ifndef LOGISTICAGENT_HPP
#define LOGISTICAGENT_HPP

#include <iostream>

#include <QThread>
#include <QString>
#include <QImage>
#include <QMutex>

#include "camera.hpp"
#include "rfid.hpp"
#include "loadcell.hpp"
#include "inventorymanager.hpp"
#include "databasehandler.hpp"

#define MAX_TRIES 10

enum class AgentState {
    IDLE,
    SCANNING,
    PROCESSING,
    ERROR
};

/**
 * @brief LogisticAgent class 
 */
class LogisticAgent : public QThread {
    Q_OBJECT

private:
    AgentState currentState;
    Camera *camera;
    RFID *rfid;
    LoadCell *loadCell;
    QThread *camThread, *rfidThread, *loadCellThread;
    QMutex mutex;

    int idleTry;

    int detectedAmounts;
    bool agentActive, camActive, rfidActive, loadcellActive;
    bool stopAgent, responseState, inShelf;
    bool camInitialized, rfidInitialized, loadcellInitialized; 
    
    double currentLoadCell, prevLoadCell;

    bool executeIdleState();
    bool executeScanningState();
    bool executeProcessingState();
    bool executeErrorState();

public:
    /** @brief Constructs a Agent */
    LogisticAgent(QObject* parent = nullptr);

    /** @brief Destroys the Agent */
    ~LogisticAgent();

    void startUpdating();

    void run() override;

public slots:
    void sensorMessage(QString msg);
    void receiveImage(QImage *img);
    void receiveDetection(int amount);
    
signals:
    void sendAgentState(QString);
    void agentMessage(QString);
    void sendImage(QImage *img);
    void startConsumingRFID(const std::string& exitMessage);
    void startConsumingLoadCell(const std::string& exitMessage);
    void startConsumingOnce();
    void startCamera();
    void stopCamera();
    void stopConsumingRFID();
    void stopConsumingLoadCell();
    void shootImage();
};

#endif // LOGISTICAGENT_HPP