#include "MainWindow.h"
#include "BrowserTab.h"
#include "BrowserPage.h"

#include <QTabWidget>
#include <QLineEdit>
#include <QToolBar>
#include <QShortcut>
#include <QWebEngineScript>
#include <QLabel>
#include <QSlider>
#include <QUrl>
#include <QGuiApplication>
#include <QScreen>
#include <QWebEngineProfile>
#include <QWebEngineView>
#include <QWebEngineScript>
#include <QWebEngineScriptCollection>
#include <QStatusBar>
#include <QToolButton>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
  resize(1600, 1000);

  m_tabs = new QTabWidget();
  m_tabs->setTabsClosable(true);
  setCentralWidget(m_tabs);

  initToolBar();
  initTabBar();
  initStatusBar();
  initShortcuts();

  createTab(QUrl("https://google.com/"));
}

void MainWindow::initToolBar() {
  auto *toolbar = addToolBar("Navigation");
  toolbar->setMovable(false);
  QAction *backAction = toolbar->addAction("←");
  backAction->setShortcut(QKeySequence("Alt+Left"));
  backAction->setToolTip("Back");

  QAction *forwardAction = toolbar->addAction("→");
  forwardAction->setShortcut(QKeySequence("Alt+Right"));
  forwardAction->setToolTip("Forward");
  m_reloadAction = toolbar->addAction("⟳");
  m_reloadAction->setShortcut(QKeySequence("F5"));
  m_reloadAction->setToolTip("Reload");

  m_jsAction = toolbar->addAction("");
  m_jsAction->setCheckable(true);
  m_jsAction->setChecked(true);
  m_jsAction->setToolTip("Use Javascript");

  m_imagesAction = toolbar->addAction("");
  m_imagesAction->setCheckable(true);
  m_imagesAction->setChecked(true);
  m_imagesAction->setToolTip("Show images");
  m_addressBar = new QLineEdit();

  toolbar->addSeparator();
  toolbar->addWidget(m_addressBar);

  m_viewportLabel = new QLabel("1200 px");
  m_viewportSlider = new QSlider(Qt::Horizontal);

  int workWidth;

  QScreen *screen = QGuiApplication::primaryScreen();
  if (this->isMaximized()){
    if (screen) {
      workWidth = screen->availableGeometry().width();
    }
  }
  else
    workWidth = this->width();

  m_viewportSlider->setRange(320, workWidth - 12);
  m_viewportSlider->setValue(1200);
  m_viewportSlider->setFixedWidth(200);
  m_viewportSlider->setFocusPolicy(Qt::NoFocus);

  toolbar->addSeparator();
  toolbar->addWidget(m_viewportLabel);
  toolbar->addWidget(m_viewportSlider);

  connect(m_addressBar, &QLineEdit::returnPressed, this, [this]() {
    auto *tab = currentTab();

    if (!tab)
      return;

    tab->view()->load(QUrl::fromUserInput(m_addressBar->text()));
    tab->view()->setFocus();
  });

  connect(backAction, &QAction::triggered, this, [this]() {
    if (auto *tab = currentTab())
      tab->view()->back();
  });

  connect(forwardAction, &QAction::triggered, this, [this]() {
    if (auto *tab = currentTab())
      tab->view()->forward();
  });

  connect(m_reloadAction, &QAction::triggered, this, [this]() {
    if (auto *tab = currentTab())
    {
      tab->view()->reload();
    }
  });

  connect(m_jsAction,
          &QAction::toggled,
          this,
          [this](bool enabled)
          {
            auto *tab = currentTab();

            if (!tab)
              return;

            tab->setJavascriptEnabled(enabled);
            tab->view()->reload();
          });

  connect(m_imagesAction,
          &QAction::toggled,
          this,
          &MainWindow::onImageToggle);

  connect(m_viewportSlider, &QSlider::valueChanged, this, [this](int width) {
    m_viewportLabel->setText(QString("%1 px").arg(width));

    for (int i = 0; i < m_tabs->count(); ++i) {
      auto *tab = qobject_cast<BrowserTab *>(m_tabs->widget(i));

      if (tab)
        tab->setViewportWidth(width);
    }
  });
}

