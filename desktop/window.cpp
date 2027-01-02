#include "window.h"

#include <QLineEdit>
#include <QPlainTextEdit>
#include <QToolBar>
#include <QUrl>

#include "dom/node.h"
#include "networking/fetch.h"

Window::Window()
{
    setWindowTitle("Aether");
    resize(1200, 800);

    addressBar = new QLineEdit;
    addressBar->setPlaceholderText("Enter a web address");

    QToolBar *toolbar = addToolBar("Navigation");
    toolbar->setMovable(false);
    toolbar->addWidget(addressBar);

    page = new QPlainTextEdit;
    page->setReadOnly(true);
    page->setStyleSheet("background: white; color: black");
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

    FetchResult result = fetchPage(url.toEncoded().toStdString());
    if (result.ok)
                    page->setPlainText(QString::fromStdString(outline(*buildTree(result.body))));
    else
        page->setPlainText("Aether couldn't open this page.\n\n" + QString::fromStdString(result.error));
}