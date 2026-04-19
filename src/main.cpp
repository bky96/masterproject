/**
 * TODO: Go through project and clean up deprecated files and comments.
 * TODO: Add a tree widget to the GUI to display the current detected materials amount and class
 * TODO: Send in logisticagent the materialid of the detected material to the database
 */

#include "mainwindow.hpp"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    MainWindow w;
    w.show();

    return a.exec();
}