#include "mainwindow.h"
#include <QApplication>
#include <QGuiApplication>
#include <QScreen>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MainWindow window;

    // Центрирование окна на экране
    QScreen* screen = QGuiApplication::primaryScreen();
    if (!screen) {
        qWarning("No primary screen found");
        return EXIT_FAILURE;
    }

    const QRect availableGeometry = screen->availableGeometry();
    const QPoint centerPosition = availableGeometry.center() -
                                  QPoint(window.width() / 2, window.height() / 2);

    window.move(centerPosition);  // перемещаем окно в центр экрана

    window.show();

    return app.exec();
}