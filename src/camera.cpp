#include "camera.hpp"

Camera::Camera(QObject* parent) : 
QObject(parent), singleImg(new QTimer(this)), startLive(new QTimer(this)) {
    
    //QTimer Signal aufsetzen
    startLive->setSingleShot(true);
    connect(startLive, &QTimer::timeout, this, &Camera::runBaslerCamera);
    //Yolomodell initialisieren
    detector = new YOLO11Detector(MODEL_FILE, CLASSES_FILE, false);
}

Camera::~Camera() {
    if(isCamInitialized) {
        try {
            Pylon::PylonTerminate();
            isCamInitialized = false;
        } catch(const Pylon::GenericException& e) {
            std::string error = e.GetDescription();
            std::cerr << error << std::endl;
        }
    }
    std::cout << "Camera destroyed!" << std::endl;
}

void Camera::run() {
    Pylon::PylonInitialize();
    initializeResponse = initializeBaslerCamera();
    if(!initializeResponse) {
        emit cameraMessage("Camera not initialized");
        emit isInitialized(false);
    } else {
        isCamInitialized = true;
        emit cameraMessage("Camera initialized!");
        emit isInitialized(true);
    }
}

void Camera::startCamera() {
    std::cout << "Starting camera ..." << std::endl;
    stopCam = false;
    //Falls Kamera nicht vorher aktiviert wurde
    if(!camActive) {
        camActive = true;
        emit isActive(camActive);
        emit cameraMessage("Starting camera...");
        startLive->start(500);
    }
}

void Camera::stopCamera() {
    stopCam = true;
    camActive = false;
    emit isActive(camActive);
    std::cout << "Stopping camera Camera::stopCamera()" << std::endl;
    emit cameraMessage("Stopping camera...");
} 

void Camera::shootImage() {
    captureImage();
    camActive = false;
    emit isActive(camActive);
}

void Camera::stopSingleImg() {
    std::cout << "Stopping single Image shooting" << std::endl;
    stopCam = true;
}

void Camera::setupCameraConfig(Pylon::CInstantCamera &camera) {
    if(camera.IsGrabbing()) camera.StopGrabbing();
    
    GenApi::INodeMap& nodemap = camera.GetNodeMap();
    try {
    Pylon::CBooleanParameter(nodemap, "TLParamsLocked").TrySetValue(false);
    Pylon::CIntegerParameter(nodemap, "OffsetX").SetValue(0);
    Pylon::CIntegerParameter(nodemap, "OffsetY").SetValue(0);
    Pylon::CIntegerParameter(nodemap, "Width").SetValue(2000);
    Pylon::CIntegerParameter(nodemap, "Height").SetValue(1000);
    Pylon::CIntegerParameter(nodemap, "OffsetX").SetValue(1136);
    Pylon::CIntegerParameter(nodemap, "OffsetY").SetValue(134);
    Pylon::CBooleanParameter(nodemap, "AcquisitionFrameRateEnable").SetValue(true);
    Pylon::CFloatParameter(nodemap, "AcquisitionFrameRate").SetValue(30.0);
    Pylon::CFloatParameter(nodemap, "Gain").SetValue(20.0);
    Pylon::CFloatParameter(nodemap, "ExposureTime").SetValue(3600.0);
    } catch (Pylon::GenericException &e) {
        std::cerr << "Pylon error: " << e.GetDescription() << std::endl;
    }
    Pylon::CBooleanParameter(nodemap, "TLParamsLocked").TrySetValue(true);
}

bool Camera::initializeBaslerCamera() {
    try {
        camera = new Pylon::CInstantCamera(Pylon::CTlFactory::GetInstance().CreateFirstDevice());
        if(!camera->IsOpen()) camera->Open();
        setupCameraConfig(*camera);
    } catch(const Pylon::GenericException& e) {
        emit cameraMessage("Error initializing camera: " + QString::fromStdString(e.GetDescription()));
        std::cerr << "Kamera konnte nicht geoeffnet werden: " << e.what() << std::endl;
        return false;
    }
    isCamInitialized = true;
    return true;
}

void Camera::runBaslerCamera() {
    cv::Mat imgMatrix;
    formatConverter.OutputPixelFormat = Pylon::PixelType_Mono8;
    try {
        emit isActive(true);
        if(!camera->IsGrabbing()) camera->StartGrabbing(Pylon::GrabStrategy_LatestImageOnly);
        while (camera->IsGrabbing()) {
            //Damit stopCam Flag aktualisiert wird
            QCoreApplication::processEvents();
            if(stopCam) break;
            camera->RetrieveResult(5000, ptrGrabResult, Pylon::TimeoutHandling_ThrowException);
            if(ptrGrabResult->GrabSucceeded()) {
                formatConverter.Convert(pylonImage, ptrGrabResult);

                int width = pylonImage.GetWidth();
                int height = pylonImage.GetHeight();
                const void* buffer = pylonImage.GetBuffer();
                int bytesPerPixel = 1;
                uint64_t bytesPerLine = width * bytesPerPixel;
                //Bild von der Kamera in OpenCV Format ueberfuehren
                imgMatrix = cv::Mat(ptrGrabResult->GetHeight(),ptrGrabResult->GetWidth(),CV_8UC1,(uint8_t*) pylonImage.GetBuffer());
                //Bild verkleinern und mit Farbkanaelen erweitern 
                cv::resize(imgMatrix, imgMatrix, cv::Size(640, 640),0,0,cv::INTER_LINEAR);
                cv::cvtColor(imgMatrix, imgMatrix, cv::COLOR_GRAY2RGB);
                //Objekterkennung
                std::vector<Detection> detections = detector->detect(imgMatrix,0.9f);
                //BoundingBox in imgMatrix schreiben
                detector->drawBoundingBox(imgMatrix, detections);
                //Bild von OpenCV in QImage ueberfuehren
                detectedImg = QImage(static_cast<const uchar*>(imgMatrix.data), imgMatrix.cols, imgMatrix.rows, imgMatrix.step, QImage::Format_RGB888).copy().convertToFormat(QImage::Format_RGB888);
                //Bild in der GUI anzeigen
                emit sendImage(detectedImg);
                emit sendDetectedAmount(detections.size());
            }
        }
    } catch(const Pylon::TimeoutException& e) {
        std::cerr << "Pylon Timeout Exception: " << e.GetDescription() << '\n';
        camera->StopGrabbing();
        emit isActive(false);
        return;
    } catch(const Pylon::GenericException& e) {
        std::cerr << "Pylon Exception: " << e.GetDescription() << '\n';
        camera->StopGrabbing();
        emit isActive(false);
        return;
    } catch(const cv::Exception& e) {
        std::cerr << "Opencv Exception: " << e.what() << "\n";
        camera->StopGrabbing();
        emit isActive(false);
        return;
    } catch(const std::exception& e) {
        std::cerr << "Std Exception: " << e.what() << '\n';
        camera->StopGrabbing();
        emit isActive(false);
        return;
    }
    camera->StopGrabbing();
}