void MainWindow::initTabBar() {
  connect(m_tabs, &QTabWidget::tabCloseRequested, this, [this](int index) {
    if (m_tabs->count() <= 1)
      return;

    QWidget* tab = m_tabs->widget(index);
    QWidget *page = m_tabs->widget(index);

    m_tabs->removeTab(index);

    tab->deleteLater();
  });

  connect(m_tabs,
          &QTabWidget::currentChanged,
          this,
          [this](int)
          {
            auto *tab = currentTab();

            if (!tab)
              return;

            m_addressBar->setText(tab->view()->url().toString());

            m_jsAction->blockSignals(true);
            m_imagesAction->blockSignals(true);

            m_jsAction->setChecked(
                tab->javascriptEnabled());

            m_imagesAction->setChecked(
                tab->imagesEnabled());

            m_jsAction->blockSignals(false);
            m_imagesAction->blockSignals(false);
          });
}

void MainWindow::initStatusBar() {
  auto *sb = statusBar();
  m_findEdit = new QLineEdit();
  m_findEdit->setPlaceholderText("Buscar na página...");
  m_findEdit->setFixedWidth(200);
  m_findEdit->setVisible(false);

  m_findNext = new QToolButton();
  m_findPrev = new QToolButton();

  m_findNext->setText("Next");
  m_findPrev->setText("Prev");

  m_findNext->setVisible(false);
  m_findNext->setAutoRaise(true);
  m_findPrev->setAutoRaise(true);
  m_findPrev->setVisible(false);

  sb->addWidget(m_findEdit);
  sb->addWidget(m_findPrev);
  sb->addWidget(m_findNext);
  sb->setVisible(false);

  auto *findShortcut = new QShortcut(QKeySequence::Find, this);
  auto *findNextShortcut = new QShortcut(QKeySequence("F3"), this);
  auto *findPrevShortcut = new QShortcut(QKeySequence("Shift+F3"), this);

  connect(findPrevShortcut,
          &QShortcut::activated,
          this,
          [this]()
          {
            this->doFind(false);
          });

  connect(findNextShortcut,
          &QShortcut::activated,
          this,
          [this]()
          {
            this->doFind(true);
          });

  connect(findShortcut,
          &QShortcut::activated,
          this,
          [this, sb]()
          {
            m_findEdit->setVisible(true);
            m_findNext->setVisible(true);
            m_findPrev->setVisible(true);

            m_findEdit->setFocus();
            sb->setVisible(true);
          });

  connect(m_findEdit,
          &QLineEdit::textChanged,
          this,
          [this](const QString &text)
          {
            if (text.isEmpty())
            {
              return;
            }

            doFind(true);
          });

  connect(m_findNext,
          &QToolButton::clicked,
          this,
          [this]()
          {
            doFind(true);
          });

  connect(m_findPrev,
          &QToolButton::clicked,
          this,
          [this]()
          {
            doFind(false);
          });

  auto *escShortcut =
      new QShortcut(QKeySequence(Qt::Key_Escape), this);

  connect(escShortcut,
          &QShortcut::activated,
          this,
          [this, sb]()
          {
            m_findEdit->clear();
            m_findEdit->setVisible(false);
            m_findNext->setVisible(false);
            m_findPrev->setVisible(false);

            if (auto *tab = currentTab())
              tab->view()->findText("");

            sb->setVisible(false);
          });
}

