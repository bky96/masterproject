#include <QApplication>
#include <QMainWindow>

//LOCAL INCLUDES
#include "camera.hpp"
#include "rfid.hpp"
#include "loadcell.hpp"
#include "inventorymanager.hpp"
#include "databasehandler.hpp"
#include "worker.hpp"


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
    
    bool camRunning = false;
    bool camInitialized = false;

public slots:
    void on_startStopCamera_clicked();
    void addStockToInventory();
    void removeStockFromInventory();
    void on_checkStock_clicked();
    void on_consumptionCurve_clicked();
    void showStatusMessage(QString);
    void receiveImage(QImage*);

signals:
    void startCamera();
    void stopCamera();

};
