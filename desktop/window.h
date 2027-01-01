#pragma once

#include <QMainWindow>

class QLineEdit;

class Window : public QMainWindow
{
public:
    Window();

private:
    void openAddress();

    QLineEdit *addressBar;
};