void MainWindow::initShortcuts() {
  auto *newTabShortcut = new QShortcut(QKeySequence("Ctrl+T"), this);

  connect(newTabShortcut, &QShortcut::activated, this, [this]() {
    createTab(QUrl("https://google.com"));
  });

  auto *zoomInShortcut =
      new QShortcut(QKeySequence("Ctrl++"), this);

  connect(zoomInShortcut,
          &QShortcut::activated,
          this,
          [this]()
          {
            if (auto *tab = currentTab())
            {
              double z = tab->view()->zoomFactor();
              tab->view()->setZoomFactor(z + 0.1);
              tab->view()->setFocus();
            }
          });

  auto *zoomOutShortcut =
      new QShortcut(QKeySequence("Ctrl+-"), this);

  connect(zoomOutShortcut,
          &QShortcut::activated,
          this,
          [this]()
          {
            if (auto *tab = currentTab())
            {
              double z = tab->view()->zoomFactor();
              tab->view()->setZoomFactor(z - 0.1);
              tab->view()->setFocus();
            }
          });

  auto *resetZoomShortcut =
      new QShortcut(QKeySequence("Ctrl+0"), this);

  connect(resetZoomShortcut,
          &QShortcut::activated,
          this,
          [this]()
          {
            if (auto *tab = currentTab())
            {
              tab->view()->setZoomFactor(1.0);
              tab->view()->setFocus();
            }
          });

  auto *closeTabShortcut = new QShortcut(QKeySequence("Ctrl+W"), this);
  auto *gotoAddressBar = new QShortcut(QKeySequence("Ctrl+L"), this);
  auto *toggleJS = new QShortcut(QKeySequence("Ctrl+J"), this);
  auto *toggleIMG = new QShortcut(QKeySequence("Ctrl+I"), this);
  auto *quitShortcut = new QShortcut(QKeySequence("Ctrl+Q"), this);

  connect(quitShortcut,
          &QShortcut::activated,
          this,
          [this]()
          {
            close();
          });

  connect(closeTabShortcut, &QShortcut::activated, this, [this]() {
    if (m_tabs->count() <= 1)
      return;

    int index = m_tabs->currentIndex();

    QWidget *page = m_tabs->widget(index);

    m_tabs->removeTab(index);

    delete page;

    auto *tab = currentTab();
    if (tab) tab->view()->setFocus();
  });

  connect(gotoAddressBar, &QShortcut::activated, this, [this]() {
    m_addressBar->setSelection(0, m_addressBar->text().length());
    m_addressBar->setFocus();
  });

  connect(toggleJS, &QShortcut::activated, this, [this]() {
    m_jsAction->setChecked(!m_jsAction->isChecked());
  });

  connect(toggleIMG, &QShortcut::activated, this, [this]() {
    m_imagesAction->setChecked(!m_imagesAction->isChecked());
  });

  // 1. Cria o atalho para a tecla F4
  auto *darkModeShortcut = new QShortcut(QKeySequence(Qt::Key_F4), this);

  /*connect(darkModeShortcut, &QShortcut::activated, this, [this]() {
    m_isDarkMode = !m_isDarkMode;

    QString jsCode;

    if (m_isDarkMode) {
      QString css = "html { filter: invert(1) hue-rotate(180deg) !important; }"
                    "img, video, iframe, canvas { filter: invert(1) hue-rotate(180deg) !important; }";

      jsCode = QString(
                   "if (!document.getElementById('qt-dark-mode')) {"
                   "  var style = document.createElement('style');"
                   "  style.id = 'qt-dark-mode';"
                   "  style.innerHTML = '%1';"
                   "  document.head.appendChild(style);"
                   "}"
                   ).arg(css);
    } else {
      jsCode = "var style = document.getElementById('qt-dark-mode');"
               "if (style) { style.remove(); }";
    }

    auto *tab = currentTab();
    tab->view()->page()->runJavaScript(jsCode);
  });*/

  connect(darkModeShortcut, &QShortcut::activated, this, [this]() {
    m_isDarkMode = !m_isDarkMode;
    auto *tab = currentTab();

    QWebEngineScriptCollection &scripts = tab->view()->page()->scripts();
    const QString styleName = "Qt6DarkUserStyleSheet";

    if (m_isDarkMode) {
      QWebEngineScript darkStyle;
      darkStyle.setName(styleName);
      darkStyle.setSourceCode(ctn_ROBUST_JS);

      darkStyle.setInjectionPoint(QWebEngineScript::DocumentCreation);
      darkStyle.setWorldId(QWebEngineScript::MainWorld);
      darkStyle.setRunsOnSubFrames(true);

      scripts.insert(darkStyle);

      tab->view()->reload();

    } else {
      QList<QWebEngineScript> activeScripts = scripts.find(styleName);
      for (const QWebEngineScript &script : activeScripts) {
        scripts.remove(script);
      }

      tab->view()->reload();
    }
  });
}

