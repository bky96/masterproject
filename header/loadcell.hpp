#ifndef LOAD_CELL_HPP
#define LOAD_CELL_HPP

#include <iostream>

/**
 * @brief A class that handles all the operations related to the load cell
 */
class LoadCell {
private:

public:
    /**
     * @brief Constructs a LoadCell object
     */
    LoadCell();

    /**
     * @brief Destroys a LoadCell object
     */
    ~LoadCell();

    /**
     * @brief Reads the weight from the load cell
     */
    void readWeight();
};

#endif // LOAD_CELL_HPP