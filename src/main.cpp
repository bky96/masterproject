/**
 * TODO: Go through project and clean up deprecated files and comments.
 */

#include "mainwindow.hpp"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    MainWindow w;
    w.show();

    return a.exec();
}

// #include "mqtt/async_client.h"
// #include <QJsonArray>
// #include <QJsonObject>
// #include <QByteArray>
// #include <QJsonDocument>
// #include <QJsonParseError>

// #define MQTT_URL "mqtt://localhost:1885"
// #define RFID_TOPIC "F5"
// #define LOADCELL_TOPIC "regal/esp32_01/status"

// int main(int argc, char *argv[]) {
//     mqtt::async_client client(MQTT_URL, "testClient");
//     mqtt::connect_options connOpts = mqtt::connect_options_builder().keep_alive_interval(std::chrono::seconds(60)).clean_session().finalize();
//     QJsonParseError jsonError;
//     try {
//         mqtt::connect_response response = client.connect(connOpts)->get_connect_response();
//         std::cout << "Connected to the MQTT Server!" << std::endl;
//         if(!response.is_session_present()) {
//             client.subscribe(LOADCELL_TOPIC, 1);
//             std::cout << "Subscribed to topic '"<< LOADCELL_TOPIC <<"'..." << std::endl;
//         } else {
//             std::cout << "Session present" << std::endl;
//         }

//         client.start_consuming();
//         while(true) {
//             auto msg = client.consume_message();
//             QString tempMsg = "";
//             if(msg) {
//                 if(msg->get_topic() == LOADCELL_TOPIC && msg->to_string() == "exit") {
//                     std::cout << "Exit message received.\nAt topic " << msg->get_topic() << std::endl;
//                     break;
//                 }
//                 if(msg->to_string() == tempMsg) {
//                     std::cout << "Ignoring duplicate message" << std::endl;
//                 }
//                 std::cout << "Received message in Topic (\"" << msg->get_topic() << "\"): \n" << msg->to_string() << std::endl;
//                 tempMsg = QString::fromStdString(msg->to_string());
//                 int jsonStart = tempMsg.indexOf('{');
//                 if(jsonStart != -1) {
//                     QString jsonStr = tempMsg.mid(jsonStart);
//                     std::cout << "Extracted JSON string: " << jsonStr.toStdString() << std::endl;
//                     QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonStr.toUtf8(), &jsonError);
//                     if(jsonError.error != QJsonParseError::NoError) {
//                         std::cerr << "Error parsing JSON: " << jsonError.errorString().toStdString() << std::endl;
//                         return -1;
//                     }
//                     if(jsonDoc.isObject()) {
//                         QJsonObject jsonObj = jsonDoc.object();
//                         double uid = jsonObj.value("W_left").toDouble();
//                         std::cout << "W_left: " << uid << std::endl;
//                     }
//                 }
//             }
//             else if(!client.is_connected()) {
//                 std::cout << "Lost connection" << std::endl;
//                 break;
//             }
                
//         }
//     } catch (const mqtt::exception& e) {
//         std::cerr << e.what() << std::endl;
//         return -1;
//     }
    
// }