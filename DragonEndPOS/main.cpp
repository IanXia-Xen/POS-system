//ian: revamped cause without the .ui stuff we actually need to tell the application to load these things on startup
#include "interface/mainwindow.h"

#include <QApplication>
#include <QFile>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    //shared frontend style sheet
    QFile styleFile(":/styles/main.qss");

    if (styleFile.open(QFile::ReadOnly | QFile::Text))
    {
        a.setStyleSheet(
            QString::fromUtf8(styleFile.readAll())
        );
    }
    else
    {
        qWarning("Could not load stylesheet");
    }

    MainWindow w;
    w.setWindowTitle("DragonEndPOS");
    w.resize(1200, 800);
    w.show();

    return a.exec();
}