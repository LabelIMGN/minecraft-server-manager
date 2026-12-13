#pragma once

#include <QLabel>
#include <QMainWindow>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTableWidget>

class MainWindow : public QMainWindow
{
  Q_OBJECT

  public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

  private:
    void build_menu_bar();
    void change_language(const QString &code);

    // Each panel is built in its own function to keep the constructor short
    QWidget *build_server_panel();
    QWidget *build_user_panel();
    QWidget *build_log_panel();

    // Server controls
    QLabel *lbl_status;
    QPushButton *btn_start;
    QPushButton *btn_stop;

    // User management
    QPushButton *btn_new_user;
    QPushButton *btn_delete_user;
    QPushButton *btn_reset_password;
    QPushButton *btn_list_users;
    QTableWidget *tbl_users;

    // Output area
    QPlainTextEdit *txt_log;
};
