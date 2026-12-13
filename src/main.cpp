#include <QApplication>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QMainWindow>

int main(int argc, char *argv[])
{
  QApplication a(argc, argv);

  QWidget window;
  window.setWindowTitle("Minecraft Server Manager");
  window.resize(300, 150);
  window.show();

  return a.exec();
}
