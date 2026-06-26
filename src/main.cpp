/**
 * TODO: Go through project and clean up deprecated files and comments.
 */
// #include "mainwindow.hpp"
// int main(int argc, char *argv[])
// {
//     QApplication a(argc, argv);
//     MainWindow w;
//     w.show();
//     return a.exec();
// }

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

#include <iostream>
#include <algorithm>
#include <cstdint>
#include <cassert>
#include <cstddef>
#include <sstream>
#include <fstream>
#include <string>
#include <vector>
#include <list>
#include <ctime>
#include <cmath>
#include <tuple>
#include <onnxruntime_cxx_api.h>
#include "databasehandler.hpp"

//#define FILEPATH "../ressources/databaseTable.csv"
//#define dbURI "user=admin password=admin host=localhost port=5432 dbname=warehouse"
//#define nameWidth 5

std::list<float> historyDemand;

std::string print_shape(const std::vector<std::int64_t>& v) {
    std::stringstream ss;
    for (std::size_t i = 0; i < v.size(); i++) ss << v[i] << " x ";
    ss << v[v.size() - 1];
    return ss.str();
}

std::tuple<float, float> getCyclicData (float data, float cycle) {
    float cycle_sin = std::sin(2* M_PI * data / cycle);
    cycle_sin = std::round(cycle_sin * 10000.0f) / 10000.0f; // Auf 4 Nachkommastellen runden
    float cycle_cos = std::cos(2* M_PI * data/ cycle);
    cycle_cos = std::round(cycle_cos * 10000.0f) / 10000.0f; // Auf 4 Nachkommastellen runden
    return {cycle_sin, cycle_cos};
}

float getMean(std::list<float> data) {
    float sum = std::accumulate(data.begin(),data.end(),0.0);
    float mean = sum / data.size();
    return mean;
}

float getDeviation(std::list<float> data) {
    float mean = getMean(data);
    float numSum = 0.0;
    for(auto it: data) {
        numSum += (it - mean) * (it - mean);
    }
    return std::sqrt(numSum / static_cast<float>(data.size()-1));
}

std::tuple<float,float> getDate(int index) {
    std::time_t timestamp;
    time(&timestamp);
    timestamp += index * 86400; //86400 steht für ein Tag in sekunden
    struct tm dateTime = *localtime(&timestamp);
    int day = dateTime.tm_mday;
    float dow = static_cast<float>(dateTime.tm_wday);
    float month  = static_cast<float>(dateTime.tm_mon + 1); // 0 index
    int year = dateTime.tm_year;
    if(dow==0.0){ 
        dow = 6.0;
    }
    else{ 
        dow = dow - 1.0;
    }
    std::cout << "[" << index+1 << "]\t" << "DayOfWeek: " << dow << "\tDatum: " << day << "-" << month << "-" << year << std::endl;
    return {dow, month};
}

void pushList(float value) {
    historyDemand.push_front(value);
    if(historyDemand.size() > 7) historyDemand.pop_back();
}


