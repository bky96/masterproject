// #ifndef SENSOR_HPP
// #define SENSOR_HPP

// #include <atomic>

// #include <QObject>
// #include <QString>

// #include "mqttclient.hpp"

// class Sensor: private QObject {
//     Q_OBJECT

// private:
//     std::atomic<bool> active;
//     QString name;
//     MQTTClient* client;

// public:
//     Sensor(QString name, QObject* parent = nullptr) :
//     name(name), QObject(parent), active(false) {}; 
    
//     virtual ~Sensor();

// public slots:

//     virtual void run();
//     virtual void start();
//     virtual void stop();

// signals:
//     void sensorInitialized(bool);
//     void sensorActive(bool);
//     void sensorMessage(QString);

// };

// #endif //SENSOR_HP,3P