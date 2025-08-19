#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

#include <iostream>
#include "camera.hpp"
#include "rfid.hpp"
#include "loadcell.hpp"
#include "inventorymanager.hpp"
#include "databasehandler.hpp"

class Controller {

private:
    Camera* camera;
    RFID* rfid;
    LoadCell* loadCell;
    InventoryManager* invManager;
    DatabaseHandler* dbHandler;

public:  
    Controller();
    ~Controller();

};

#endif // CONTROLLER_HPP