#pragma once

#include <QMainWindow>

class QLineEdit;
class QPlainTextEdit;

class Window : public QMainWindow
{
public:
    Window();

private:
    void openAddress();

    QLineEdit *addressBar;
    QPlainTextEdit *page;
};