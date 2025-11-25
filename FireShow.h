#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_FireShow.h"
#include "FireShowRendering.h"

class FireShow : public QMainWindow
{
    Q_OBJECT

public:
    FireShow(QWidget *parent = nullptr);
    ~FireShow();

private:
    Ui::FireShowClass ui;
};

