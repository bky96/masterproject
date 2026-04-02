#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <iostream>

#include <QThread>
#include <QImage>
#include <QString>
#include <QMutex>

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
class Camera : public QThread 
{
    
    Q_OBJECT

private:
    QThread* detectorThread;
    //ObjectDetector* objectDetector;
    QImage img, detectedImg;
    QMutex mutex;

    Pylon::CInstantCamera* camera;
    Pylon::CImageFormatConverter formatConverter;
    Pylon::CPylonImage pylonImage;
    Pylon::CGrabResultPtr ptrGrabResult;

    bool isCamInitialized, stopCam, initializeResponse, camActive;

    std::vector<std::string> classes;
    cv::dnn::Net net;
    cv::VideoCapture webcam;

    YOLO11Detector* detector;

public:
    /**
     * @brief Constructs a Camera object
     */
    Camera(QObject* parent = nullptr);

    /**
     * @brief Destroys the Camera object
     */
    ~Camera();

    void run() override;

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
     * @brief Retrieve if the camera is running
     * @return true if camera is initialized, false if not
     */
    bool getIsCamInitialized() {
        return isCamInitialized;
    };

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

signals:
    void sendDetectedAmount(int);
    void sendImage(QImage*);
    void cameraMessage(QString);
    void isInitialized(bool);
    void isActive(bool);
};

#endif // CAMERA_HPP