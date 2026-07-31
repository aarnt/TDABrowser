#include <QApplication>

#include "MainWindow.h"

int main(int argc, char *argv[])
{
  if (QApplication::platformName() == "xcb")
    qputenv("QTWEBENGINE_CHROMIUM_FLAGS", "--disable-gpu");

  QApplication app(argc, argv);

  MainWindow window;
  window.showMaximized();
  return app.exec();
}
