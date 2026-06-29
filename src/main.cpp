/**
 * TODO: - Go through project and clean up deprecated files and comments.
 * - Graphwindow not working anymore since database structure has changed.
 */
#include "mainwindow.hpp"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}

// TEST ONE MORE TIME THEN DELETE
// #include <iostream>
// #include "rfid.hpp"

// int main(int argc, char** argv) {
//   RFID* rfid = new RFID();
//   int fach = rfid->testRun();
//   std::cout << "BPZ Kiste wurde in Fach: " << fach << std::endl;
//   return 0;
// }

// #include <iostream>
// #include <algorithm>
// #include <cstdint>
// #include <cassert>
// #include <cstddef>
// #include <sstream>
// #include <fstream>
// #include <string>
// #include <vector>
// #include <list>
// #include <ctime>
// #include <cmath>
// #include <tuple>
// #include <onnxruntime_cxx_api.h>
// #include "databasehandler.hpp"
// #include "predictionmodule.hpp"


// std::string print_shape(const std::vector<std::int64_t>& v) {
//     std::stringstream ss;
//     for (std::size_t i = 0; i < v.size(); i++) ss << v[i] << " x ";
//     ss << v[v.size() - 1];
//     return ss.str();
// }

// int main(int argc, char **argv) {
    
//     // std::time_t timestamp;
//     // time(&timestamp);
//     // std::cout << ctime(&timestamp);
//     // struct tm dateTime = *localtime(&timestamp);
//     // int day = dateTime.tm_mday;
//     // float dow = dateTime.tm_wday;
//     // if (dow == 0) dow = 6;
//     // else dow -= 1;
//     // std::cout << "DayOfWeek:" << dow << std::endl;
//     // float month = dateTime.tm_mon;
//     // month += 1;
//     // std::cout << "Month:" << month << std::endl;
//     //auto [dow_sin, dow_cos] = getCyclicData((float)dow, 7.0);
//     //auto [month_sin, month_cos] = getCyclicData((float)month, 12.0);
//     //std::cout << "DayOfWeek sin: " << dow_sin << "; cos: " << dow_cos << std::endl;
//     //std::cout << "Month sin: " << month_sin << "; cos: " << month_cos << std::endl;  
    
//     PredictionModule pred;
//     //ESTABLISH DATABASE CONNECTION
//     DatabaseHandler dbHandler;
//     dbHandler.connect();
//     //float lagDay = dbHandler.getLagData(1);
//     //float lagWeek = dbHandler.getLagData(7);

//     for (int i = 7; i > 0; i--) pred.pushToList(static_cast<float>(dbHandler.getLagData(i))); //historyDemand.push_back(dbHandler.getLagData(i));    
//     int count = 0;
//     std::vector<int> currentDBStock = dbHandler.getDataFromTable<int>("materials","stock_amount");
//     //for (auto it: historyDemand) std::cout << "[" << ++count << "]: " << it << std::endl;
//     //for (int i = 0; i < 30; i++) { getDate(i);}
//     //float meanWeek = getMean(historyDemand);
//     //float stdWeek = getDeviation(historyDemand);
    
//     dbHandler.disconnect();
    
//     std::cout << "====================" << std::endl;
    
//     //PREDICT MODEL
//     std::cout << "ONNX Runtime C++ API" << std::endl;
//     std::string model_path = "/home/burak/workspace/masterproject/resources/predictionModell/xgboostModel.onnx";
    
//     //Setup ONNX Runtime environment
//     Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "RFInterface");
//     Ort::SessionOptions sessionOptions;
//     sessionOptions.SetIntraOpNumThreads(1);
//     Ort::Session session(env, model_path.c_str(), sessionOptions);

//     const char* input_names[] = {"X"};
//     const char* output_names[] = {"variable"};

//     // Eingangsvariable: 'dayofweek', 'month', 'dayofweek_sin', 'dayofweek_cos', 'month_sin','month_cos', 'lagDay', 'lagWeek', 'meanWeek', 'stdWeek'
//     //std::vector<float> input_tensor_values = {dow, month, dow_sin, dow_cos, month_sin, month_cos, lagDay, lagWeek, meanWeek, stdWeek };
//     //std::vector<int64_t> input_shapes = {1,static_cast<int64_t>(input_tensor_values.size())};
//     std::cout << std::endl << std::endl;
//     std::vector<float> future_predictions;
//     pred.predictShortage(30,currentDBStock.at(0));

//     // for (int i = 0; i <= 30; i++) {
//     //     std::cout << "==============================" << std::endl;
//     //     //PROCESSING INPUT DATA
//     //     auto [dow, month] = getDate(i);
//     //     auto [dow_sin, dow_cos] = getCyclicData(dow,7.0);
//     //     auto [month_sin, month_cos] = getCyclicData(month, 12.0);
//     //     float lagDay = historyDemand.front();
//     //     float lagWeek = historyDemand.back();
//     //     float meanWeek = getMean(historyDemand);
//     //     float stdWeek = getDeviation(historyDemand);
//     //     printf(
//     //         "INPUT VALUES FOR DEMAND PREDICTION:\n"
//     //         "DOW: %f\n"
//     //         "MONTH: %f\n"
//     //         "DOW_SIN: %f\n"
//     //         "DOW_COS: %f\n"
//     //         "MONTH_SIN: %f\n"
//     //         "MONTH_COS: %f\n"
//     //         "LagDay: %f\n"
//     //         "LagWeek: %f\n"
//     //         "meanWeek: %f\n"
//     //         "stdWeek: %f\n",
//     //     dow,month,dow_sin,dow_cos,month_sin,month_cos,lagDay,lagWeek,meanWeek,stdWeek);
//     //     //-------------------------------
//     //     std::cout << "===================================" << std::endl;
//     //     std::vector<float> input_tensor_values = {dow, month, dow_sin, dow_cos, month_sin, month_cos, lagDay, lagWeek, meanWeek, stdWeek };
//     //     std::vector<int64_t> input_shapes = {1,static_cast<int64_t>(input_tensor_values.size())};
//     //     auto memory_info = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
//     //     Ort::Value input_tensor = Ort::Value::CreateTensor<float>(
//     //         memory_info,
//     //         input_tensor_values.data(),
//     //         input_tensor_values.size(),
//     //         input_shapes.data(),
//     //         input_shapes.size()
//     //     );
//     //     auto output_tensors = session.Run(
//     //         Ort::RunOptions{nullptr},
//     //         input_names,
//     //         &input_tensor,
//     //         1,
//     //         output_names,
//     //         1
//     //     );
//     //     float* output_data = output_tensors[0].GetTensorMutableData<float>();
//     //     std::cout << "[Tag " << i << "] Vorhergesagter Wert: " << output_data[0] << std::endl;
//     //     pushList(output_data[0]);
//     // }

//     return 0;
// }