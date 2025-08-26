#include "controller.hpp"

Controller::Controller() {
    std::cout << "Controller initialized!" << std::endl;
    camera = new Camera();
    rfid = new RFID();
    loadCell = new LoadCell();
    invManager = new InventoryManager();
    dbHandler = new DatabaseHandler();
    dbHandler->connect();
    dbHandler->printTable("materials", {});
    std::cout << std::endl << std::endl;
    dbHandler->addAmountToMaterial("materials", 2, 10);
    dbHandler->addAmountToMaterial("materials", 3, 5);
    dbHandler->addAmountToMaterial("materials", 4, 15);
    dbHandler->printTable("materials",{"id", "name", "stock_amount"});
    std::cout << std::endl << std::endl;
    dbHandler->removeAmountFromMaterial("materials",2, 10);
    dbHandler->removeAmountFromMaterial("materials",3, 5);
    dbHandler->removeAmountFromMaterial("materials",4, 15);
    dbHandler->printTable("materials",{"id", "name", "stock_amount"});
}

Controller::~Controller() {
    delete camera;
    delete rfid;
    delete loadCell;
    delete invManager;
    delete dbHandler;
    std::cout << "Controller destroyed!" << std::endl;
}