int main(int argc, char **argv) {
    
    // std::time_t timestamp;
    // time(&timestamp);
    // std::cout << ctime(&timestamp);
    // struct tm dateTime = *localtime(&timestamp);
    // int day = dateTime.tm_mday;
    // float dow = dateTime.tm_wday;
    // if (dow == 0) dow = 6;
    // else dow -= 1;
    // std::cout << "DayOfWeek:" << dow << std::endl;
    // float month = dateTime.tm_mon;
    // month += 1;
    // std::cout << "Month:" << month << std::endl;
    
    //auto [dow_sin, dow_cos] = getCyclicData((float)dow, 7.0);
    //auto [month_sin, month_cos] = getCyclicData((float)month, 12.0);
    //std::cout << "DayOfWeek sin: " << dow_sin << "; cos: " << dow_cos << std::endl;
    //std::cout << "Month sin: " << month_sin << "; cos: " << month_cos << std::endl;  
    
    //ESTABLISH DATABASE CONNECTION
    DatabaseHandler dbHandler;
    dbHandler.connect();
    //float lagDay = dbHandler.getLagData(1);
    //float lagWeek = dbHandler.getLagData(7);
    


    for (int i = 1; i <= 7; i++) historyDemand.push_back(dbHandler.getLagData(i));
    
    int count = 0;
    for (auto it: historyDemand) std::cout << "[" << count++ << "]: " << it << std::endl;
    
    //for (int i = 0; i < 30; i++) { getDate(i);}
    //float meanWeek = getMean(historyDemand);
    //float stdWeek = getDeviation(historyDemand);
    
    dbHandler.disconnect();
    
    std::cout << "====================" << std::endl;
    
    //PREDICT MODEL
    std::cout << "ONNX Runtime C++ API" << std::endl;
    std::string model_path = "/home/burak/workspace/masterproject/resources/predictionModell/xgboostModel.onnx";
    
    //Setup ONNX Runtime environment
    Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "RFInterface");
    Ort::SessionOptions sessionOptions;
    sessionOptions.SetIntraOpNumThreads(1);
    Ort::Session session(env, model_path.c_str(), sessionOptions);

    const char* input_names[] = {"X"};
    const char* output_names[] = {"variable"};

    // Eingangsvariable: 'dayofweek', 'month', 'dayofweek_sin', 'dayofweek_cos', 'month_sin','month_cos', 'lagDay', 'lagWeek', 'meanWeek', 'stdWeek'
    //std::vector<float> input_tensor_values = {dow, month, dow_sin, dow_cos, month_sin, month_cos, lagDay, lagWeek, meanWeek, stdWeek };
    //std::vector<int64_t> input_shapes = {1,static_cast<int64_t>(input_tensor_values.size())};

    std::vector<float> future_predictions;

    for (int i = 0; i < 30; i++) {
        std::cout << "==============================" << std::endl;
        //PROCESSING INPUT DATA
        auto [dow, month] = getDate(i);
        auto [dow_sin, dow_cos] = getCyclicData(dow,7.0);
        auto [month_sin, month_cos] = getCyclicData(month, 12.0);
        float lagDay = historyDemand.front();
        float lagWeek = historyDemand.back();
        float meanWeek = getMean(historyDemand);
        float stdWeek = getDeviation(historyDemand);
        printf(
            "INPUT VALUES FOR DEMAND PREDICTION:\n"
            "DOW: %f\n"
            "MONTH: %f\n"
            "DOW_SIN: %f\n"
            "DOW_COS: %f\n"
            "MONTH_SIN: %f\n"
            "MONTH_COS: %f\n"
            "LagDay: %f\n"
            "LagWeek: %f\n"
            "meanWeek: %f\n"
            "stdWeek: %f\n",
        dow,month,dow_sin,dow_cos,month_sin,month_cos,lagDay,lagWeek,meanWeek,stdWeek);
        //-------------------------------
        std::cout << "===================================" << std::endl;
        std::vector<float> input_tensor_values = {dow, month, dow_sin, dow_cos, month_sin, month_cos, lagDay, lagWeek, meanWeek, stdWeek };
        std::vector<int64_t> input_shapes = {1,static_cast<int64_t>(input_tensor_values.size())};

        auto memory_info = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
        Ort::Value input_tensor = Ort::Value::CreateTensor<float>(
            memory_info,
            input_tensor_values.data(),
            input_tensor_values.size(),
            input_shapes.data(),
            input_shapes.size()
        );

        auto output_tensors = session.Run(
            Ort::RunOptions{nullptr},
            input_names,
            &input_tensor,
            1,
            output_names,
            1
        );
        float* output_data = output_tensors[0].GetTensorMutableData<float>();
        std::cout << "[Tag " << i+1 << "] Vorhergesagter Wert: " << output_data[0] << std::endl;
        pushList(output_data[0]);
    }
    return 0;
}