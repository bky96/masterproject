#include "graphicsview.hpp"
#include "ui_graphicswindow.h"

GraphicsWindow::GraphicsWindow(QWidget *parent): QDialog(parent) {
    ui = new Ui::GraphicsWindow();
    ui->setupUi(this);
    
    chart = new QChart();
    chart->legend()->hide();
    
    series = new QSplineSeries();
    series->setName("Spline Series");
    series->append(0, 1.0);
    series->append(1, 3.0);
    series->append(2, 2.0);
    series->append(3, 5.0);
    series->append(4, 4.0);
    series->append(5, 7.0);
    series->append(6, 6.0);

    chart->addSeries(series);
    chart->createDefaultAxes();
    chart->axes(Qt::Vertical).first()->setRange(0, 8);
    chart->axes(Qt::Horizontal).first()->setRange(0, 8);
    chart->setVisible(true);

    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
}

GraphicsWindow::~GraphicsWindow() {
    delete ui;
}

void GraphicsWindow::displaySplineChart() {
    QVBoxLayout *layout = new QVBoxLayout();
    layout->addWidget(chartView);
    ui->graphicsView->setLayout(layout);
}

void GraphicsWindow::loadChartData(const std::vector<std::time_t> &timeStamps, const std::vector<int> &values) {
    if(timeStamps.empty() || values.empty() || timeStamps.size() != values.size()){
        return;
    }
}
