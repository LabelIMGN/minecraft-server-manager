#include "MainWindow.h"

#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
  setWindowTitle("Minecraft Server Manager");
  resize(720, 640);

  QWidget *central = new QWidget(this);
  QVBoxLayout *layout = new QVBoxLayout(central);

  layout->addWidget(build_server_panel());
  layout->addWidget(build_user_panel(), 2); // stretch: takes more room
  layout->addWidget(build_log_panel(), 1);

  setCentralWidget(central);
}

MainWindow::~MainWindow() {}

QWidget *MainWindow::build_server_panel()
{
  QGroupBox *box = new QGroupBox("Server", this);
  QHBoxLayout *row = new QHBoxLayout(box);

  lbl_status = new QLabel("Status: Stopped", box);
  btn_start = new QPushButton("Start server", box);
  btn_stop = new QPushButton("Stop server", box);

  row->addWidget(lbl_status);
  row->addStretch(); // pushes the buttons to the right
  row->addWidget(btn_start);
  row->addWidget(btn_stop);

  return box;
}

QWidget *MainWindow::build_user_panel()
{
  QGroupBox *box = new QGroupBox("Users", this);
  QVBoxLayout *col = new QVBoxLayout(box);

  // Button row
  QHBoxLayout *buttons = new QHBoxLayout();
  btn_new_user = new QPushButton("Add user", box);
  btn_delete_user = new QPushButton("Delete user", box);
  btn_reset_password = new QPushButton("Reset password", box);
  btn_list_users = new QPushButton("List users", box);

  buttons->addWidget(btn_new_user);
  buttons->addWidget(btn_delete_user);
  buttons->addWidget(btn_reset_password);
  buttons->addStretch();
  buttons->addWidget(btn_list_users);

  // User table: one row per user (the password is deliberately not shown)
  tbl_users = new QTableWidget(0, 3, box);
  tbl_users->setHorizontalHeaderLabels({"Username", "Library card", "Status"});
  tbl_users->setSelectionBehavior(QAbstractItemView::SelectRows);
  tbl_users->setSelectionMode(QAbstractItemView::SingleSelection);
  tbl_users->setEditTriggers(QAbstractItemView::NoEditTriggers);
  tbl_users->horizontalHeader()->setStretchLastSection(true);
  tbl_users->verticalHeader()->setVisible(false);

  col->addLayout(buttons);
  col->addWidget(tbl_users);

  return box;
}

QWidget *MainWindow::build_log_panel()
{
  QGroupBox *box = new QGroupBox("Log", this);
  QVBoxLayout *col = new QVBoxLayout(box);

  txt_log = new QPlainTextEdit(box);
  txt_log->setReadOnly(true);
  txt_log->setPlaceholderText("Server and RCON output will appear here...");

  col->addWidget(txt_log);

  return box;
}
