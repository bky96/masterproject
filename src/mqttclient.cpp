#include "mqttclient.hpp"

MQTTClient::MQTTClient() {
    client = new mqtt::async_client(url, clientId);
    client->connect(connOpts);
    establishConnection();
}

MQTTClient::MQTTClient(const std::string &url, const std::string &clientId, const std::string &topic):
url(url), clientId(clientId), topic(topic) {
    client = new mqtt::async_client(url, clientId);
    client->connect(connOpts);
    establishConnection();
}

MQTTClient::~MQTTClient() {
    std::cout << "Disconnecting from the MQTT Server ..." << std::endl;
    client->disconnect();
    std::cout << "DISCONNECTED!" << std::endl;
    delete client;
}

void MQTTClient::establishConnection() {
    try {
        std::cout << "Connecting to the MQTT Server ..." << std::endl;
        mqtt::connect_response response = client->connect(connOpts)->get_connect_response();
        std::cout << "CONNECTED!" << std::endl;
        if(!response.is_session_present()) {
            std::cout << "No session present. Subscribing to topic '" << topic << "'..." << std::endl;
            client->subscribe(topic, 1);
            std::cout << "SUBSCRIBED!" << std::endl;
            consumeMessage();
        } else {
            std::cout << "Session present. Skipping subscription!" << std::endl;
        }
    } catch (const mqtt::exception& e) {
        std::cerr << e.what() << std::endl;
    }
}

void MQTTClient::consumeMessage() {
    if(!client->is_connected()) {
        std::cerr << "Client is not connected! Establish connection first" << std::endl;
        return;
    }
    try {
        client->start_consuming();
        while (true)
        {
            auto msg = client->consume_message();
            
            if(msg) {
                if(msg->get_topic() == topic && msg->to_string() == "exit") {
                    std::cout << "Exit message received. Exiting ..." << std::endl;
                    break;
                }
                
                std::cout << "Received message: " << std::endl 
                << msg->get_topic() << ": " << msg->to_string() << std::endl;
            }
            else if(!client->is_connected()) {
                std::cout << "Lost connection" << std::endl;
                break;
            }
        }        
    } catch(const mqtt::exception &e) {
        std::cerr << e.what() << std::endl;
    }
}