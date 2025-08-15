#include "controller.hpp"

Controller::Controller() {
    std::cout << "Hello World this is class Controller!" << std::endl;
    camera = new Camera();
    rfid = new RFID();
    loadCell = new LoadCell();
}

Controller::~Controller() {
    delete camera;
    delete rfid;
    delete loadCell;
}