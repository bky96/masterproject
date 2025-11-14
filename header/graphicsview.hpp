#ifndef GRAPHICSVIEW_HPP
#define GRAPHICSVIEW_HPP

#pragma once
#include <QWidget>
#include <QDialog>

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

private:
    Ui::GraphicsWindow *ui = nullptr;
    
signals:

public slots:
    // add slots here if needed
};
#endif // GRAPHICSVIEW_HPP