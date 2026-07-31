// BrowserPage.h
#pragma once
#include <QWebEnginePage>

class BrowserPage : public QWebEnginePage {
  Q_OBJECT
public:
  explicit BrowserPage(QObject *parent = nullptr) : QWebEnginePage(parent) {}
  BrowserPage(QWebEngineProfile *profile, QObject *parent = nullptr) : QWebEnginePage(profile, parent) {}

signals:
  // Signal that is generated after a middle mouse button click
  void requestedNewTab(QWebEnginePage** newPagePlaceholder);

protected:
  QWebEnginePage* createWindow(QWebEnginePage::WebWindowType type) override;
};
