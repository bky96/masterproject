#ifndef RFID_HPP
#define RFID_HPP

#include <iostream>
/**
 * @brief A class that handles all the operations related to RFID
 */
class RFID {
private:    

public:
    /**
     * @brief Constructs an RFID object
     */
    RFID();

    /**
     * @brief Destroys an RFID object
     */
    ~RFID();

    /**
     * @brief Method to start scanning for Tags
     */
    void readTag();
};

#endif // RFID_HPP