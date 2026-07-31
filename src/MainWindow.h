#pragma once

#include <QMainWindow>

class BrowserTab;
class QTabWidget;
class QLineEdit;
class QLabel;
class QSlider;
class QAction;
class QToolButton;
class QWebEnginePage;

class MainWindow : public QMainWindow
{
  Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
  BrowserTab *currentTab();
  BrowserTab *createTab(const QUrl &url);

  void initToolBar();
  void initTabBar();
  void initStatusBar();
  void initShortcuts();
  void doFind(bool forward);

  bool m_isDarkMode = false;

  QString ctn_DARK_MODE_CSS = R"(
            a { color: #40ECD0 !important; }
            table, td, th, tr, ul {
                border: 0px !important;
                background: none !important;
                background-color: #212529 !important;
                color: #aeb3b7 !important;
            }
            article, aside, body, blockquote, dd, dl, dt, form,
            h1, h2, h3, h4, h5, header, footer, div, iframe, input, label,
            li, option, p, pre, root, select, span, small {
                background: none !important;
                background-color: #212529 !important;
                color: #aeb3b7 !important;
            }
        )";

  QString ctn_DARK_MODE_CSS_ALT = R"(
    html { filter: invert(1) hue-rotate(180deg) !important; }
           img, video, iframe, canvas { filter: invert(1) hue-rotate(180deg) !important;
        }
  )";

  QString ctn_ROBUST_JS = QString(
                         "(function() {"
                         "  const css = `%1`;"
                         "  function inject() {"
                         "    if (document.getElementById('qt-dark-mode')) return true;"
                         "    const target = document.head || document.documentElement;"
                         "    if (target) {"
                         "      const style = document.createElement('style');"
                         "      style.id = 'qt-dark-mode';"
                         "      style.setAttribute('type', 'text/css');"
                         "      style.appendChild(document.createTextNode(css));"
                         "      target.appendChild(style);"
                         "      return true;"
                         "    }"
                         "    return false;"
                         "  }"
                         "  if (!inject()) {"
                         "    const observer = new MutationObserver((mutations, obs) => {"
                         "      if (inject()) obs.disconnect();"
                         "    });"
                         "    observer.observe(document, { childList: true, subtree: true });"
                         "  }"
                         "})();"
                         ).arg(ctn_DARK_MODE_CSS);

  QString ctn_ROBUST_JS_ALT = QString(
      "if (!document.getElementById('qt-dark-mode')) {"
      "  var style = document.createElement('style');"
      "  style.id = 'qt-dark-mode';"
      "  style.innerHTML = '%1';"
      "  document.head.appendChild(style);"
                        "}").arg(ctn_DARK_MODE_CSS_ALT);

  QTabWidget *m_tabs;
  QLineEdit *m_addressBar;
  QLabel *m_viewportLabel;
  QSlider *m_viewportSlider;

  QAction *m_jsAction;
  QAction *m_imagesAction;
  QAction *m_reloadAction;

  QLineEdit *m_findEdit;
  QLabel *m_findLabel;
  QToolButton *m_findNext;
  QToolButton *m_findPrev;
  int m_findCount = 0;
  int m_findIndex = 0;

private slots:
  void onImageToggle(bool enabled);
  void onNewTabRequested(QWebEnginePage** newPagePlaceholder);

};
