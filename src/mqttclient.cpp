#include "mqttclient.hpp"

MQTTClient::MQTTClient() {
    client = new mqtt::async_client(url, clientId);
}

MQTTClient::MQTTClient(const std::string &url, const std::string &clientId):
url(url), clientId(clientId) {
   client = new mqtt::async_client(url, clientId);
}

MQTTClient::~MQTTClient() {
    client->disconnect();
    std::cout << "DISCONNECTED from the MQTT Server!" << std::endl;
    delete client;
}

bool MQTTClient::establishConnection(const std::vector<std::string> &topics, const std::vector<int> &qos ) {
    try {
        for(auto t: topics) std::cout << t << " ";
        std::cout << std::endl;
        for(auto q: qos) std::cout << q << " ";
        std::cout << std::endl;
        mqtt::connect_response response = client->connect(connOpts)->get_connect_response();
        std::cout << "CONNECTED to the MQTT Server ..." << std::endl;
        if(!response.is_session_present()) {
            client->subscribe(mqtt::string_collection::create(topics),qos)->wait();
            std::cout << "SUBSCRIBED to topic '" << topic << "'..." << std::endl;
        } else {
            std::cout << "Session present. Skipping subscription!" << std::endl;
        }
        return true;
    } catch (const mqtt::exception& e) {
        std::cerr << e.what() << std::endl;
        return false;
    }
}

bool MQTTClient::disconnect() {
    client->disconnect();
    if(client->is_connected()) {
        std::cout << "Failed to disconnect" << std::endl;
        return false;
    }
    std::cout << "DISCONNECT from MQTT Server!" << std::endl;
    return true;
}

void MQTTClient::consumeMessage(const std::string& exitMessage) {
    if(!client->is_connected()) {
        std::cerr << "Client is not connected! Establish connection first" << std::endl;
        //establishConnection();
        //return;
    }
    try {
        client->start_consuming();
        while (true)
        {
            auto msg = client->consume_message();
            std::string tempMsg = "";
            if(msg) {
                if(msg->get_topic() == topic && msg->to_string().find(exitMessage) != std::string::npos) {
                    std::cout << "Box found in shelf " << msg->get_topic() << std::endl;
                    client->stop_consuming();
                    break;
                }
                if(msg->to_string() == tempMsg) {
                    std::cout << "Ignoring duplicate message" << std::endl;
                }
                std::cout << "Received message in Topic " << msg->get_topic() << ": " << msg->to_string() << std::endl;
                //emit mqttMessage("Received message in Topic (\"" + QString::fromStdString(msg->get_topic()) + "\"): \n" + QString::fromStdString(msg->to_string()));
                tempMsg = msg->to_string();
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

void MQTTClient::consumeMessageOnce() {
    if(!client->is_connected()) {
        std::cerr << "Client is not connected! Establish connection first" << std::endl;
        return;
    }
    try
    {
        client->start_consuming();
        auto msg = client->consume_message();
        if(msg) {
            std::cout << "Received message: "<< msg->get_topic()  << " " << msg->to_string();
            emit mqttMessage(QString::fromStdString(msg->get_topic()),QString::fromStdString(msg->to_string()));
        } else if(!client->is_connected()) {
            std::cout << "Lost connection" << std::endl;
        } else if (msg == nullptr) {
            std::cout << "Message was empty" << std::endl;
        }
        client->stop_consuming();
    }
    catch(const mqtt::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
}

void MQTTClient::stopConsuming() {
    if(client->is_connected()) {
        client->stop_consuming();
        std::cout << "Stopped consuming messages from MQTT server!" << std::endl;
    }
}