void Camera::captureImage() {
    cv::Mat imgMatrix;
    formatConverter.OutputPixelFormat = Pylon::PixelType_Mono8;
    try {
        emit isActive(true);
        camera->StartGrabbing(Pylon::GrabStrategy_LatestImageOnly);
        camera->RetrieveResult(5000, ptrGrabResult, Pylon::TimeoutHandling_ThrowException);
        if(ptrGrabResult->GrabSucceeded()) {
            formatConverter.Convert(pylonImage, ptrGrabResult);
            int width = pylonImage.GetWidth();
            int height = pylonImage.GetHeight();
            const void* buffer = pylonImage.GetBuffer();
            int bytesPerPixel = 1;
            uint64_t bytesPerLine = width * bytesPerPixel;
            imgMatrix = cv::Mat(ptrGrabResult->GetHeight(),ptrGrabResult->GetWidth(),CV_8UC1,(uint8_t*) pylonImage.GetBuffer());
            cv::resize(imgMatrix, imgMatrix, cv::Size(640, 640),0,0,cv::INTER_LINEAR);
            cv::cvtColor(imgMatrix, imgMatrix, cv::COLOR_GRAY2RGB);
            std::vector<Detection> detections = detector->detect(imgMatrix,0.9f);
            detector->drawBoundingBox(imgMatrix, detections);
            detectedImg = QImage(static_cast<const uchar*>(imgMatrix.data), imgMatrix.cols, imgMatrix.rows, imgMatrix.step, QImage::Format_RGB888).copy().convertToFormat(QImage::Format_RGB888);
            emit sendImage(detectedImg);
            emit sendDetectedAmount(detections.size());
        }
    } catch(const Pylon::TimeoutException& e) {
        std::cerr << "Pylon Timeout Exception: " << e.GetDescription() << '\n';
        camera->StopGrabbing();
        emit isActive(false);
        return;
    } catch(const Pylon::GenericException& e) {
        std::cerr << "Pylon Exception: " << e.GetDescription() << '\n';
        camera->StopGrabbing();
        emit isActive(false);
        return;
    } catch(const cv::Exception& e) {
        std::cerr << "Opencv Exception: " << e.what() << "\n";
        camera->StopGrabbing();
        emit isActive(false);
        return;
    } catch(const std::exception& e) {
        std::cerr << "Std Exception: " << e.what() << '\n';
        camera->StopGrabbing();
        emit isActive(false);
        return;
    }
    camera->StopGrabbing();
}

void Camera::runEmulationCamera() {
    formatConverter.OutputPixelFormat = Pylon::PixelType_Mono8;
    try {
        camera->StartGrabbing(Pylon::GrabStrategy_LatestImageOnly);
        GenApi::INodeMap& nodemap = camera->GetNodeMap();
        Pylon::CEnumParameter(nodemap, "TestImageSelector").SetValue("Testimage2");
        while(camera->IsGrabbing()) {
            if(stopCam) {
                camera->StopGrabbing();
                while(1) {
                    if(!stopCam) break;
                }
                camera->StartGrabbing(Pylon::GrabStrategy_LatestImageOnly);
            }
            camera->RetrieveResult(5000, ptrGrabResult, Pylon::TimeoutHandling_ThrowException);
            if(ptrGrabResult->GrabSucceeded()) {
                formatConverter.Convert(pylonImage, ptrGrabResult);
                int width = pylonImage.GetWidth();
                int height = pylonImage.GetHeight();
                const void* buffer = pylonImage.GetBuffer();
                int bytesPerPixel = 1;
                uint64_t bytesPerLine = width * bytesPerPixel;
                img = QImage(static_cast<const uchar*>(buffer), width, height, bytesPerLine, QImage::Format_Grayscale8).copy().convertToFormat(QImage::Format_Grayscale8);
                emit sendImage(img);
            }
        }
    } catch(const Pylon::TimeoutException& e) {
        std::cerr << "Pylon Timeout Exception: " << e.GetDescription() << '\n';
        return;
    } catch(const Pylon::GenericException& e) {
        std::cerr << "Pylon Exception: " << e.GetDescription() << '\n';
        return;
    } catch(const std::exception& e) {
        std::cerr << "OpenCV Exception: " << e.what() << '\n';
        return;
    }
}