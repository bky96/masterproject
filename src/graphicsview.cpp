#include "graphicsview.hpp"
#include "ui_graphicswindow.h"

GraphicsWindow::GraphicsWindow(QWidget *parent)
    : QDialog(parent)
{
    ui = new Ui::GraphicsWindow();
    ui->setupUi(this);
}

GraphicsWindow::~GraphicsWindow()
{
    delete ui;
}