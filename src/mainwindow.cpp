#include "mainwindow.hpp"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
        
    /** UI */
    ui->setupUi(this);
    QThread::currentThread()->setObjectName("Main Thread");
    connect(ui->pB_checkStock, &QPushButton::clicked, this, &MainWindow::checkStock_clicked);
    connect(ui->pB_consumptionCurve, &QPushButton::clicked, this, &MainWindow::consumptionCurve_clicked);
    
    /** LOGISTIC AGENT */
    agent = new LogisticAgent();
    agentThread = new QThread(this);
    agentThread->setObjectName("Agent Thread");
    agent->moveToThread(agentThread);
    connect(agentThread, &QThread::started, agent, &LogisticAgent::run);
    connect(agentThread, &QThread::finished, agent, &QObject::deleteLater);
    connect(agent, &LogisticAgent::agentMessage, this, &MainWindow::showStatusMessage);
    connect(agent, &LogisticAgent::sendImage, this, &MainWindow::displayImage);
    connect(agent, &LogisticAgent::sendAgentState, this, &MainWindow::updateAgentState);
    connect(agent, &LogisticAgent::updateMaterialList, this, &MainWindow::updateMaterialList);
    connect(this, &MainWindow::stopAgentSignal, agent, &LogisticAgent::stopAgentSlot);
    

    /** DATABASE HANDLER */
    dbHandler = new DatabaseHandler();
    dbHandler->connect();
    connect(dbHandler, SIGNAL(statusMessage(QString)), this, SLOT(showStatusMessage(QString)));

    /* GRAPHICS VIEW */
    graphicsview = new GraphicsWindow(this);

    /* PREDICTION MODULE */
    //predModule = new PredictionModule(this);
    //predModule->predictDemand(31);
    //predModule->predictObtains(31);

    // START WAREHOUSE AGENTs
    agentThread->start(QThread::TimeCriticalPriority);
}

MainWindow::~MainWindow() {
    emit stopAgentSignal();
    agentThread->quit();
    if(!agentThread->wait(5000)) {
        agentThread->terminate();
    }
    delete dbHandler;
    delete graphicsview;
    delete ui;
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
    statusMessage = msg;
    if(statusMessage != prevStatusMessage) {
        ui->tE_statusMessage->appendPlainText(statusMessage);
        prevStatusMessage = statusMessage;
    }
}

void MainWindow::displayImage(const QImage &img) {
    if(img.isNull()) {
        std::cerr << "Received null image!" << std::endl;
        return;
    }
    QImage scaledImage = img.scaled(
        ui->label_Videoplayer->size(),
        Qt::KeepAspectRatio,
        Qt::FastTransformation
    );

    ui->label_Videoplayer->setPixmap(QPixmap::fromImage(scaledImage));
}

void MainWindow::updateAgentState(QString state) {
    ui->label_AgentState->setText(QString("AgentState: " + state));
}

void MainWindow::updateMaterialList(QString material, int amount) {
    if(ui->tW_materialList->topLevelItemCount() == 0) {
        QTreeWidgetItem *item = new QTreeWidgetItem(
            ui->tW_materialList,
            QStringList() << material << QString::number(amount)
        );
    }
    for(int i = 0; i < ui->tW_materialList->topLevelItemCount(); i++) {
        QTreeWidgetItem *item = ui->tW_materialList->topLevelItem(i);
        if(item->text(0) == material) {
            item->setText(1, QString::number(amount));
        } else {
            item->setText(0,material);
            item->setText(1,QString::number(amount));
            return;
        }
    }
}

