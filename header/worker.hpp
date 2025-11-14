#pragma once

#include <iostream>
#include <string>
#include <map>

class Worker {
private:
    std::map<int32_t, std::string> workers;
    int32_t id;
    std::string name;

public:
    /**
     * @brief Constructs a Worker object
     */
    Worker() {
        std::cout << "Worker class initialized" << std::endl;
    }
    
    /**
     * @brief Destroys a Worker object
     */
    ~Worker() {
        std::cout << "Worker class destroyed" << std::endl;
    }

    /**
     * @brief Retrieves id
     * @return Returns ids
     */
    int32_t getId() const {
        return id;
    }

    /**
     * @brief Retrieves worker name from the given id
     * @param id The ID of the worker
     * @return The name of the worker
     */
    std::string getName(int32_t id) const {
        return workers.at(id);
    }

    /**
     * @brief Function to create a worker
     * @param newId The ID of the worker
     * @param newName The name of the worker
     */
    void createWorker(int32_t newId, const std::string& newName);
};