#include "mainwindow.hpp"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
        
    /** UI */
    ui->setupUi(this);
    QThread::currentThread()->setObjectName("Main Thread");
    connect(ui->pB_checkStock, &QPushButton::clicked, this, &MainWindow::checkStock_clicked);
    connect(ui->pB_consumptionCurve, &QPushButton::clicked, this, &MainWindow::consumptionCurve_clicked);
    connect(ui->pB_addStock, &QPushButton::clicked, this, &MainWindow::addStockToInventory);
    connect(ui->pB_removeStock, &QPushButton::clicked, this, &MainWindow::removeStockFromInventory);

    /** LOGISTIC AGENT */
    agent = new LogisticAgent();
    agentThread = new QThread();
    agentThread->setObjectName("Agent Thread");
    agent->moveToThread(agentThread);
    connect(agentThread, &QThread::finished, agent, &QThread::quit);
    connect(agent, SIGNAL(agentMessage(QString)), this, SLOT(showStatusMessage(QString)));
    connect(agent, SIGNAL(sendImage(QImage*)), this, SLOT(displayImage(QImage*)));
    agentThread->start();

    /** DATABASE HANDLER */
    dbHandler = new DatabaseHandler();
    dbHandler->connect();
    connect(dbHandler, SIGNAL(statusMessage(QString)), this, SLOT(showStatusMessage(QString)));

    /* GRAPHICS VIEW */
    graphicsview = new GraphicsWindow(this);

    // START WAREHOUSE AGENT
    agent->start();
}

MainWindow::~MainWindow() {
    agentThread->quit();
    agentThread->wait();
    delete agent;
    delete dbHandler;
    delete graphicsview;
    delete ui;
}

 void MainWindow::startStopCamera_clicked() {
//     if(!camInitialized) {
//         camera->start();
//     } else {
//         if(!camRunning) {
//             ui->pB_startStopCam->setText("Stop Camera");
//             camRunning = true;
//             emit startCamera();
//         } else {
//             ui->pB_startStopCam->setText("Start Camera");
//             camRunning = false;
//             emit stopCamera();
//         }
//     }
 }

 void MainWindow::addStockToInventory() {
//     if(dbHandler->isConnected()) {
//         showStatusMessage("Add stock clicked");
//         dbHandler->updateStockAmount("stock_movements", 1, 1, 1);
//     } else {
//         showStatusMessage("Establish a connection to the database first.");
//     }
 }

 void MainWindow::removeStockFromInventory() {
//     if(dbHandler->isConnected()) {
//         showStatusMessage("Remove stock clicked");
//         dbHandler->updateStockAmount("stock_movements", 1, -1, 1);
//     } else {
//         showStatusMessage("Establish a connection to the database first.");
//     }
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
    QString str = msg;
    ui->tE_statusMessage->appendPlainText(str);
}

void MainWindow::displayImage(QImage* img) {
    if(!img->isNull()) {
        videoPlayerImage = *img;
        ui->label_Videoplayer->setPixmap(QPixmap::fromImage(videoPlayerImage).scaled(ui->label_Videoplayer->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    } else {
        showStatusMessage("Received no image!");
    }
}