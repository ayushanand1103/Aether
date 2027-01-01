#include "window.h"

#include <QLineEdit>
#include <QToolBar>
#include <QUrl>

Window::Window()
{
    setWindowTitle("Aether");
    resize(1200, 800);

    addressBar = new QLineEdit;
    addressBar->setPlaceholderText("Enter a web address");

    QToolBar *toolbar = addToolBar("Navigation");
    toolbar->setMovable(false);
    toolbar->addWidget(addressBar);

    QWidget *page = new QWidget;
    page->setStyleSheet("background: white");
    setCentralWidget(page);

    connect(addressBar, &QLineEdit::returnPressed, this, &Window::openAddress);
}

void Window::openAddress()
{
    QUrl url = QUrl::fromUserInput(addressBar->text());
    if (!url.isValid())
        return;

    addressBar->setText(url.toString());
    setWindowTitle(url.host() + " - Aether");
}