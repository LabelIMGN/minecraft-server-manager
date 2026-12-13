#include <QApplication>
#include <QSettings>
#include <QTranslator>

#include "MainWindow.h"

int main(int argc, char *argv[])
{
  QApplication a(argc, argv);

  // QSettings needs these two names to know where to store the settings file
  QCoreApplication::setOrganizationName("Medialab");
  QCoreApplication::setApplicationName("MinecraftServerManager");

  // Load the saved language (English if nothing was saved yet).
  // English needs no translator: the tr() strings in the code ARE English.
  QSettings settings;
  QString language = settings.value("language", "en").toString();

  QTranslator translator;
  if (language != "en" && translator.load(":/i18n/app_" + language))
  {
    a.installTranslator(&translator);
  }

  MainWindow window;
  window.show();

  return a.exec();
}
