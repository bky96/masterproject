#pragma once

#include <chrono>

#include <QApplication>
#include <QMainWindow>

//LOCAL INCLUDES
#include "camera.hpp"
#include "rfid.hpp"
#include "loadcell.hpp"
#include "inventorymanager.hpp"
#include "databasehandler.hpp"
#include "worker.hpp"
#include "graphicsview.hpp"
#include "material.hpp"

QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    QThread *camThread, *mainThread;
    QImage videoPlayerImage;

    Ui::MainWindow *ui;
    Camera *camera;
    RFID *rfid;
    LoadCell *loadCell;
    InventoryManager *invManager;
    DatabaseHandler *dbHandler;
    Worker *worker;
    GraphicsWindow *graphicsview;
    std::vector<Material> materialList;
    
    bool camRunning = false;
    bool camInitialized = false;

public slots:
    void startStopCamera_clicked();
    void addStockToInventory();
    void removeStockFromInventory();
    void checkStock_clicked();
    void consumptionCurve_clicked();
    void showStatusMessage(QString);
    void receiveImage(QImage*);

signals:
    void startCamera();
    void stopCamera();

};
