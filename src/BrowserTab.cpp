#include "BrowserTab.h"
#include "BrowserPage.h"

#include <QWebEngineView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSlider>
#include <QLabel>
#include <QWebEngineSettings>
#include <QWebEngineProfile>

BrowserTab::BrowserTab(QWidget *parent)
    : QWidget(parent)
{
  auto *mainLayout = new QHBoxLayout(this);

  //mainLayout->addStretch();

  m_viewportContainer = new QWidget();
  m_viewportContainer->setMinimumWidth(1200);
  m_viewportContainer->setMaximumWidth(1200);

  auto *viewportLayout =
    new QVBoxLayout(m_viewportContainer);

  viewportLayout->setContentsMargins(0,0,0,0);

  QString userAgent = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/140.0.0.0 Safari/537.36";
  QWebEngineProfile::defaultProfile()->setHttpUserAgent(userAgent);

  m_webView = new QWebEngineView(this);

  /*m_profile = new QWebEngineProfile();
  m_profile->setHttpCacheType(
      QWebEngineProfile::NoCache);
  m_profile->setPersistentCookiesPolicy(
      QWebEngineProfile::NoPersistentCookies);*/

  //m_page = new BrowserPage(m_profile, m_webView);
  m_page = new BrowserPage(m_webView);
  m_webView->setPage(m_page);

  viewportLayout->addWidget(m_webView);
  mainLayout->addWidget(m_viewportContainer);
  //mainLayout->addStretch();
}

BrowserTab::~BrowserTab()
{

}

QWebEngineView *BrowserTab::view() const
{
  return m_webView;
}

BrowserPage *BrowserTab::page() const
{
  return m_page;
}

void BrowserTab::clearCache()
{
  m_page->profile()->clearHttpCache();
}

void BrowserTab::setViewportWidth(int width)
{
  m_viewportContainer->setMinimumWidth(width);
  m_viewportContainer->setMaximumWidth(width);
}

bool BrowserTab::javascriptEnabled() const
{
  return m_webView->settings()->testAttribute(
      QWebEngineSettings::JavascriptEnabled);
}

void BrowserTab::setJavascriptEnabled(bool enabled)
{
  m_webView->settings()->setAttribute(
      QWebEngineSettings::JavascriptEnabled,
      enabled);
}

bool BrowserTab::imagesEnabled() const
{
  return m_webView->settings()->testAttribute(
      QWebEngineSettings::AutoLoadImages);
}

void BrowserTab::setImagesEnabled(bool enabled)
{
  m_webView->settings()->setAttribute(
      QWebEngineSettings::AutoLoadImages,
      enabled);
}
