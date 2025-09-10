#include "camera.hpp"

Camera::Camera() {
    Pylon::PylonInitialize();
    int retPylon = 0;
    retPylon = initializeBaslerCamera();
    if (retPylon != 0) {
        std::cerr << "Fehler bei der Initialisierung der Kamera!" << std::endl;
        return;
    }
    std::cout << "Camera initialized!" << std::endl;
}

Camera::~Camera() {
    try
    {
        Pylon::PylonTerminate();
    }
    catch(Pylon::GenericException e)
    {
        std::string error = e.GetDescription();
        std::cerr << error << std::endl;
    }
    std::cout << "Camera destroyed!" << std::endl;
}

int Camera::initializeBaslerCamera() {
    try
    {
        camera = new Pylon::CInstantCamera(Pylon::CTlFactory::GetInstance().CreateFirstDevice());
    }
    catch(Pylon::GenericException e)
    {
        std::cerr << "Kamera konnte nicht geoeffnet werden: " << e.what() << std::endl;
        return -1;
    }
    return 0;
}

void Camera::runBaslerCamera() {
    try
    {
        camera->StartGrabbing(Pylon::GrabStrategy_LatestImageOnly);
        GenApi::INodeMap& nodemap = camera->GetNodeMap();
        Pylon::CBooleanParameter(nodemap, "AcquisitionFrameRateEnable").SetValue(true);
        Pylon::CFloatParameter(nodemap, "AcquisitionFrameRate").SetValue(30.0);
        Pylon::CFloatParameter(nodemap, "Gain").SetValue(5.0);
        Pylon::CFloatParameter(nodemap, "ExposureTime").SetValue(3000.0);
        while (camera->IsGrabbing())
        {
            camera->RetrieveResult(5000, ptrGrabResult, Pylon::TimeoutHandling_ThrowException);
            if(ptrGrabResult->GrabSucceeded())
            {
                formatConverter.Convert(pylonImage, ptrGrabResult);
                int width = pylonImage.GetWidth();
                int height = pylonImage.GetHeight();
                const void* buffer = pylonImage.GetBuffer();
                cv::Mat img = cv::Mat(height,width,CV_8UC1, (uint8_t*)buffer);
            }
        }
        camera->StopGrabbing();
    }
    catch(Pylon::TimeoutException e)
    {
        std::cerr << "Pylon Timeout Exception: " << e.GetDescription() << '\n';
        return;
    }
    catch(Pylon::GenericException e)
    {
        std::cerr << "Pylon Exception: " << e.GetDescription() << '\n';
        return;
    }
    catch(const std::exception &e)
    {
        std::cerr << "OpenCV Exception: " << e.what() << '\n';
        return;
    }
    
}

void Camera::captureImage() {

}