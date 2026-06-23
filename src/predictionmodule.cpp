#include "predictionmodule.hpp"

PredictionModule::PredictionModule(QObject *parent) : QObject(parent) {
    std::cout << "PredictionModule initialized" << std::endl;
    env = new Ort::Env(ORT_LOGGING_LEVEL_WARNING, "PredictionModule");
    sessionOptions = new Ort::SessionOptions();
    sessionOptions->SetIntraOpNumThreads(1);
    bedarfSession = new Ort::Session(*env, BEDARF_FILE, *sessionOptions);
    beschaffungSession = new Ort::Session(*env, BESCHAFFUNG_FILE, *sessionOptions);
    predictionSession = new Ort::Session(*env, PREDICTION_FILE, *sessionOptions);
}

PredictionModule::~PredictionModule() {
    std::cout << "PredictionModule destroyed" << std::endl;
}

// void PredictionModule::predictDemand(int days) {
//     const char* prediction_input[] = {"float_input"};
//     const char* prediction_output[] = {"variable"};  
//     input_tensor_values = {300.0f, 4.0f, 8.0f, 16.0f, 6.0f, 27.0f, 58.0f, 5.0f, 58.0f, 4.0f};
//     input_shapes = {1,static_cast<int64_t>(input_tensor_values.size())};
//     future_predictions.clear();
//     for(int i = 1; i <= days; i++) {
//         auto memory_info = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
//         Ort::Value input_tensor = Ort::Value::CreateTensor<float>(
//             memory_info,
//             input_tensor_values.data(),
//             input_tensor_values.size(),
//             input_shapes.data(),
//             input_shapes.size()
//         );
//         auto output_tensors = bedarfSession->Run(
//             Ort::RunOptions{nullptr},
//             prediction_input,
//             &input_tensor,
//             1,
//             prediction_output,
//             1
//         );
//         float* output_data = output_tensors[0].GetTensorMutableData<float>();
//         std::cout << "[" << i << "]" << " Vorhergesagter Wert Random Forest: " << output_data[0] << std::endl;
//         if(input_tensor_values[2] == 8.0f) {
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
// }

// void PredictionModule::predictObtains(int days) {
//     const char* prediction_input[] = {"X"};
//     const char* prediction_output[] = {"variable"};
//     input_tensor_values = {300.0f, 4.0f, 8.0f, 16.0f, 6.0f, 27.0f, 58.0f, 5.0f, 58.0f, 4.0f};
//     input_shapes = {1,static_cast<int64_t>(input_tensor_values.size())};
//     future_predictions.clear();
//     for(int i = 1; i <= days; i++) {
//         auto memory_info = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
//         Ort::Value input_tensor = Ort::Value::CreateTensor<float>(
//             memory_info,
//             input_tensor_values.data(),
//             input_tensor_values.size(),
//             input_shapes.data(),
//             input_shapes.size()
//         );
//         auto output_tensors = beschaffungSession->Run(
//             Ort::RunOptions{nullptr},
//             prediction_input,
//             &input_tensor,
//             1,
//             prediction_output,
//             1
//         );
//         float* output_data = output_tensors[0].GetTensorMutableData<float>();
//         std::cout << "[" << i << "]" << " Vorhergesagter Wert Random Forest: " << output_data[0] << std::endl;
//         if(input_tensor_values[2] == 8.0f) {
//             input_tensor_values[2] = 0.0f;
//             input_tensor_values[0] += 1.0f;
//             if (input_tensor_values[1] == 4.0f) input_tensor_values[1] = 0.0f;
//             else input_tensor_values[1] += 1.0f;
//         } else {
//             input_tensor_values[2] += 1.0f;
//         }
//         input_tensor_values[7] = output_data[0];
//         QString predictString = "[" + QString::number(i) + "]: Beschaffung: " + QString::number(input_tensor_values[7]);
//         emit message(predictString);
//         future_predictions.push_back(input_tensor_values[7]);
//     }
// }

void PredictionModule::predictShortage(int days, std::vector<float> input_Data) {
    const char* prediction_input[] = {"float_input"};
    const char* prediction_output[] = {"variable"};
    
    input_tensor_values = input_Data;
    input_shapes = {1,static_cast<int64_t>(input_Data.size())};

    future_predictions.clear();

    for(int i = 1; i <= days; i++) {
        auto memory_info = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
        Ort::Value input_tensor = Ort::Value::CreateTensor<float>(
            memory_info,
            input_tensor_values.data(),
            input_tensor_values.size(),
            input_shapes.data(),
            input_shapes.size()
        );

        auto output_tensors = predictionSession->Run(
            Ort::RunOptions{nullptr},
            prediction_input,
            &input_tensor,
            1,
            prediction_output,
            1
        );

        float* output_data = output_tensors[0].GetTensorMutableData<float>();
        std::cout << "[" << i << "]" << " Vorhergesagter Wert Random Forest: " << output_data[0] << std::endl;

        // if(input_tensor_values[2] == 8.0f) {
        //     input_tensor_values[2] = 0.0f;
        //     input_tensor_values[0] += 1.0f;
        //     if (input_tensor_values[1] == 4.0f) input_tensor_values[1] = 0.0f;
        //     else input_tensor_values[1] += 1.0f;
        // } else {
        //     input_tensor_values[2] += 1.0f;
        // }
        // input_tensor_values[7] = output_data[0];
        QString predictString = "[" + QString::number(i) + "]: Beschaffung: " + QString::number(input_tensor_values[7]);
        emit message(predictString);
        future_predictions.push_back(input_tensor_values[7]);
    }
}