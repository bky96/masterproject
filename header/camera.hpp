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

#define CLASSES_FILE "/home/burak/workspace/masterproject/resources/classes.txt"
#define MODEL_FILE "/home/burak/workspace/masterproject/resources/yolov11n.onnx"

/**
 * @brief A class that handles all the operations related to the camera
 */
class Camera : public QObject 
{
    Q_OBJECT
private:
    YOLO11Detector* detector = nullptr;

    QTimer *singleImg = nullptr;
    QTimer *startLive = nullptr;
    QImage img; 
    QImage detectedImg;
    QMutex mutex;

    Pylon::CInstantCamera* camera = nullptr;
    Pylon::CImageFormatConverter formatConverter = Pylon::CImageFormatConverter();
    Pylon::CPylonImage pylonImage = Pylon::CPylonImage();
    Pylon::CGrabResultPtr ptrGrabResult = Pylon::CGrabResultPtr();

    std::atomic<bool> stopCam = false;
    std::atomic<bool> camActive = false;
    std::atomic<bool> isCamInitialized = false; 
    std::atomic<bool> initializeResponse = false;
    
    std::vector<std::string> classes;
    
    cv::dnn::Net net;
    cv::VideoCapture webcam;

    void setupCameraConfig(Pylon::CInstantCamera &camera);

public:
    /**
     * @brief Constructs a Camera object
     */
    Camera(QObject* parent = nullptr);

    /**
     * @brief Destroys the Camera object
     */
    ~Camera();

    void run();

    /**
     * @brief Starts the camera and begins to capture images
     */
    void runBaslerCamera();

    /**
     * @brief Starts the emulation camera for testing purposes
     */
    void runEmulationCamera();

    /**
     * @brief Captures an image using the camera
     */
    void captureImage();

    /**
     * @brief Initializes and starts the Basler camera
     * @return true if successful, false if not
     */
    bool initializeBaslerCamera();

    //TEST FUNCTIONS
    void captureWebcamImage();
    void runWebcam();

public slots:
    void startCamera();
    void stopCamera();
    void shootImage();
    void stopSingleImg();

signals:
    void sendDetectedClass(int);
    void sendDetectedAmount(int);
    void sendImage(const QImage&);
    void cameraMessage(QString);
    void isInitialized(bool);
    void isActive(bool);
};

#endif // CAMERA_HPP