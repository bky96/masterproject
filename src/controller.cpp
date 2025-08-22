#include "controller.hpp"

Controller::Controller() {
    std::cout << "Controller initialized!" << std::endl;
    camera = new Camera();
    rfid = new RFID();
    loadCell = new LoadCell();
    invManager = new InventoryManager();
    dbHandler = new DatabaseHandler();
    dbHandler->connect();
    dbHandler->printTable("materials");
}

Controller::~Controller() {
    delete camera;
    delete rfid;
    delete loadCell;
    delete invManager;
    delete dbHandler;
    std::cout << "Controller destroyed!" << std::endl;
}