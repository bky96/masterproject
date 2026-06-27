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
    Material() {
        this->name="";
        this->stockAmount=100;
        this->safetyStock=35;
        this->deliveryTime=2;
        this->deliveryAmount=250;
        this->offset=0;
    };

    Material(std::string name = "", int stockAmount = 0, int safetyStock = 0, 
        int deliveryTime = 0, int deliveryAmount = 0, int offset = 0):
    name(name), stockAmount(stockAmount), safetyStock(safetyStock), 
    deliveryTime(deliveryTime), deliveryAmount(deliveryAmount), offset(offset)
    {};

    ~Material();
    
    //GETTER & SETTER FOR name
    std::string getName() { return this->name; };
    void setName(std::string name) { this->name = name; };
    
    //GETTER & SETTER FOR stockAmount
    int getStockAmount() { return this->stockAmount; };
    void setStockAmount(int amount) { this->stockAmount = amount; };
    void addStockAmount(int amount) { this->stockAmount += amount; };
    
    //GETTER & SETTER FOR safetyStock
    int getSafetyStock() { return this->safetyStock; };
    void setSafetyStock(int amount) { this->safetyStock = amount; };

    //GETTER & SETTER FOR deliveryTime
    int getDeliveryTime() { return this->deliveryTime; };
    void setDeliveryTime(int days) { this->deliveryTime = days; };
    
    //GETTER & SETTER FOR deliveryAmount
    int getDeliveryAmount() { return this->deliveryAmount; };
    void setDeliveryAmount(int amount) { this->deliveryAmount = amount; };
    
    //GETTER & SETTER FOR offset
    int getOffset() { return this->offset; };
    void setOffset(int offsetDays) { this->offset = offsetDays; };
};

#endif //MATERIAL_HPP