#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <iostream>

#include <QObject>
#include <QTimer>
#include <QImage>
#include <QString>
#include <QMutex>
#include <QCoreApplication>

#include <pylon/PylonIncludes.h>
#include <GenApi/INodeMap.h>
#include <opencv4/opencv2/core.hpp>
#include <opencv4/opencv2/imgproc.hpp>
#include <opencv4/opencv2/opencv.hpp>
#include <opencv4/opencv2/imgcodecs.hpp>
#include <opencv4/opencv2/highgui.hpp>

#include "det/YOLO11.hpp"

#define CLASSES_FILE "../resources/classes.txt"
#define MODEL_FILE "../resources/yolov11n.onnx"

/**
 * @brief Kamera Klasse uebernimmt die Operationen der vorhandenen Basler Kamera
 */
class Camera : public QObject 
{
    Q_OBJECT
private:
    // Variable für die Objekterkennung
    YOLO11Detector* detector = nullptr;

    //Fuer Threadhandling in Qt
    QTimer *singleImg = nullptr;
    QTimer *startLive = nullptr;
    QMutex mutex;

    //Bildverarbeitung fuer Qt
    QImage img; 
    QImage detectedImg;
    
    //Kamerakonfigurationen
    Pylon::CInstantCamera* camera = nullptr;
    Pylon::CImageFormatConverter formatConverter = Pylon::CImageFormatConverter();
    Pylon::CPylonImage pylonImage = Pylon::CPylonImage();
    Pylon::CGrabResultPtr ptrGrabResult = Pylon::CGrabResultPtr();

    //Threadsichere Booleans
    std::atomic<bool> stopCam = false;
    std::atomic<bool> camActive = false;
    std::atomic<bool> isCamInitialized = false; 
    std::atomic<bool> initializeResponse = false;
    
    /**
     * @brief Aufsetzten der Basler Kamerakonfiguration
     * 
     * @param camera Kamera Variable
     */
    void setupCameraConfig(Pylon::CInstantCamera &camera);

public:
    /**
     * @brief Konstruktor
     * 
     */
    Camera(QObject* parent = nullptr);

    /**
     * @brief Destruktor
     */
    ~Camera();

    /**
     * @brief Startpunkt Thread
     */
    void run();

    /**
     * @brief Kamera starten
     */
    void runBaslerCamera();

    /**
     * @brief Kameraemulator starten
     */
    void runEmulationCamera();

    /**
     * @brief Ein Bild von der Kamera schnappen
     */
    void captureImage();

    /**
     * @brief Initialisiert die Basler Kamera
     * @return true initialisiert, false nicht initialisiert
     */
    bool initializeBaslerCamera();

public slots:
    /**
     * @brief Startet die Echtzeitübertragung der Kamera
     */
    void startCamera();
    /**
     * @brief Stoppt die Echtzeitübertragung der Kamera
     */
    void stopCamera();

    /**
     * @brief Schießt nur ein Bild von der Kamera
     */
    void shootImage();

    /**
     * @brief Stoppe Einzelbild 
     */
    void stopSingleImg();

signals:
    /**
     * @brief Sende die ID der Objektklasse
     * 
     * @param int ID der Objektklasse
     */
    void sendDetectedClass(int);

    /**
     * @brief Sende die Anzahl der erkannten Objekte
     * 
     * @param int Anzahl der gefundenen Objekte
     */
    void sendDetectedAmount(int);

    /**
     * @brief Bild versenden, um in der GUI anzuzeigen
     * 
     * @param QImage Bild als QImage versenden
     */
    void sendImage(const QImage&);

    /**
     * @brief Nachrichten von der Kamera
     * 
     * @param QString Kameranachricht
     */
    void cameraMessage(QString);

    /**
     * @brief Signalisieren dass die Kamera initialisiert wurde oder nicht
     * 
     * @param bool Kamera initialisiert oder nicht
     */
    void isInitialized(bool);

    /**
     * @brief Signalisieren dass die Kamera nun aktiv ist
     * 
     * @param bool Ob Kamera aktiv ist
     */
    void isActive(bool);
};

#endif // CAMERA_HPP