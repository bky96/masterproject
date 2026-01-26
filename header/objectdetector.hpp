// DEPRECATED FILE
// MIGHT DELETE LATER

// #ifndef OBJECTDETECTOR_HPP
// #define OBJECTDETECTOR_HPP
// #include <fstream>
// #include <iostream>
// #include <QImage>
// #include <opencv2/dnn/dnn.hpp>
// #include <opencv2/imgproc.hpp>
// #include <opencv2/highgui.hpp>
// #include <opencv2/opencv.hpp>


// struct BBox
// {
//     int class_id;
//     float confidence;
//     cv::Rect box;
// };

// class ObjectDetector
// {
// private:
//     QImage outputImage;
//     cv::Mat frame;
//     cv::dnn::Net net;

//     const std::vector<cv::Scalar> colors = { cv::Scalar(255, 255, 0), cv::Scalar(0, 255, 0), cv::Scalar(0, 255, 255), cv::Scalar(255, 0, 0) };

//     const float INPUT_WIDTH = 640.0;
//     const float INPUT_HEIGHT = 640.0;
//     const float SCORE_THRESHOLD = 0.2;
//     const float NMS_THRESHOLD = 0.4;   //  This threshold used for non-maximum suppression to remove overlapping bounding boxes
//     const float CONFIDENCE_THRESHOLD = 0.4;

//     cv::Mat format_yolov5(const cv::Mat& source) {
//         int col = source.cols;
//         int row = source.rows;
//         int _max = MAX(col, row);
//         cv::Mat result = cv::Mat::zeros(_max, _max, CV_8UC3);
//         source.copyTo(result(cv::Rect(0, 0, col, row)));
//         return result;
//     };

//     void detect(cv::Mat& image, cv::dnn::Net& net, std::vector<BBox>& output, const std::vector<std::string>& className);

// public:
//     ObjectDetector(QObject* parent = nullptr);
//     ~ObjectDetector();

//     /**
//      * @brief Detects objects in the given image
//      * @param inputImage The image where objects need to be detected
//      * @return The image with detected objects highlighted
//      */
//     QImage detectObjects(cv::Mat& inputImage, std::vector<std::string>& class_list, cv::dnn::Net& net);

//     /** 
//      * @brief Loads class names from a file
//      * @param classFile The path to the file containing class names
//      * @return Vector of class names
//     */
//     std::vector<std::string> load_class_list(const char* classFile) {
//         std::vector<std::string> class_list;
//         std::ifstream ifs(classFile);
//         std::string line;
//         while (getline(ifs, line))
//         {
//             class_list.push_back(line);
//         }
//         return class_list;
//     };

//     /**
//      * @brief Loads a modelFile of a pre trained neural network
//      * @param modelFile The path to the file containing the trained model
//      * @return The loaded neural network model
//      */
//     cv::dnn::Net load_net(const char* modelFile) {
//         cv::dnn::Net result = cv::dnn::readNetFromONNX(modelFile);
//         result.setPreferableBackend(cv::dnn::DNN_BACKEND_OPENCV);
//         result.setPreferableTarget(cv::dnn::DNN_TARGET_CPU);
//         return result;
//     };

// };
// #endif // OBJECTDETECTOR_HPP