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

    bool camActive, camInitialized, responseState, rfidActive, loadcellActive;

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
    
signals:
    void agentMessage(QString);
    void sendImage(QImage *img);
};

#endif // LOGISTICAGENT_HPP