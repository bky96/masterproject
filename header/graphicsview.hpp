#ifndef GRAPHICSVIEW_HPP
#define GRAPHICSVIEW_HPP

#pragma once
#include <QWidget>
#include <QDialog>
#include <QtCharts>
#include <QDateTime>
// #include <QtCharts/QChart>
// #include <QtCharts/QSplineSeries>
// #include <QtCharts/QChartView>
// #include <QtGui/QPainter>
// #include <QBarCategoryAxis>
// #include <QValueAxis>
// #include <QDateTimeAxis>
// #include <QAbstractAxis>

#include <map>
#include <ctime>
#include <vector>

#include "databasehandler.hpp"

QT_BEGIN_NAMESPACE
namespace Ui { 
    class GraphicsWindow; 
}
QT_END_NAMESPACE

class GraphicsWindow: public QDialog
{
    Q_OBJECT

public:
    GraphicsWindow(QWidget *parent = nullptr);
    ~GraphicsWindow();
    void displayChart(DatabaseHandler* dbHandler);
    void loadChartData(const std::vector<std::time_t> &timeStamps, const std::vector<int> &values);

private:
    Ui::GraphicsWindow *ui = nullptr;
    QChart* chart;
    QChartView* chartView;
    QDateTimeAxis* axisX;
    QValueAxis* axisY;
    QVBoxLayout *layout;
    QLineSeries* series;
    std::map<std::time_t, int> chartData;
    
signals:

public slots:
    // add slots here if needed
};
#endif // GRAPHICSVIEW_HPP