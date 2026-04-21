#include "camera.hpp"

Camera::Camera(QObject* parent) : 
QObject(parent), singleImg(new QTimer(this)), startLive(new QTimer(this)) {
    
    startLive->setSingleShot(true);
    connect(startLive, &QTimer::timeout, this, &Camera::runBaslerCamera);
    
    //singleImg->setInterval(5000);
    //connect(singleImg, &QTimer::timeout, this, &Camera::captureImage);

    detector = new YOLO11Detector(MODEL_FILE, CLASSES_FILE, false);
}

Camera::~Camera() {
    if(isCamInitialized) {
        try {
            Pylon::PylonTerminate();
            isCamInitialized = false;
        } catch(Pylon::GenericException e) {
            std::string error = e.GetDescription();
            std::cerr << error << std::endl;
        }
    }
    std::cout << "Camera destroyed!" << std::endl;
}

void Camera::run() {
    // if(!isCamInitialized) {
    //     emit cameraMessage("Camera initialized!");
    //     std::cout << "Camera initialized" << std::endl;
    //     this->isCamInitialized = true;
    //     emit isInitialized(isCamInitialized);
    // } else {
    //     emit cameraMessage("Camera has been initialized");
    //     std::cout << "Camera has been initialized" << std::endl;
    //     emit isInitialized(isCamInitialized);
    // }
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
    
    // BASLER CAMERA
    if(!camActive) {
        camActive = true;
        emit isActive(camActive);
        //runBaslerCamera();
        emit cameraMessage("Starting camera...");
        startLive->start(500);
    }

    // if(!camActive) {
    //     camActive = true;
    //     emit isActive(camActive);
    //     emit cameraMessage("Starting webcam...");
    //     startLive->start(500);
    // }
}

void Camera::stopCamera() {
    
    stopCam = true;
    camActive = false;
    emit isActive(camActive);
    //webcam.release();
    emit cameraMessage("Stopping camera...");
} 

void Camera::shootImage() {
    //BASLER
    captureImage();
    camActive = false;
    emit isActive(camActive);
    //Webcam
    //captureWebcamImage();
}

void Camera::stopSingleImg() {
    std::cout << "Stopping single Image shooting" << std::endl;
    stopCam = true;
}

