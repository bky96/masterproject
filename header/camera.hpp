#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <iostream>

/**
 * @brief A class that handles all the operations related to the camera
 */
class Camera {
private:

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
     * @brief Captures an image using the camera
     */
    void captureImage();
};

#endif // CAMERA_HPP