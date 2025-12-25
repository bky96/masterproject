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

//#include "objectdetector.hpp"


#define CLASSES_FILE "/home/burak/workspace/masterproject/ressources/classes.txt"
#define MODEL_FILE "/home/burak/workspace/masterproject/ressources/yolov11n.onnx"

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

    bool isCamInitialized = false;
    bool stopCam = false;

    std::vector<std::string> classes;
    cv::dnn::Net net;
    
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
     * @return 0 if successful, error code if not
     */
    int initializeBaslerCamera();

public slots:
    void startCamera();
    void stopCamera();

signals:
    void sendImage(QImage*);
    void statusMessage(QString);
    void initialized(bool);
};

#endif // CAMERA_HPP