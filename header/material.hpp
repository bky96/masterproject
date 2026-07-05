#ifndef MATERIAL_HPP
#define MATERIAL_HPP

#include <iostream>
#include <utility>
#include <string>
#include <vector>
#include <ctime>
#include <chrono>


class Material {
private:
    std::string name;
    int stockAmount;
    int safetyStock;
    int deliveryTime;
    int deliveryAmount;
    int offset;

public:

    /**
     * @brief Konstruktor
     */
    Material() {
        this->name="";
        this->stockAmount=100;
        this->safetyStock=35;
        this->deliveryTime=2;
        this->deliveryAmount=250;
        this->offset=0;
    };

    /**
     * @brief Konstruktor 
     */
    Material(std::string name = "", int stockAmount = 0, int safetyStock = 0, 
        int deliveryTime = 0, int deliveryAmount = 0, int offset = 0):
    name(name), stockAmount(stockAmount), safetyStock(safetyStock), 
    deliveryTime(deliveryTime), deliveryAmount(deliveryAmount), offset(offset)
    {};

    /**
     * @brief Destruktor
     */
    ~Material();
    
    //GETTER & SETTER Name
    std::string getName() { return this->name; };
    void setName(std::string name) { this->name = name; };
    
    //GETTER & SETTER Stueckanzahl
    int getStockAmount() { return this->stockAmount; };
    void setStockAmount(int amount) { this->stockAmount = amount; };
    void addStockAmount(int amount) { this->stockAmount += amount; };
    
    //GETTER & SETTER Sicherheitsbestand
    int getSafetyStock() { return this->safetyStock; };
    void setSafetyStock(int amount) { this->safetyStock = amount; };

    //GETTER & SETTER Lieferzeit
    int getDeliveryTime() { return this->deliveryTime; };
    void setDeliveryTime(int days) { this->deliveryTime = days; };
    
    //GETTER & SETTER Liefermenge
    int getDeliveryAmount() { return this->deliveryAmount; };
    void setDeliveryAmount(int amount) { this->deliveryAmount = amount; };
    
    //GETTER & SETTER OFFSET Liefertag
    int getOffset() { return this->offset; };
    void setOffset(int offsetDays) { this->offset = offsetDays; };
};

#endif //MATERIAL_HPP