void MainWindow::doFind(bool forward){
  auto *tab = currentTab();
  if (!tab) return;

  auto flags = QWebEnginePage::FindFlags();

  if (!forward)
    flags |= QWebEnginePage::FindBackward;

  tab->view()->findText(
      m_findEdit->text(),
      flags
      );
}

BrowserTab *MainWindow::currentTab()
{
  return qobject_cast<BrowserTab*>(
    m_tabs->currentWidget());
}

BrowserTab * MainWindow::createTab(const QUrl &url)
{
  auto *tab = new BrowserTab();

  /*connect(tab->view(), &QWebEngineView::loadFinished, this, [this, tab](bool ok) {
    if (ok && m_isDarkMode) {
      // Reaplica o JS caso o usuário tenha mudado de página e o modo escuro esteja ativo
      QString css = "html { filter: invert(1) hue-rotate(180deg) !important; }"
                    "img, video, iframe, canvas { filter: invert(1) hue-rotate(180deg) !important; }";
      QString jsCode = QString(
                           "if (!document.getElementById('qt-dark-mode')) {"
                           "  var style = document.createElement('style');"
                           "  style.id = 'qt-dark-mode';"
                           "  style.innerHTML = '%1';"
                           "  document.head.appendChild(style);"
                           "}"
                           ).arg(css);
      tab->page()->runJavaScript(jsCode);
    }
  });*/

  // For mouse middle clicks to also work...
  connect(tab->page(), &BrowserPage::requestedNewTab, this, &MainWindow::onNewTabRequested);

  int index = m_tabs->addTab(tab, "Nova Aba");
  m_tabs->setCurrentIndex(index);

  connect(tab->view(),
          &QWebEngineView::titleChanged,
            this,
            [this, tab](const QString &title)
            {
                int idx =
                    m_tabs->indexOf(tab);

                if (idx >= 0)
                    m_tabs->setTabText(
                        idx,
                        title.left(40));
            });

  connect(tab->view(),
            &QWebEngineView::urlChanged,
            this,
            [this, tab](const QUrl &url)
            {
                if (tab == currentTab())
                    m_addressBar->setText(
                        url.toString());
            });

  tab->view()->load(url);
  tab->view()->setFocus();

  return tab;
}

void MainWindow::onImageToggle(bool enabled) {
  auto *tab = currentTab();

  if (!tab)
    return;

  tab->setImagesEnabled(enabled);
  tab->clearCache();
  tab->view()->reload();

  QTimer::singleShot(1000, this, [this](){
    m_reloadAction->trigger();
  });
}

// For mouse middle clicks to also work...
void MainWindow::onNewTabRequested(QWebEnginePage** newPagePlaceholder) {
  BrowserTab* newTab = createTab(QUrl());

  QWebEngineScriptCollection &scripts = newTab->view()->page()->scripts();
  const QString styleName = "Qt6DarkUserStyleSheet";

  if (m_isDarkMode){
    QWebEngineScript darkStyle;
    darkStyle.setName(styleName);
    darkStyle.setSourceCode(ctn_ROBUST_JS);

    darkStyle.setInjectionPoint(QWebEngineScript::DocumentCreation);
    darkStyle.setWorldId(QWebEngineScript::MainWorld);
    darkStyle.setRunsOnSubFrames(true);

    scripts.insert(darkStyle);
  }

  *newPagePlaceholder = newTab->page();

  // We switch to the new created tab
  m_tabs->setCurrentWidget(newTab);
}
