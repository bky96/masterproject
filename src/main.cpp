#include <iostream>
#include "controller.hpp"


int main() {
    std::cout << "Hello World this is Main!" << std::endl;
    Controller* controller = new Controller();
    delete controller;
    return 0;
}