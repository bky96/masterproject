#ifndef PREDICTIONMODULE_HPP
#define PREDICTIONMODULE_HPP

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
#include <tuple>
#include <numeric>
#include <ctime>

#include <QObject>

#include <onnxruntime_cxx_api.h>

#include "material.hpp"

#define PREDICTION_FILE "/home/burak/workspace/masterproject/resources/predictionModell/xgboostModel.onnx"


class PredictionModule : public QObject {
Q_OBJECT
private:
    Ort::Env *env;
    Ort::Session *bedarfSession, *beschaffungSession, *predictionSession;
    Ort::SessionOptions *sessionOptions;
    Material* material;
    std::vector<float> future_predictions;
    std::list<float> historyDemand;

    const char* input_name = "X";
    const char* output_name = "variable";

    int stockoutCount;
    int maxStockout;
    std::vector<int> stockoutDays;

public:
    PredictionModule(QObject *parent = nullptr);
    ~PredictionModule();
    void predictShortage(int days, int currentStock);
    
    void pushToList(float value);

    std::tuple<float,float> getDate(int index);
    std::tuple<float,float> getCyclicData (float data, float cycle);
    
    float getMean(std::list<float> data);
    float getDeviation(std::list <float> data);

    int getMaterialDelivery(Material &m, int currentDay);
    void printStockoutMessage(int days);

    signals:
    void message(QString);
public slots:

};

#endif //PREDICTIONMODULE_HPP