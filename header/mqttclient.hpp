#ifndef MQTTCLIENT_HPP
#define MQTTCLIENT_HPP

#include <cctype>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>
#include <thread>

#include "mqtt/async_client.h"
#include "mqtt/string_collection.h"

#include <QObject>

class MQTTClient : public QObject {

    Q_OBJECT

private:
    std::string url;
    std::string clientId;
    std::string topic;

    mqtt::string_collection multipleTopics;
    mqtt::async_client* client;
    mqtt::connect_options connOpts = mqtt::connect_options_builder().keep_alive_interval(std::chrono::seconds(45)).clean_session().finalize();

public:
    MQTTClient();
    MQTTClient(const std::string& url, const std::string &clientId, const std::string &topic);
//    MQTTClient(const std::string& url, const std::string &clientId, const std::vector<std::string> &topics);
    ~MQTTClient();

    void consumeMessage(const std::string& exitMessage);
    void consumeMessageOnce();
    bool establishConnection();
    bool disconnect();

public slots:
    void stopConsuming();

signals:
    void mqttMessage(QString);
};

#endif // MQTTCLIENT_HPP