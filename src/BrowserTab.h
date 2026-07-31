#pragma once

#include <QWidget>

class QWebEngineView;
class QWebEngineProfile;
class QSlider;
class QLabel;
class BrowserPage;

class BrowserTab : public QWidget
{
    Q_OBJECT

public:
    explicit BrowserTab(QWidget *parent = nullptr);
    ~BrowserTab();

    QWebEngineView *view() const;
    BrowserPage *page() const;
    void setViewportWidth(int width);

    bool javascriptEnabled() const;
    void setJavascriptEnabled(bool enabled);
    bool imagesEnabled() const;
    void setImagesEnabled(bool enabled);
    void clearCache();

private:
    QWebEngineView *m_webView;
    BrowserPage *m_page;
    QWebEngineProfile *m_profile;
    QWidget *m_viewportContainer;
    QSlider *m_slider;
    QLabel *m_widthLabel;
};
