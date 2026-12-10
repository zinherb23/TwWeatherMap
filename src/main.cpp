#include "ui/MainWindow.h"

#include <QApplication>
#include <QPalette>
#include <QStyleFactory>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Make appearance same on Windows, macOS and Linux.
    app.setStyle(QStyleFactory::create("Fusion"));

    // A dark colour theme.
    QPalette p;
    p.setColor(QPalette::Window, QColor(18, 23, 29));
    p.setColor(QPalette::WindowText, QColor(230, 236, 242));
    p.setColor(QPalette::Base, QColor(22, 28, 36));
    p.setColor(QPalette::AlternateBase, QColor(26, 33, 42));
    p.setColor(QPalette::Text, QColor(230, 236, 242));
    p.setColor(QPalette::Button, QColor(26, 33, 42));
    p.setColor(QPalette::ButtonText, QColor(230, 236, 242));
    p.setColor(QPalette::Highlight, QColor(57, 135, 229));
    p.setColor(QPalette::HighlightedText, Qt::white);
    app.setPalette(p);

    MainWindow window;
    window.show();

    return app.exec();
}