//================= BASLER CAMERA ====================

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
    } catch(Pylon::GenericException e) {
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
            if(stopCam) {
                camera->StopGrabbing();
                break;
            }
            camera->RetrieveResult(5000, ptrGrabResult, Pylon::TimeoutHandling_ThrowException);
            if(ptrGrabResult->GrabSucceeded()) {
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
                std::vector<Detection> detections = detector->detect(imgMatrix,0.9f);
                detector->drawBoundingBox(imgMatrix, detections);
                detectedImg = QImage(static_cast<const uchar*>(imgMatrix.data), imgMatrix.cols, imgMatrix.rows, imgMatrix.step, QImage::Format_RGB888).copy().convertToFormat(QImage::Format_RGB888);
                //img = QImage(static_cast<const uchar*>(buffer), width, height, bytesPerLine, QImage::Format_Grayscale8).copy().convertToFormat(QImage::Format_RGB32);
                //detectedImg = objectDetector->detectObjects(imgMatrix, classes, net);
                emit sendImage(detectedImg);
                emit sendDetectedAmount(detections.size());
            }
        }
        camera->StopGrabbing();
    } catch(Pylon::TimeoutException e) {
        std::cerr << "Pylon Timeout Exception: " << e.GetDescription() << '\n';
        emit isActive(false);
        return;
    } catch(Pylon::GenericException e) {
        std::cerr << "Pylon Exception: " << e.GetDescription() << '\n';
        emit isActive(false);
        return;
    } catch(cv::Exception &e) {
        std::cerr << "Opencv Exception: " << e.what() << "\n";
        emit isActive(false);
        return;
    } catch(const std::exception &e) {
        std::cerr << "Std Exception: " << e.what() << '\n';
        emit isActive(false);
        return;
    }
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
            //Create ROI-Image for workspace
            //cv::resize(imgMatrix, imgMatrix, cv::Size(640, 640),0,0,cv::INTER_LINEAR);
            cv::cvtColor(imgMatrix, imgMatrix, cv::COLOR_GRAY2BGR);
            std::vector<Detection> detections = detector->detect(imgMatrix,0.9f);
            detector->drawBoundingBox(imgMatrix, detections);
            detectedImg = QImage(static_cast<const uchar*>(imgMatrix.data), imgMatrix.cols, imgMatrix.rows, imgMatrix.step, QImage::Format_Grayscale8).copy().convertToFormat(QImage::Format_BGR888);
            int amount = detections.size();
            camera->StopGrabbing();
            emit cameraMessage("Detected Material amount: " + amount);
            emit sendImage(detectedImg);
            emit sendDetectedAmount(amount);
        }
    } catch(Pylon::TimeoutException e) {
        std::cerr << "Pylon Timeout Exception: " << e.GetDescription() << '\n';
        emit isActive(false);
        return;
    } catch(Pylon::GenericException e) {
        std::cerr << "Pylon Exception: " << e.GetDescription() << '\n';
        emit isActive(false);
        return;
    } catch(cv::Exception &e) {
        std::cerr << "Opencv Exception: " << e.what() << "\n";
        emit isActive(false);
        return;
    } catch(const std::exception &e) {
        std::cerr << "Std Exception: " << e.what() << '\n';
        emit isActive(false);
        return;
    } 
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
    } catch(Pylon::TimeoutException e) {
        std::cerr << "Pylon Timeout Exception: " << e.GetDescription() << '\n';
        return;
    } catch(Pylon::GenericException e) {
        std::cerr << "Pylon Exception: " << e.GetDescription() << '\n';
        return;
    } catch(const std::exception &e) {
        std::cerr << "OpenCV Exception: " << e.what() << '\n';
        return;
    }
}

//================== WEBCAM =================

void Camera::captureWebcamImage() {
    cv::Mat frame;
    if(!webcam.isOpened()) {
        std::cout << "Starting webcam ..." << std::endl;
        webcam.open(0);
    }
    bool grabSuccess = webcam.grab();
    if(!grabSuccess) {
        std::cout << "Image could not be loaded" << std::endl;
        return;
    }
    bool retrieveSuccess = webcam.retrieve(frame);
    if(!retrieveSuccess) {
        std::cout << "Image could not be retrieved" << std::endl;
        return;
    }
    std::vector<Detection> detections = detector->detect(frame, 0.9f);
    detector->drawBoundingBox(frame, detections);
    int amount = detections.size();
    img = QImage(static_cast<const uchar*>(frame.data), frame.cols, frame.rows, frame.step, QImage::Format_BGR888).copy();//.convertToFormat(QImage::Format_RGB888);
    std::cout << "Detected amount " << amount << std::endl;
    emit sendImage(img);
    emit sendDetectedAmount(amount);
}

void Camera::runWebcam() {
    if(!webcam.isOpened()) {
        std::cout << "Starting webcam ..." << std::endl;
        webcam.open(0);
    }
    while (webcam.isOpened()) {
        QCoreApplication::processEvents();
        if(stopCam) {
            webcam.release();
            break;
        }
        cv::Mat frame;
        bool isSuccess = webcam.grab();
        if(!isSuccess) {
            std::cout << "Image could not be loaded" << std::endl;
            return;
        }
        webcam.retrieve(frame);
        std::vector<Detection> detections = detector->detect(frame, 0.9f);
        detector->drawBoundingBox(frame, detections);
        int amount = detections.size();
        img = QImage(static_cast<const uchar*>(frame.data), frame.cols, frame.rows, frame.step, QImage::Format_BGR888).copy();//.convertToFormat(QImage::Format_RGB888);
        emit sendImage(img);
        emit sendDetectedAmount(amount);
        for(auto it: detections) {
            emit sendDetectedClass(it.classId);
        }
    }
}