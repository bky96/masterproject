#include "mainwindow.hpp"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
        
    ui->setupUi(this);
    QThread::currentThread()->setObjectName("Main Thread");
    connect(ui->pB_checkStock, &QPushButton::clicked, this, &MainWindow::checkStock_clicked);
    connect(ui->pB_consumptionCurve, &QPushButton::clicked, this, &MainWindow::consumptionCurve_clicked);
    connect(ui->pB_addStock, &QPushButton::clicked, this, &MainWindow::addStockToInventory);
    connect(ui->pB_removeStock, &QPushButton::clicked, this, &MainWindow::removeStockFromInventory);

    /** CAMERA */
    camThread = new QThread();
    camThread->setObjectName("Camera Thread");
    camera = new Camera();
    camera->moveToThread(camThread);
    camThread->start();
    connect(camThread, &QThread::finished, camera, &QThread::quit);

    connect(camera, SIGNAL(cameraMessage(QString)), this, SLOT(showStatusMessage(QString)));
    connect(camera, SIGNAL(sendImage(QImage*)), this, SLOT(receiveImage(QImage*)));
    connect(camera, &Camera::initialized, [=](bool initialized){
        this->camInitialized = initialized;
    });
    connect(ui->pB_startStopCam, &QPushButton::clicked, this, &MainWindow::startStopCamera_clicked);
    connect(this, SIGNAL(startCamera()), camera, SLOT(startCamera()));
    connect(this, SIGNAL(stopCamera()), camera, SLOT(stopCamera()));

    /** DATABASE HANDLER */
    dbHandler = new DatabaseHandler();
    dbHandler->connect();
    connect(dbHandler, SIGNAL(statusMessage(QString)), this, SLOT(showStatusMessage(QString)));

    /**
     * GRAPHICS VIEW
     */
    graphicsview = new GraphicsWindow(this);

    /** RFID */
    rfidThread = new QThread();
    rfidThread->setObjectName("RFID Thread");
    rfid = new RFID();
    rfid->moveToThread(rfidThread);
    rfidThread->start();
    rfid->start();
    connect(rfid, SIGNAL(rfidMessage(QString)), this, SLOT(showStatusMessage(QString)));

    /** LOADCELL */
    loadCellThread = new QThread();
    loadCellThread->setObjectName("LoadCell Thread");
    loadCell = new LoadCell();
    loadCell->moveToThread(loadCellThread);
    loadCellThread->start();
    loadCell->start();
    connect(loadCell, SIGNAL(loadcellMessage(QString)), this, SLOT(showStatusMessage(QString)));
}

MainWindow::~MainWindow() {
    delete ui;
    delete camera;
    if(camThread->isRunning()){
        camThread->quit();
        QThread::currentThread()->wait(5000);
    }
    delete rfid;
    delete loadCell;
    delete dbHandler;
    delete graphicsview;
    
    //delete invManager;
    //delete dbHandler;
    //delete worker;
}

void MainWindow::startStopCamera_clicked() {
    if(!camInitialized) {
        camera->start();
    } else {
        if(!camRunning) {
            ui->pB_startStopCam->setText("Stop Camera");
            camRunning = true;
            emit startCamera();
        } else {
            ui->pB_startStopCam->setText("Start Camera");
            camRunning = false;
            emit stopCamera();
        }
    }
}

void MainWindow::addStockToInventory() {
    if(dbHandler->isConnected()) {
        showStatusMessage("Add stock clicked");
        dbHandler->updateStockAmount("stock_movements", 1, 1, 1);
    } else {
        showStatusMessage("Establish a connection to the database first.");
    }
}

void MainWindow::removeStockFromInventory() {
    if(dbHandler->isConnected()) {
        showStatusMessage("Remove stock clicked");
        dbHandler->updateStockAmount("stock_movements", 1, -1, 1);
    } else {
        showStatusMessage("Establish a connection to the database first.");
    }
}

void MainWindow::checkStock_clicked() {
    if(dbHandler->isConnected()) {
        showStatusMessage("Check stock clicked");
        dbHandler->addMaterialToList("stock_movements");
        dbHandler->printTable("materials", {"id", "name", "stock_amount"});
    } else {
        showStatusMessage("Establish a connection to the database first.");
    }
}

void MainWindow::consumptionCurve_clicked() {
    if(dbHandler->isConnected()) {
        showStatusMessage("Consumption curve clicked");
        dbHandler->writeToCSV("stock_movements");
        graphicsview->show();
        graphicsview->displayChart(dbHandler);
    } else {
        showStatusMessage("Establish a connection to the database first.");
    }
}

void MainWindow::showStatusMessage(QString msg) {
    QString str = " => " + msg;
    ui->tE_statusMessage->appendPlainText(str);
}

void MainWindow::receiveImage(QImage* img) {
    if(!img->isNull()) {
        videoPlayerImage = *img;
        ui->label_Videoplayer->setPixmap(QPixmap::fromImage(videoPlayerImage).scaled(ui->label_Videoplayer->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    } else {
        showStatusMessage("Received no image!");
    }
}