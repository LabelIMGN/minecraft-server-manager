#include <QApplication>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    QPushButton btn_main;
    window.setWindowTitle("Minecraft Server Manager");
    window.resize(300, 150);
    window.show();

    return app.exec();
}
