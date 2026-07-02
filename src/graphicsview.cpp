#include "graphicsview.hpp"
#include "ui_graphicswindow.h"

GraphicsWindow::GraphicsWindow(QWidget *parent): QDialog(parent) {
    ui = new Ui::GraphicsWindow();
    ui->setupUi(this);

    series = new QLineSeries(this);
    axisX = new QDateTimeAxis(this);
    axisY = new QValueAxis(this);

    chart = new QChart();
    chart->legend()->hide();
    chart->addSeries(series);
    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);

    series->attachAxis(axisX);
    series->attachAxis(axisY);

    axisX->setFormat("dd MMM yyyy HH:mm");
    axisX->setTitleText("Date Time");
    axisX->setTickCount(10);
    
    axisY->setTitleText("Daily Demand");
    axisY->setTickCount(10);

    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    layout = new QVBoxLayout();
    layout->addWidget(chartView);
    ui->graphicsView->setLayout(layout);
}

GraphicsWindow::~GraphicsWindow() {
    delete ui;
    delete axisX;
    delete axisY;
    delete series;
    delete chart;
    delete chartView;
    delete layout;
}

void GraphicsWindow::displayChart(DatabaseHandler* dbHandler) {
    series->clear();
    QStringList timestampList;
    std::vector<std::string> date = dbHandler->getDataFromTable<std::string>("stock_movements", "created_at");
    if(date.empty()) {
        return;
    }

    for (auto &it : date) {
        timestampList << it.c_str();
        std::cout << "Timestamp: " << it << std::endl;
    }

    std::vector<int>dailyDemand = dbHandler->getDataFromTable<int>("stock_movements", "demand");
    for (auto &it: dailyDemand) {
        std::cout << "Daily Demand: " << it << std::endl;
    }

    qint64 minX = LLONG_MAX;
    qint64 maxX = LLONG_MIN;

    for(int i = 0; i < timestampList.size(); i++) {
        QStringList dateTimeString = timestampList[i].split(' ');
        QDate date = QDate::fromString(dateTimeString[0], "yyyy-MM-dd");
        QTime time = QTime::fromString(dateTimeString[1].left(8), "HH:mm:ss");
        QDateTime dateTime(date, time);
        series->append(dateTime.toMSecsSinceEpoch(), dailyDemand[i]);
        
        if(i + 1 < dailyDemand.size())
            series->append(dateTime.toMSecsSinceEpoch(), dailyDemand[i+1]);
        
        minX = std::min(minX, dateTime.toMSecsSinceEpoch());
        maxX = std::max(maxX, dateTime.toMSecsSinceEpoch());
    }
     axisX->setRange(
        QDateTime::fromMSecsSinceEpoch(minX),
        QDateTime::fromMSecsSinceEpoch(maxX)
    );
    axisY->setRange(
        *std::min_element(dailyDemand.begin(), dailyDemand.end()), 
        *std::max_element(dailyDemand.begin(), dailyDemand.end())
    );
    chart->addSeries(series);
}

void GraphicsWindow::loadChartData(const std::vector<std::time_t> &timeStamps, const std::vector<int> &values) {
    if(timeStamps.empty() || values.empty() || timeStamps.size() != values.size()){
        return;
    }
}
