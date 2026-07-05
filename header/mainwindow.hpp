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

/**
 * @brief Hauptfenster der Software
 */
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

public:
    /**
     * Konstruktor
     */
    explicit MainWindow(QWidget *parent = nullptr);

    /**
     * Destruktor
     */
    ~MainWindow();

public slots:
    /**
     * @brief Auf Taste Bestand anzeigen geklickt
     */
    void checkStock_clicked();

    /**
     * @brief auf Verbrauchskennlinie anzeigen geklickt
     */
    void consumptionCurve_clicked();

    /**
     * @brief System Nachrichten im Fenster anzeigen
     * @param QString Nachricht
     */
    void showStatusMessage(QString);

    /**
     * @brief Bild von der Kamera in der GUI anzeigen
     * @param QImage Kamerabild
     */
    void displayImage(const QImage&);

    /**
     * @brief Den Agentenstatus auf der GUI anzeigen
     * @param QString Status
     */
    void updateAgentState(QString);

    /**
     * @brief Erkannte Objekte in der Materialliste anzeigen
     * @param QString Materialname
     * @param int Anzahl
     */
    void updateMaterialList(QString, int);

signals:

    /**
     * @brief Signal um den Lageragenten zu stoppen
     */
    void stopAgentSignal();
};
