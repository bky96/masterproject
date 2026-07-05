#ifndef GRAPHICSVIEW_HPP
#define GRAPHICSVIEW_HPP

#pragma once
#include <QWidget>
#include <QDialog>
#include <QtCharts>
#include <QDateTime>

#include <map>
#include <ctime>
#include <vector>

#include "databasehandler.hpp"

QT_BEGIN_NAMESPACE
namespace Ui { 
    class GraphicsWindow; 
}
QT_END_NAMESPACE

/**
 * @brief GraphicsWindow Klasse zum Anzeigen des Graphs
 */
class GraphicsWindow: public QDialog
{
    Q_OBJECT

private:
    Ui::GraphicsWindow *ui = nullptr;
    QChart* chart;
    QChartView* chartView;
    QDateTimeAxis* axisX;
    QValueAxis* axisY;
    QVBoxLayout *layout;
    QLineSeries* series;
    std::map<std::time_t, int> chartData;
    
public:
    /** 
     * Konstruktor
     */
    GraphicsWindow(QWidget *parent = nullptr);

    /**
     * Destruktor
     */
    ~GraphicsWindow();

    /**
     * @brief Anzeigen des Graphen in einem 2. Fenster
     * @param dbHandler Aktuelle Sitzung einer Datenbank
     */
    void displayChart(DatabaseHandler* dbHandler);

signals:
public slots:
};
#endif // GRAPHICSVIEW_HPP