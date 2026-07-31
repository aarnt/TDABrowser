#include "BrowserPage.h"
#include <QWebEnginePage>

QWebEnginePage* BrowserPage::createWindow(QWebEnginePage::WebWindowType type) {
  Q_UNUSED(type);

  QWebEnginePage* newPage = nullptr;

  // Triggers the new tab signal...
  emit requestedNewTab(&newPage);

  if (newPage) {
    return newPage;
  }

  return nullptr;
}
