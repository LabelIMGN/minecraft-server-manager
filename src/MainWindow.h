#pragma once

#include <QMainWindow>
#include <QPushButton>

class MainWindow : public QMainWindow
{
  Q_OBJECT

  public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

  private:
    QPushButton *btn_start;
    QPushButton *btn_new_user;

};
