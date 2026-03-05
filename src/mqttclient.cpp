#include "mqttclient.hpp"

MQTTClient::MQTTClient() {
    client = new mqtt::async_client(url, clientId);
    establishConnection();
}

MQTTClient::MQTTClient(const std::string &url, const std::string &clientId, const std::string &topic):
url(url), clientId(clientId), topic(topic) {
    client = new mqtt::async_client(url, clientId);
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
        emit mqttMessage("Connecting to the MQTT Server ...");
        mqtt::connect_response response = client->connect(connOpts)->get_connect_response();
        emit mqttMessage("CONNECTED!");
        if(!response.is_session_present()) {
            emit mqttMessage("No session present. Subscribing to topic '" + QString::fromStdString(topic) + "'...");
            client->subscribe(topic, 1);
            emit mqttMessage("SUBSCRIBED");
        } else {
            emit mqttMessage("Session present. Skipping subscription!");
        }
    } catch (const mqtt::exception& e) {
        std::cerr << e.what() << std::endl;
    }
}

void MQTTClient::consumeMessage(const std::string& exitMessage) {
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
                if(msg->get_topic() == topic && msg->to_string() == exitMessage) {
                    emit mqttMessage("Exit message received. \n At topic " + QString::fromStdString(msg->get_topic()));
                    break;
                }
                emit mqttMessage("Received message: \n" + QString::fromStdString(msg->get_topic()) + ": \t" + QString::fromStdString(msg->to_string()));
            }
            else if(!client->is_connected()) {
                emit mqttMessage("Lost connection");
                break;
            }
        }        
    } catch(const mqtt::exception &e) {
        std::cerr << e.what() << std::endl;
    }
}