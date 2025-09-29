#include "mainwindow.hpp"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QThread::currentThread()->setObjectName("Main Thread");
    /**
     * CAMERA FUNCTIONS
     */
    QThread* camThread = new QThread();
    camThread->setObjectName("Camera Thread");
    camera = new Camera();
    camera->moveToThread(camThread);
    camThread->start();
    connect(camThread, &QThread::finished, camera, &QObject::deleteLater);

    connect(camera, SIGNAL(statusMessage(QString)), this, SLOT(showStatusMessage(QString)));
    connect(ui->pB_startStopCam, &QPushButton::clicked, this, &MainWindow::on_startStopCamera_clicked);
    connect(camera, SIGNAL(sendImage(QImage*)), this, SLOT(receiveImage(QImage*)));
    connect(this, SIGNAL(startCamera()), camera, SLOT(startCamera()));
    connect(this, SIGNAL(stopCamera()), camera, SLOT(stopCamera()));
}

MainWindow::~MainWindow()
{
    delete ui;
    delete camera;
    //delete rfid;
    //delete loadCell;
    //delete invManager;
    //delete dbHandler;
    //delete worker;
}

void MainWindow::on_startStopCamera_clicked()
{
    if(!camera->getIsCamInitialized())
    {
        camera->start();
    }
    if(!camRunning) 
    {
        ui->pB_startStopCam->setText("Stop Camera");
        camRunning = true;
        emit startCamera();
    } else 
    {
        ui->pB_startStopCam->setText("Start Camera");
        camRunning = false;
        emit stopCamera();
    }
}

void MainWindow::on_addStock_clicked()
{

}

void MainWindow::on_removeStock_clicked()
{

}

void MainWindow::on_checkStock_clicked()
{

}

void MainWindow::on_consumptionCurve_clicked()
{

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