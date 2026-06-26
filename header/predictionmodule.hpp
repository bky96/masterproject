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
#include <numeric>
#include <ctime>

#include <QObject>

#include <onnxruntime_cxx_api.h>

#define BEDARF_FILE "/home/burak/workspace/masterproject/resources/predictionModell/random_forest_bedarf.onnx"
#define BESCHAFFUNG_FILE "/home/burak/workspace/masterproject/resources/predictionModell/random_forest_beschaffung.onnx"
#define PREDICTION_FILE "/home/burak/workspace/masterproject/resources/predictionModell/xgboostModel.onnx"

struct MODELFEATURES {
    float dow; //Wochentag
    float month; //Monat
    float lag_day; //Gestern
    float lag_week; //Letzte Woche
    float mean_week; //Mittelwert bis zur letzten Woche
    float std_week; //Standardabweichung bis zur letzten Woche
};

class PredictionModule : public QObject {
Q_OBJECT
private:
    Ort::Env *env;
    Ort::Session *bedarfSession, *beschaffungSession, *predictionSession;
    Ort::SessionOptions *sessionOptions;
    
    std::vector<float> input_tensor_values;
    std::vector<int64_t> input_shapes;

    std::vector<float> future_predictions;

    std::map<int, float> seasonTrend {
        {1,0.7},
        {2,0.6},
        {3,1.1},
        {4,1.2},
        {5,1.0},
        {6,0.9},
        {7,0.6},
        {8,0.8},
        {9,1.2},
        {10,1.6},
        {11,1.5},
        {12,0.8}
    };

    std::map<int, float> weekTrend {
        {0,1.1}, //Mo
        {1,1.2}, //Di
        {2,1.2}, //Mi
        {3,1.3}, //Do
        {4,1.2}, //Fr
        {5,0.5}, //Sa
        {6,0.5}, //so
    };

public:
    PredictionModule(QObject *parent = nullptr);
    ~PredictionModule();
    void predictDemand(int days);
    void predictObtains(int days);
    void predictShortage(int days, std::vector<float>input_Data);
signals:
    void message(QString);
public slots:

};

#endif //PREDICTIONMODULE_HPP