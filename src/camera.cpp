#include "camera.hpp"

Camera::Camera(QObject* parent) : QThread(parent) {}

Camera::~Camera() {
    try
    {
        Pylon::PylonTerminate();
        isCamInitialized = false;
    }
    catch(Pylon::GenericException e)
    {
        std::string error = e.GetDescription();
        std::cerr << error << std::endl;
    }
    std::cout << "Camera destroyed!" << std::endl;
}

void Camera::run() {
    Pylon::PylonInitialize();
    int response = initializeBaslerCamera();
    if(response != 0) {
        return;
    }
    emit statusMessage("Camera initialized!");
    runEmulationCamera();
}

int Camera::initializeBaslerCamera() {
    try
    {
        camera = new Pylon::CInstantCamera(Pylon::CTlFactory::GetInstance().CreateFirstDevice());
    }
    catch(Pylon::GenericException e)
    {
        emit statusMessage("Error initializing camera!");
        std::cerr << "Kamera konnte nicht geoeffnet werden: " << e.what() << std::endl;
        return -1;
    }
    isCamInitialized = true;
    return 0;
}

void Camera::runBaslerCamera() {
    cv::Mat imgMatrix;
    formatConverter.OutputPixelFormat = Pylon::PixelType_Mono8;
    try
    {
        camera->StartGrabbing(Pylon::GrabStrategy_LatestImageOnly);
        GenApi::INodeMap& nodemap = camera->GetNodeMap();
        Pylon::CBooleanParameter(nodemap, "AcquisitionFrameRateEnable").SetValue(true);
        Pylon::CFloatParameter(nodemap, "AcquisitionFrameRate").SetValue(30.0);
        Pylon::CFloatParameter(nodemap, "Gain").SetValue(5.0);
        Pylon::CFloatParameter(nodemap, "ExposureTime").SetValue(3400.0);
        while (camera->IsGrabbing())
        {
            if(stopCam) {
                camera->StopGrabbing();
                while (1)
                {
                    sleep(0);
                    if(!stopCam)
                        break;
                }
                camera->StartGrabbing(Pylon::GrabStrategy_LatestImageOnly);
            }
            camera->RetrieveResult(5000, ptrGrabResult, Pylon::TimeoutHandling_ThrowException);
            if(ptrGrabResult->GrabSucceeded())
            {
                formatConverter.Convert(pylonImage, ptrGrabResult);
                int width = pylonImage.GetWidth();
                int height = pylonImage.GetHeight();
                const void* buffer = pylonImage.GetBuffer();
                int bytesPerPixel = 1;
                uint64_t bytesPerLine = width * bytesPerPixel;
                img = QImage(static_cast<const uchar*>(buffer), width, height, bytesPerLine, QImage::Format_Grayscale8).copy().convertToFormat(QImage::Format_RGB32);
                //rotatedImg = img.transformed(QTransform().rotate(90));
                emit sendImage(&img);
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

void Camera::runEmulationCamera() {
    cv::Mat imgMatrix;
    formatConverter.OutputPixelFormat = Pylon::PixelType_Mono8;
    try
    {
        camera->StartGrabbing(Pylon::GrabStrategy_LatestImageOnly);
        GenApi::INodeMap& nodemap = camera->GetNodeMap();
        Pylon::CEnumParameter(nodemap, "TestImageSelector").SetValue("Testimage2");
        //Pylon::CEnumParameter(nodemap, "ImageFileMode").SetValue("On");
        //Pylon::CStringParameter(nodemap, "ImageFilename").SetValue("/home/burak/workspace/masterproject/ressources/test.png");
        //Pylon::CIntegerParameter(nodemap, "ForceFailedBufferCount").SetValue(40);
        //Pylon::CCommandParameter(nodemap, "ForceFailedBuffer").Execute();
        while(camera->IsGrabbing()) 
        {
            if(stopCam) 
            {
                camera->StopGrabbing();
                while(1)
                {
                    sleep(0);
                    if(!stopCam)
                        break;
                }
                camera->StartGrabbing(Pylon::GrabStrategy_LatestImageOnly);
            }
            if(mutex.tryLock()) 
            {
                camera->RetrieveResult(5000, ptrGrabResult, Pylon::TimeoutHandling_ThrowException);
                if(ptrGrabResult->GrabSucceeded())
                {
                    formatConverter.Convert(pylonImage, ptrGrabResult);
                    int width = pylonImage.GetWidth();
                    int height = pylonImage.GetHeight();
                    const void* buffer = pylonImage.GetBuffer();
                    int bytesPerPixel = 1;
                    uint64_t bytesPerLine = width * bytesPerPixel;
                    img = QImage(static_cast<const uchar*>(buffer), width, height, bytesPerLine, QImage::Format_Grayscale8).copy().convertToFormat(QImage::Format_Grayscale8);
                    //rotatedImg = img.transformed(QTransform().rotate(90));
                    emit sendImage(&img);
                }
            }
            mutex.unlock();
        }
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

void Camera::startCamera() {
    stopCam = false;
    emit statusMessage("Starting camera...");
}

void Camera::stopCamera() {
    stopCam = true;
    emit statusMessage("Stopping camera...");
}