#ifndef GRAPHICSVIEW_HPP
#define GRAPHICSVIEW_HPP

#pragma once
#include <QWidget>
#include <QDialog>
#include <QtCharts/QChart>
#include <QtCharts/QSplineSeries>
#include <QtCharts/QChartView>
#include <QtGui/QPainter>

#include <map>
#include <ctime>
#include <vector>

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
    void displaySplineChart();
    void loadChartData(const std::vector<std::time_t> &timeStamps, const std::vector<int> &values);

private:
    Ui::GraphicsWindow *ui = nullptr;
    QChart* chart;
    QChartView* chartView;
    QSplineSeries* series;
    std::map<std::time_t, int> chartData;
    
signals:

public slots:
    // add slots here if needed
};
#endif // GRAPHICSVIEW_HPP