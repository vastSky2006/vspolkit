#include "Agent.h"
#include <QApplication>
#include <QFile>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("VSPolkit");
    QApplication::setQuitOnLastWindowClosed(false);
    QFile style(":/style/style.qss");
    style.open(QFile::ReadOnly);
    app.setStyleSheet(style.readAll());

    std::unique_ptr<Agent> agent = std::make_unique<Agent>();

    return QApplication::exec();
}