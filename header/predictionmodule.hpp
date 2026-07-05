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

/**
 * @brief Klasse fuer das Vorhersagemodul
 */
class PredictionModule : public QObject {
Q_OBJECT
private:
    //ONNX-RUNTIME Variablen
    Ort::Env *env;
    Ort::Session *predictionSession; //*bedarfSession, *beschaffungsSession;
    Ort::SessionOptions *sessionOptions;
    const char* input_name = "X";
    const char* output_name = "variable";

    //Material Liste
    Material* material;
    
    std::vector<float> future_predictions;
    
    std::list<float> historyDemand;

    int stockoutCount;
    int maxStockout;
    std::vector<int> stockoutDays;

    /**
     * @brief Kalendartag ermitteln
     * @param index Wie viele Tage aufaddiert werden soll
     * @return TUPLE [float: Wochentag, float: Monat]
     */
    std::tuple<float,float> getDate(int index);

    /**
     * @brief Tageszyklus berrechnen
     * @param data Tag / Monat
     * @param cycle Zyklen von Data [7 / 12]
     * @return TUPLE [float: data_sin, float: data_cos]
     */
    std::tuple<float,float> getCyclicData (float data, float cycle);
    
    /**
     * @brief Mittelwert berrechnen
     * @param data Eine Liste von Daten
     * @return Berechneter Mittelwert
     */
    float getMean(std::list<float> data);

    /**
     * @brief Standardabweichung berrechnen
     * @param data Eine Liste von Daten
     * @return Berechnete Standardabweichung
     */
    float getDeviation(std::list <float> data);


    /**
     * @brief Berechne ob es Tag der Lieferung ist
     * @param m Material
     * @param currentDay Aktuelle Tag
     * @return Aktualisierte Stückanzahl
     */
    int getMaterialDelivery(Material &m, int currentDay);
    
    /**
     * @brief Engpass Nachricht ausgeben
     * @param days Anzahl der Vorhersage Tagen
     */
    void printStockoutMessage(int days);



public:
    /**
     * @brief Klassen Konstruktor
     */
    PredictionModule(QObject *parent = nullptr);

    /**
     * @brief Destruktor
     */
    ~PredictionModule();

    /**
     * @brief Lagerengpass vorhersagen
     * @param days Anzahl der Tage die vorhergesagt werden sollen
     * @param currentStock Aktuelle Anzahl im Lager
     */
    void predictShortage(int days, int currentStock);
    
    /**
     * @brief Funktion um historyDemand zu fuellen
     * @param value Der Wert der reingepackt werden soll
     */
    void pushToList(float value);

signals:
    void message(QString);

public slots:

};

#endif //PREDICTIONMODULE_HPP