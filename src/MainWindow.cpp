#include "MainWindow.h"

#include <QActionGroup>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMenuBar>
#include <QMessageBox>
#include <QSettings>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
  setWindowTitle(tr("Minecraft Server Manager"));
  resize(720, 640);

  build_menu_bar();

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
  QGroupBox *box = new QGroupBox(tr("Server"), this);
  QHBoxLayout *row = new QHBoxLayout(box);

  lbl_status = new QLabel(tr("Status: Stopped"), box);
  btn_start = new QPushButton(tr("Start server"), box);
  btn_stop = new QPushButton(tr("Stop server"), box);

  row->addWidget(lbl_status);
  row->addStretch(); // pushes the buttons to the right
  row->addWidget(btn_start);
  row->addWidget(btn_stop);

  return box;
}

QWidget *MainWindow::build_user_panel()
{
  QGroupBox *box = new QGroupBox(tr("Users"), this);
  QVBoxLayout *col = new QVBoxLayout(box);

  // Button row
  QHBoxLayout *buttons = new QHBoxLayout();
  btn_new_user = new QPushButton(tr("Add user"), box);
  btn_delete_user = new QPushButton(tr("Delete user"), box);
  btn_reset_password = new QPushButton(tr("Reset password"), box);
  btn_list_users = new QPushButton(tr("List users"), box);

  buttons->addWidget(btn_new_user);
  buttons->addWidget(btn_delete_user);
  buttons->addWidget(btn_reset_password);
  buttons->addStretch();
  buttons->addWidget(btn_list_users);

  // User table: one row per user (the password is deliberately not shown)
  tbl_users = new QTableWidget(0, 3, box);
  tbl_users->setHorizontalHeaderLabels({tr("Username"), tr("Library card"), tr("Status")});
  tbl_users->setSelectionBehavior(QAbstractItemView::SelectRows);
  tbl_users->setSelectionMode(QAbstractItemView::SingleSelection);
  tbl_users->setEditTriggers(QAbstractItemView::NoEditTriggers);
  // Columns fit their content (French text is longer than English),
  // and the last column takes whatever space is left
  QHeaderView *header = tbl_users->horizontalHeader();
  header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
  header->setSectionResizeMode(1, QHeaderView::ResizeToContents);
  header->setStretchLastSection(true);
  tbl_users->verticalHeader()->setVisible(false);

  col->addLayout(buttons);
  col->addWidget(tbl_users);

  return box;
}

QWidget *MainWindow::build_log_panel()
{
  QGroupBox *box = new QGroupBox(tr("Log"), this);
  QVBoxLayout *col = new QVBoxLayout(box);

  txt_log = new QPlainTextEdit(box);
  txt_log->setReadOnly(true);
  txt_log->setPlaceholderText(tr("Server and RCON output will appear here..."));

  col->addWidget(txt_log);

  return box;
}

void MainWindow::build_menu_bar()
{
  QMenu *menu_language = menuBar()->addMenu(tr("&Language"));

  // The language names are NOT wrapped in tr(): each language is always
  // shown in its own language, so people can find theirs.
  QAction *act_english = menu_language->addAction("English");
  QAction *act_french = menu_language->addAction("Français");

  // Checkable + grouped = a radio-button style menu (only one checked)
  QActionGroup *group = new QActionGroup(this);
  for (QAction *act : {act_english, act_french})
  {
    act->setCheckable(true);
    group->addAction(act);
  }

  QString current = QSettings().value("language", "en").toString();
  (current == "fr" ? act_french : act_english)->setChecked(true);

  // The lambda [this]() { ... } is a small unnamed function that runs
  // when the action is clicked.
  connect(act_english, &QAction::triggered, this, [this]() { change_language("en"); });
  connect(act_french, &QAction::triggered, this, [this]() { change_language("fr"); });
}

void MainWindow::change_language(const QString &code)
{
  QSettings().setValue("language", code);

  // Hot swapping is skipped for now: the new language applies at next launch
  QMessageBox::information(this, tr("Language"),
                           tr("Please restart the application for the language change to take effect."));
}
