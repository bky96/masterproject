#include <iostream>
#include "camera.hpp"
#include "rfid.hpp"
#include "loadcell.hpp"

class Controller {

private:
    Camera* camera;
    RFID* rfid;
    LoadCell* loadCell;
    
public:  
    Controller();
    ~Controller();

};