#include "mainwindow.hpp"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QThread::currentThread()->setObjectName("Main Thread");
    
    /**
     * CAMERA
     */
    camThread = new QThread();
    camThread->setObjectName("Camera Thread");
    camera = new Camera();
    camera->moveToThread(camThread);
    camThread->start();
    connect(camThread, &QThread::finished, camera, &QThread::quit);

    connect(camera, SIGNAL(statusMessage(QString)), this, SLOT(showStatusMessage(QString)));
    connect(camera, SIGNAL(sendImage(QImage*)), this, SLOT(receiveImage(QImage*)));
    connect(camera, &Camera::initialized, [=](bool initialized){
        this->camInitialized = initialized;
    });
    connect(ui->pB_startStopCam, &QPushButton::clicked, this, &MainWindow::on_startStopCamera_clicked);
    connect(this, SIGNAL(startCamera()), camera, SLOT(startCamera()));
    connect(this, SIGNAL(stopCamera()), camera, SLOT(stopCamera()));

    /**
     * DATABASE HANDLER
     */
    dbHandler = new DatabaseHandler();
    dbHandler->connect();
    connect(dbHandler, SIGNAL(statusMessage(QString)), this, SLOT(showStatusMessage(QString)));


    connect(ui->pB_checkStock, &QPushButton::clicked, this, &MainWindow::on_checkStock_clicked);
    connect(ui->pB_consumptionCurve, &QPushButton::clicked, this, &MainWindow::on_consumptionCurve_clicked);
    connect(ui->pB_addStock, &QPushButton::clicked, this, &MainWindow::addStockToInventory);
    connect(ui->pB_removeStock, &QPushButton::clicked, this, &MainWindow::removeStockFromInventory);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete camera;
    camThread->quit();
    QThread::currentThread()->wait(5000);
    delete dbHandler;

    //delete rfid;
    //delete loadCell;
    //delete invManager;
    //delete dbHandler;
    //delete worker;
}

void MainWindow::on_startStopCamera_clicked()
{
    if(!camInitialized)
    {
        camera->start();
    }
    else
    {
        if(!camRunning) 
        {
            ui->pB_startStopCam->setText("Stop Camera");
            camRunning = true;
            emit startCamera();
        } 
        else
        {
            ui->pB_startStopCam->setText("Start Camera");
            camRunning = false;
            emit stopCamera();
        }
    }
}
void MainWindow::addStockToInventory()
{
    showStatusMessage("Add stock clicked");
    dbHandler->addAmountToMaterial("stock_movements", 1, 10, 1);
}

void MainWindow::removeStockFromInventory()
{
    showStatusMessage("Remove stock clicked");
    dbHandler->removeAmountFromMaterial("stock_movements", 1, 5, 1);
}

void MainWindow::on_checkStock_clicked()
{
    showStatusMessage("Check stock clicked");
    dbHandler->printTable("materials", {"id", "name", "stock_amount"});
}

void MainWindow::on_consumptionCurve_clicked()
{
    showStatusMessage("Consumption curve clicked");
}

void MainWindow::showStatusMessage(QString msg) 
{
    QString str = " => " + msg;
    ui->tE_statusMessage->appendPlainText(str);
}

void MainWindow::receiveImage(QImage* img)
{
    if(!img->isNull())
    {
        videoPlayerImage = *img;
        ui->label_Videoplayer->setPixmap(QPixmap::fromImage(videoPlayerImage).scaled(ui->label_Videoplayer->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    } else
    {
        showStatusMessage("Received no image!");
    }
}