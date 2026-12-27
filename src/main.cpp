#include <QApplication>
#include <QFile>
#include <QFont>
#include <QMessageBox>

#include "config/Constants.h"
#include "ui/MainWindow.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    QApplication::setApplicationName(
        Config::AppName
    );

    QApplication::setApplicationVersion(
        Config::AppVersion
    );

    QApplication::setOrganizationName(
        "TicTacToe"
    );

    app.setStyle("Fusion");

    QFont font("Segoe UI", 10);

    app.setFont(font);

    QFile stylesheet(":/styles/dark.qss");

    if (!stylesheet.open(
        QIODevice::ReadOnly | QIODevice::Text
    ))
    {
        QMessageBox::critical(
            nullptr,
            "Startup Error",
            "Unable to load application stylesheet."
        );

        return 1;
    }

    app.setStyleSheet(
        QString::fromUtf8(stylesheet.readAll())
    );

    MainWindow window;

    window.show();

    return app.exec();
}