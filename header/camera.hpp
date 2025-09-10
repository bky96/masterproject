#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <iostream>
#include <pylon/PylonIncludes.h>
#include <GenApi/INodeMap.h>
#include <opencv4/opencv2/core.hpp>
#include <opencv4/opencv2/imgproc.hpp>
#include <opencv4/opencv2/opencv.hpp>
#include <opencv4/opencv2/imgcodecs.hpp>
#include <opencv4/opencv2/highgui.hpp>

/**
 * @brief A class that handles all the operations related to the camera
 */
class Camera {
private:
    Pylon::CInstantCamera* camera;
    Pylon::CImageFormatConverter formatConverter;
    Pylon::CPylonImage pylonImage;
    Pylon::CGrabResultPtr ptrGrabResult;

    /**
     * @brief Initializes a Basler camera
     * @return 0 if successfull, -1 otherwise
     */
    int initializeBaslerCamera();
    
public:
    /**
     * @brief Constructs a Camera object
     */
    Camera();

    /**
     * @brief Destroys the Camera object
     */
    ~Camera();

    /**
     * @brief Starts the camera and begins to capture images
     */
    void runBaslerCamera();

    /**
     * @brief Captures an image using the camera
     */
    void captureImage();
};

#endif // CAMERA_HPP