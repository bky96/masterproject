#ifndef LOGISTICAGENT_HPP
#define LOGISTICAGENT_HPP

#include <iostream>

#include <QThread>
#include <QString>
#include <QImage>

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
    
    QImage videoPlayerImage;

    bool camRunning;
    bool camInitialized;

public:
    /** @brief Constructs a Agent */
    LogisticAgent(QObject* parent = nullptr);

    /** @brief Destroys the Agent */
    ~LogisticAgent();

    void updateState();

public slots:
    void sensorMessage(QString msg);
    
signals:
    void agentMessage(QString);
};

#endif // LOGISTICAGENT_HPP