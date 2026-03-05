#include "camera.hpp"

Camera::Camera(QObject* parent) : QThread(parent) {
}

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
        emit initialized(false);
        return;
    }
    emit cameraMessage("Camera initialized!");
    emit initialized(true);
    runBaslerCamera();
}

int Camera::initializeBaslerCamera() {
    try
    {
        camera = new Pylon::CInstantCamera(Pylon::CTlFactory::GetInstance().CreateFirstDevice());
    }
    catch(Pylon::GenericException e)
    {
        emit cameraMessage("Error initializing camera: " + QString::fromStdString(e.GetDescription()));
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
        YOLO11Detector detector(MODEL_FILE, CLASSES_FILE, false);
        //classes = objectDetector->load_class_list(CLASSES_FILE);
        //net = objectDetector->load_net(MODEL_FILE);
        camera->StartGrabbing(Pylon::GrabStrategy_LatestImageOnly);
        GenApi::INodeMap& nodemap = camera->GetNodeMap();
        Pylon::CBooleanParameter(nodemap, "AcquisitionFrameRateEnable").SetValue(true);
        Pylon::CFloatParameter(nodemap, "AcquisitionFrameRate").SetValue(30.0);
        Pylon::CFloatParameter(nodemap, "Gain").SetValue(15.0);
        Pylon::CFloatParameter(nodemap, "ExposureTime").SetValue(3600.0);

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
                imgMatrix = cv::Mat(ptrGrabResult->GetHeight(),ptrGrabResult->GetWidth(),CV_8UC1,(uint8_t*) pylonImage.GetBuffer());
                //Create ROI-Image for workspace
                
                cv::resize(imgMatrix, imgMatrix, cv::Size(640, 640),0,0,cv::INTER_LINEAR);
                cv::cvtColor(imgMatrix, imgMatrix, cv::COLOR_GRAY2BGR);
                std::vector<Detection> detections = detector.detect(imgMatrix,0.9f);
                detector.drawBoundingBox(imgMatrix, detections);
                detectedImg = QImage(static_cast<const uchar*>(imgMatrix.data), imgMatrix.cols, imgMatrix.rows, imgMatrix.step, QImage::Format_RGB888).copy().convertToFormat(QImage::Format_RGB888);
                //img = QImage(static_cast<const uchar*>(buffer), width, height, bytesPerLine, QImage::Format_Grayscale8).copy().convertToFormat(QImage::Format_RGB32);
                //detectedImg = objectDetector->detectObjects(imgMatrix, classes, net);
                emit sendImage(&detectedImg);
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
    catch(cv::Exception &e)
    {
        std::cerr << "Opencv Exception: " << e.what() << "\n";
        return;
    }
    catch(const std::exception &e)
    {
        std::cerr << "Std Exception: " << e.what() << '\n';
        return;
    }
}

void Camera::runEmulationCamera() {
    formatConverter.OutputPixelFormat = Pylon::PixelType_Mono8;
    try
    {
        camera->StartGrabbing(Pylon::GrabStrategy_LatestImageOnly);
        GenApi::INodeMap& nodemap = camera->GetNodeMap();
        Pylon::CEnumParameter(nodemap, "TestImageSelector").SetValue("Testimage2");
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
    emit cameraMessage("Starting camera...");
}

void Camera::stopCamera() {
    stopCam = true;
    emit cameraMessage("Stopping camera...");
}