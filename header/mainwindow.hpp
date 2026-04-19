#pragma once

#include <chrono>

#include <QApplication>
#include <QImage>
#include <QMainWindow>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QThread>

//LOCAL INCLUDES
#include "logisticagent.hpp"
#include "databasehandler.hpp"
#include "graphicsview.hpp"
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
    QString statusMessage, prevStatusMessage;
    QImage videoPlayerImage;
    
    Ui::MainWindow *ui;
    LogisticAgent* agent;
    DatabaseHandler *dbHandler;
    GraphicsWindow *graphicsview;
    PredictionModule *predModule;
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void checkStock_clicked();
    void consumptionCurve_clicked();
    void showStatusMessage(QString);
    void displayImage(const QImage&);
    void updateAgentState(QString);
    void updateMaterialList(QString, int);

signals:
    void stopAgentSignal();
};
