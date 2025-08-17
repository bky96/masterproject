#include <iostream>
#include "camera.hpp"
#include "rfid.hpp"
#include "loadcell.hpp"
#include "inventorymanager.hpp"

class Controller {

private:
    Camera* camera;
    RFID* rfid;
    LoadCell* loadCell;
    InventoryManager* inventoryManager;
    
public:  
    Controller();
    ~Controller();

};