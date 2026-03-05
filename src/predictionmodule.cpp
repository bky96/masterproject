#include "predictionmodule.hpp"

PredictionModule::PredictionModule(QObject *parent) : QObject(parent) {
    std::cout << "PredictionModule initialized" << std::endl;

}

PredictionModule::~PredictionModule() {
    std::cout << "PredictionModule destroyed" << std::endl;
}