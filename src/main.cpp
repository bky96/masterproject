/**
 * TODO: Go through project and clean up deprecated files and comments.
 */
#include "mainwindow.hpp"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    MainWindow w;
    w.show();

    return a.exec();
}

/**
 * Eingangsvariable:
    'dayofweek', 
    'month', 
    'Bedarf_lagDay', 
    'Bedarf_lagWeek',
    'Bedarf_meanWeek', 
    'Saisontrend', 
    'Wochentrend', 
    'Sicherheitsbestand'
 */

// #include <iostream>
// #include <algorithm>
// #include <cstdint>
// #include <cassert>
// #include <cstddef>
// #include <sstream>
// #include <fstream>
// #include <string>
// #include <vector>
// #include <onnxruntime_cxx_api.h>

// std::string print_shape(const std::vector<std::int64_t>& v) {
//     std::stringstream ss;
//     for (std::size_t i = 0; i < v.size(); i++) ss << v[i] << " x ";
//     ss << v[v.size() - 1];
//     return ss.str();
// }


// int main(int argc, char **argv) {
//     std::cout << "ONNX Runtime C++ API" << std::endl;
//     std::string model_path = "/home/burak/workspace/masterproject/resources/predictionModell/predictionModel.onnx";
    
//     //Setup ONNX Runtime environment
//     Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "RFInterface");
//     Ort::SessionOptions sessionOptions;
//     sessionOptions.SetIntraOpNumThreads(1);
//     Ort::Session session(env, model_path.c_str(), sessionOptions);

//     const char* input_names[] = {"float_input"};
//     const char* output_names[] = {"variable"};

//     // Eingangsvariable: "Days", "BKT", "Hour", "Fehlmenge", "Engpässe", "Lagerzugang", "Beschaffung", "Bedarf_lag1", "Beschaffung_lag1", "meanBedarf8"
//     std::vector<float> input_tensor_values = {1.0f, 6.0f, 25.0f, 25.0f, 12.0f, 1.9f, 1.1f, 25.0f};
//     std::vector<int64_t> input_shapes = {1,static_cast<int64_t>(input_tensor_values.size())};

//     std::vector<float> future_predictions;

//     for (int i = 0; i < 30; i++) {
//         auto memory_info = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
//         Ort::Value input_tensor = Ort::Value::CreateTensor<float>(
//             memory_info,
//             input_tensor_values.data(),
//             input_tensor_values.size(),
//             input_shapes.data(),
//             input_shapes.size()
//         );

//         auto output_tensors = session.Run(
//             Ort::RunOptions{nullptr},
//             input_names,
//             &input_tensor,
//             1,
//             output_names,
//             1
//         );

//         float* output_data = output_tensors[0].GetTensorMutableData<float>();
//         //std::cout << "[" << i << "]" << " Vorhergesagter Wert Random Forest: " << output_data[0] << std::endl;

//         if(input_tensor_values[0] == 8.0f) {
//             input_tensor_values[2] = 0.0f;
//             input_tensor_values[0] += 1.0f;
//             if (input_tensor_values[1] == 4.0f) input_tensor_values[1] = 0.0f;
//             else input_tensor_values[1] += 1.0f;
//         } else {
//             input_tensor_values[2] += 1.0f;
//         }
//         input_tensor_values[7] = output_data[0];
//         std::cout << "[" << i << "]: Bedarf: " << input_tensor_values[7] << std::endl;
//         future_predictions.push_back(input_tensor_values[7]);
//     }
//     return 0;
// }