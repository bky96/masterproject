#include "controller.hpp"

Controller::Controller() {
    std::cout << "Controller initialized!" << std::endl;
    camera = new Camera();
    rfid = new RFID();
    loadCell = new LoadCell();
    inventoryManager = new InventoryManager();  
}

Controller::~Controller() {
    delete camera;
    delete rfid;
    delete loadCell;
    delete inventoryManager;
    std::cout << "Controller destroyed!" << std::endl;
}