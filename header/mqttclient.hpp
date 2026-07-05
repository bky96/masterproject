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

/**
 * @brief Klasse um MQTT Klient aufzusetzen
 */
class MQTTClient : public QObject {

    Q_OBJECT

private:
    std::string url;
    std::string clientId;
    std::string topic;

    mqtt::async_client* client;
    mqtt::connect_options connOpts = mqtt::connect_options_builder().keep_alive_interval(std::chrono::seconds(45)).clean_session().finalize();

public:
    /**
     * @brief Konstruktor
     */
    MQTTClient();

    /**
     * @brief Konstruktor
     * @param url IP Adresse vom Broker
     * @param clientID Name fuer den Klienten
    */
    MQTTClient(const std::string& url, const std::string &clientId);
    ~MQTTClient();

    /**
     * @brief Liest Nachrichten bis der erwartete ExitMessage auftaucht
     * @param exitMessage Exit Nachricht, um das abhoeren zu stoppen
     */
    void consumeMessage(const std::string& exitMessage);

    /**
     * @brief Einmal eine Nachricht abfangen
     */
    void consumeMessageOnce();
    
    /**
     * @brief Verbindung zum MQTT Broker aufbauen
     * @param topics Vector Typ um einen oder mehrere Topics zu abonnieren
     * @param qos Quality Of Service korrespondierend mit den Topics
     * @return true = verbunden , false = nicht verbunden
     */
    bool establishConnection(const std::vector<std::string> &topics, const std::vector<int> &qos);

    /**
     * @brief Verbindung trennnen
     * @return true = getrennt, false = nicht getrennt
     */
    bool disconnect();

public slots:
    /**
     * @brief Stoppe das Lesen der Nachricht von MQTT
     */
    void stopConsuming();

signals:
    /**
     * @brief Sende die erhalten MQTT Nachricht an eine Klasse
     * @param topic Topic
     * @param message Nachricht 
     */
    void mqttMessage(QString topic, QString message);
};

#endif // MQTTCLIENT_HPP