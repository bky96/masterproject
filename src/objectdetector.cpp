// #include "objectdetector.hpp"

// ObjectDetector::ObjectDetector(QObject* parent) {}
// ObjectDetector::~ObjectDetector(){}

// void ObjectDetector::detect(cv::Mat& image, cv::dnn::Net& net, std::vector<BBox>& output, const std::vector<std::string>& className) {

//     cv::Mat blob;

//     cv::Mat formatedImage;
//     cv::cvtColor(image, formatedImage, cv::COLOR_GRAY2RGB);
//     auto input_image = format_yolov5(formatedImage);

//     cv::dnn::blobFromImage(input_image, blob, 1. / 255., cv::Size(INPUT_WIDTH, INPUT_HEIGHT), cv::Scalar(), true, false);
//     net.setInput(blob);
//     std::vector<cv::Mat> outputs;
//     net.forward(outputs, net.getUnconnectedOutLayersNames());

//     float x_factor = input_image.cols / INPUT_WIDTH;
//     float y_factor = input_image.rows / INPUT_HEIGHT;

//     float* data = (float*)outputs[0].data;

//     const int dimensions = 85;
//     const int rows = 25200;

//     std::vector<int> class_ids;
//     std::vector<float> confidences;
//     std::vector<cv::Rect> boxes;

//     for (int i = 0; i < rows; ++i) {

//         float confidence = data[4];
//         if (confidence >= CONFIDENCE_THRESHOLD) {

//             float* classes_scores = data + 5;
//             cv::Mat scores(1, className.size(), CV_32FC1, classes_scores);
//             cv::Point class_id;
//             double max_class_score;
//             minMaxLoc(scores, 0, &max_class_score, 0, &class_id);
//             if (max_class_score > SCORE_THRESHOLD) {

//                 confidences.push_back(confidence);
//                 class_ids.push_back(class_id.x);

//                 float x = data[0];
//                 float y = data[1];
//                 float w = data[2];
//                 float h = data[3];

//                 int left = int((x - 0.5 * w) * x_factor);
//                 int top = int((y - 0.5 * h) * y_factor);
//                 int width = int(w * x_factor);
//                 int height = int(h * y_factor);
//                 boxes.push_back(cv::Rect(left, top, width, height));
//             }
//         }
//         data += 85;
//     }

//     std::vector<int> nms_result;
//     cv::dnn::NMSBoxes(boxes, confidences, SCORE_THRESHOLD, NMS_THRESHOLD, nms_result);
//     for (int i = 0; i < nms_result.size(); i++) {
//         int idx = nms_result[i];
//         BBox result;
//         result.class_id = class_ids[idx];
//         result.confidence = confidences[idx];
//         result.box = boxes[idx];
//         output.push_back(result);
//     }
// }


// QImage ObjectDetector::detectObjects(cv::Mat& inputImage, std::vector<std::string>& class_list, cv::dnn::Net& net) {
//     if (inputImage.empty()) {
//         std::cerr << "Input image is empty!" << std::endl;
//         return QImage();
//     }
//     if (class_list.empty()) {
//         std::cerr << "Class list is empty!" << std::endl;
//         return QImage();
//     }
//     if (net.empty()) {
//         std::cerr << "Failed to load the model!" << std::endl;
//         return QImage();
//     }
    
//     auto start = std::chrono::high_resolution_clock::now();
//     int frame_count = 0;
//     float fps = -1;
//     int total_frames = 0;

//     // Calculate the new dimensions while preserving the aspect ratio
//     int targetWidth = 800; // Adjust the desired width

//     std::vector<BBox> output;
//     detect(inputImage, net, output, class_list);

//     frame_count++;
//     total_frames++;

//     int detections = output.size();

//     for (int i = 0; i < detections; ++i)
//     {
//         auto detection = output[i];
//         auto box = detection.box;
//         auto classId = detection.class_id;
//         const auto color = colors[classId % colors.size()];
//         cv::rectangle(inputImage, box, color, 3);

//         cv::rectangle(inputImage, cv::Point(box.x, box.y - 20), cv::Point(box.x + box.width, box.y), color, cv::FILLED);
//         cv::putText(inputImage, class_list[classId].c_str(), cv::Point(box.x, box.y - 5), cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(0, 0, 0));
//     }

//     if (frame_count >= 30)
//     {
//         auto end = std::chrono::high_resolution_clock::now();
//         fps = frame_count * 1000.0 / std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

//         frame_count = 0;
//         start = std::chrono::high_resolution_clock::now();
//     }

//     if (fps > 0)
//     {
//         std::ostringstream fps_label;
//         fps_label << std::fixed << std::setprecision(2);
//         fps_label << "FPS: " << fps;
//         std::string fps_label_str = fps_label.str();

//         cv::putText(inputImage, fps_label_str.c_str(), cv::Point(10, 25), cv::FONT_HERSHEY_SIMPLEX, 1, cv::Scalar(0, 0, 255), 2);
//     }

//     outputImage = QImage(static_cast<const uchar*>(inputImage.data), inputImage.cols, inputImage.rows, static_cast<int>(inputImage.step), QImage::Format_Indexed8).convertToFormat(QImage::Format_Indexed8);
//     return outputImage;

// }