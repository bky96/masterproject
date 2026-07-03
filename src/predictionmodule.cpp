#include "predictionmodule.hpp"


PredictionModule::PredictionModule(QObject *parent) : QObject(parent) {
    std::cout << "PredictionModule initialized" << std::endl;
    env = new Ort::Env(ORT_LOGGING_LEVEL_WARNING, "PredictionModule");
    sessionOptions = new Ort::SessionOptions();
    sessionOptions->SetIntraOpNumThreads(1);
    predictionSession = new Ort::Session(*env, PREDICTION_FILE, *sessionOptions);
    material = new Material("Bipolarplatte",0,96,4,380,3);
}


PredictionModule::~PredictionModule() {
    std::cout << "PredictionModule destroyed" << std::endl;
}


void PredictionModule::predictShortage(int days, int currentStock) {    
    material->setStockAmount(currentStock);
    stockoutCount = 0;
    maxStockout = 0;
    stockoutDays.clear();
    future_predictions.clear();
    
    if(historyDemand.empty()) {
        std::cerr << "No history demand to predict on, please make sure there are data in the database!" << std::endl;
        return;
    }

    for(int i = 0; i <= days; i++) {
        int currentDayAmount = getMaterialDelivery(*material,i);

        auto [dow, month] = getDate(i);
        auto [dow_sin, dow_cos] = getCyclicData(dow,7.0);
        auto [month_sin, month_cos] = getCyclicData(month, 12.0);
        float lagDay = historyDemand.front();
        float lagWeek = historyDemand.back();
        float meanWeek = getMean(historyDemand);
        float stdWeek = getDeviation(historyDemand);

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

        auto output_tensors = predictionSession->Run(
            Ort::RunOptions{nullptr},
            &input_name,
            &input_tensor,
            1,
            &output_name,
            1
        );
        float* output_data = output_tensors[0].GetTensorMutableData<float>();
        
        float todaysDemand = output_data[0];
        future_predictions.push_back(todaysDemand);
        std::cout << "[Day " << i << "]" << " Predicted Demand: " << todaysDemand << std::endl;
        std::cout << "Stock Amount at the beginning of the day: " << material->getStockAmount() << std::endl;
        float futureStock = material->getStockAmount() - todaysDemand;
        if(futureStock < 0 ) futureStock = 0;
        std::cout << "At the End of the Day the Stock Amount will be " << futureStock << std::endl;
        if(futureStock <= material->getSafetyStock()) {
            std::cout << "Stock lower then current SafetyStock!" << std::endl;
            stockoutCount++;
            stockoutDays.push_back(i);
        }
        material->setStockAmount(futureStock);
        std::cout << std::endl;
    }
    printStockoutMessage(days);
}


void PredictionModule::pushToList(float value) {
    historyDemand.push_front(value);
    if(historyDemand.size() > 7) historyDemand.pop_back();
}


std::tuple<float,float> PredictionModule::getDate(int index) {
    std::time_t timestamp;
    time(&timestamp);
    timestamp += index * 86400; //86400s
    struct tm dateTime = *localtime(&timestamp);
    int day = dateTime.tm_mday;
    float dow = static_cast<float>(dateTime.tm_wday);
    float month  = static_cast<float>(dateTime.tm_mon + 1);
    int year = dateTime.tm_year;
    if(dow==0.0) { 
        dow = 6.0;
    } else { 
        dow = dow - 1.0;
    }
    std::cout << "[" << index+1 << "]\t" << "DayOfWeek: " << dow << "\tDatum: " << day << "-" << month << "-" << year << std::endl;
    return {dow, month};
}


std::tuple<float,float> PredictionModule::getCyclicData(float data, float cycle) {
    float cycle_sin = std::sin(2* M_PI * data / cycle);
    cycle_sin = std::round(cycle_sin * 10000.0f) / 10000.0f; 
    float cycle_cos = std::cos(2* M_PI * data/ cycle);
    cycle_cos = std::round(cycle_cos * 10000.0f) / 10000.0f;
    return {cycle_sin, cycle_cos};
}


float PredictionModule::getMean(std::list<float> data) {
    float sum = std::accumulate(data.begin(),data.end(),0.0);
    float mean = sum / data.size();
    return mean;
}


float PredictionModule::getDeviation(std::list<float>data) {
    float mean = getMean(data);
    float numSum = 0.0;
    for(auto it: data) {
        numSum += (it - mean) * (it - mean);
    }
    return std::sqrt(numSum / static_cast<float>(data.size()-1));
}


int PredictionModule::getMaterialDelivery(Material &m, int currentDay) {
    int deliveryTime = m.getDeliveryTime();
    int deliveryWithOffset = currentDay - m.getOffset();
    if (deliveryWithOffset < 0) return 0;
    if(deliveryWithOffset % deliveryTime == 0) { //Tag der Lieferung
        std::cout << "ES IST TAG DER LIEFERUNG" << std::endl
        << "ES WURDEN " << m.getDeliveryAmount() << " Materialien geliefert!" << std::endl;
        int changeAmount = material->getStockAmount() + m.getDeliveryAmount();
        m.addStockAmount(changeAmount);
        return m.getStockAmount();
    }   
    return 0;
}


void PredictionModule::printStockoutMessage(int days) {
    std::cout << std::endl << std::endl;
    QString msg = QString(
        "PREDICTING STOCK SHORTAGE FOR THE NEXT: " + QString::number(days) + " days!\n"
        + "=================================================\n"
        + "Material: \t" + QString::fromStdString(material->getName()) + "\n"
        + "Current amount: \t" + QString::number(material->getStockAmount()) + "\n"
        + "Next delivery will be in " + QString::number(material->getDeliveryTime()) + " days, with " 
        + QString::number(material->getDeliveryAmount()) + " materials!\n"
        + "=================================================\n"
    );
    if(stockoutCount != 0) {
        msg.append("Predicted Stockouts " + QString::number(stockoutCount) + " it will be in days:\n");
        for(auto it: stockoutDays) msg.append(" Day: " + QString::number(it) + " "); 
    } else {
        msg.append("No stockouts have been predicted in the next " + QString::number(days) + " days!");
    }
    emit message(msg);
    // std::cout << "PREDICTING STOCK SHORTAGE FOR THE NEXT: " << days << " days!" << std::endl
    // << "===============================================" << std::endl
    // << "Material: " << material->getName() << std::endl
    // << "Current amount: " << material->getStockAmount() << std::endl
    // << "Next delivery will be in " << material->getDeliveryTime() << " days, with " 
    // << material->getDeliveryAmount() << " materials!" << std::endl
    // << "===============================================" << std::endl;
    // if(stockoutCount != 0) {
    //     std::cout << "Predicted Stockouts " << stockoutCount << " it will be in days:" << std::endl;
    //     for(auto it: stockoutDays) std::cout << " Day: " << it << " ";    
    // } else {
    //     std::cout << "No stockouts have been predicted in the next " << days << " days!" <<std::endl;
    // }
    // std::cout << std::endl << std::endl;
}