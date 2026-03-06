#pragma once

#include <chrono>

#include <QApplication>
#include <QMainWindow>

//LOCAL INCLUDES
#include "camera.hpp"
#include "logisticagent.hpp"
#include "rfid.hpp"
#include "loadcell.hpp"
#include "databasehandler.hpp"
#include "worker.hpp"
#include "graphicsview.hpp"
#include "material.hpp"
#include "predictionmodule.hpp"

QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    QThread *mainThread, *agentThread;
    
    Ui::MainWindow *ui;
    LogisticAgent* agent;
    DatabaseHandler *dbHandler;
    GraphicsWindow *graphicsview;
    PredictionModule *predModule;

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void startStopCamera_clicked();
    void addStockToInventory();
    void removeStockFromInventory();
    void checkStock_clicked();
    void consumptionCurve_clicked();
    void showStatusMessage(QString);
    void displayImage(QImage*);

signals:

};
