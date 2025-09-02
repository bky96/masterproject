#include "worker.hpp"

void Worker::createWorker(int32_t newId, const std::string& newName)  {
    this->id = newId;
    this->name = newName;
    workers.insert({newId, newName});
    std::cout << "Worker created with ID: " << newId << " and Name: " << newName << std::endl;
}