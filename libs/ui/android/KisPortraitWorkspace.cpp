/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisPortraitWorkspace.h"

#include "KisPortraitDocumentBar.h"
#include "KisPortraitMainToolbar.h"
#include "KisPropertiesSheet.h"
#include "KisLayersSheet.h"
#include "KisColorSheet.h"
#include "KisBrushPresetBrowser.h"
#include "KisCanvasAidsPanel.h"
#include "KisReferenceBoardWindow.h"
#include "KisMorePanel.h"

#include "KisPart.h"
#include "KisMainWindow.h"
#include "KisToolPickerModel.h"
#include "KisToolPickerView.h"
#include "kactioncollection.h"
#include "KisDocument.h"
#include "kis_config.h"
#include "KoColorSpaceRegistry.h"

#include <QEvent>
#include <QAction>
#include <QFileInfo>
#include <QGuiApplication>
#include <QLabel>
#include <QResizeEvent>
#include <QPushButton>
#include <QScreen>
#include <QStackedWidget>
#include "KisPortraitUtilityStrip.h"
#include "KisViewManager.h"

#include <QVBoxLayout>

KisPortraitWorkspace::KisPortraitWorkspace(KisViewManager *viewManager, QWidget *canvas, QWidget *parent)
    : QWidget(parent)
    , m_viewManager(viewManager)
    , m_documentBar(new KisPortraitDocumentBar(viewManager, this))
    , m_utilityStrip(new KisPortraitUtilityStrip(viewManager, this))
    , m_canvasHost(new QWidget(this))
    , m_canvasWidget(nullptr)
    , m_mainToolbar(new KisPortraitMainToolbar(viewManager, this))
    , m_sheetHost(new QWidget(this))
    , m_sheetStack(new QStackedWidget(m_sheetHost))
    , m_propertiesSheet(new KisPropertiesSheet(viewManager, this))
    , m_layersSheet(new KisLayersSheet(viewManager, this))
    , m_colorSheet(new KisColorSheet(viewManager, this))
    , m_brushPresetBrowser(new KisBrushPresetBrowser(viewManager, this))
    , m_toolPickerModel(new KisToolPickerModel(viewManager, this))
    , m_toolPickerView(new KisToolPickerView(m_toolPickerModel, viewManager, this))
    , m_canvasAidsPanel(new KisCanvasAidsPanel(viewManager, this))
    , m_referenceBoardWindow(new KisReferenceBoardWindow(viewManager, this))
    , m_morePanel(new KisMorePanel(viewManager, this))
    , m_startOverlay(new QWidget(this))
{
    QVBoxLayout *canvasLayout = new QVBoxLayout(m_canvasHost);
    canvasLayout->setContentsMargins(0, 0, 0, 0);
    m_canvasHost->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    m_sheetHost->hide();

    QVBoxLayout *sheetLayout = new QVBoxLayout(m_sheetHost);
    sheetLayout->setContentsMargins(0, 0, 0, 0);
    sheetLayout->addWidget(m_sheetStack);
    m_sheetStack->addWidget(m_propertiesSheet);
    m_sheetStack->addWidget(m_layersSheet);
    m_sheetStack->addWidget(m_colorSheet);
    m_sheetStack->addWidget(m_brushPresetBrowser);
    m_sheetStack->addWidget(m_toolPickerView);
    m_sheetStack->addWidget(m_canvasAidsPanel);
    m_sheetStack->addWidget(m_morePanel);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(m_documentBar);
    layout->addWidget(m_utilityStrip);
    layout->addWidget(m_canvasHost, 1);
    layout->addWidget(m_mainToolbar);
    layout->addWidget(m_sheetHost);

    setCanvasWidget(canvas);

    if (m_canvasHost) {
        m_canvasHost->installEventFilter(this);
    }

    connect(m_documentBar, &KisPortraitDocumentBar::settingsRequested, this, [this]() {
        if (!m_viewManager || !m_viewManager->actionCollection()) {
            return;
        }
        QAction *settingsAction = m_viewManager->actionCollection()->action(QStringLiteral("options_configure"));
        if (settingsAction) {
            settingsAction->trigger();
        }
    });

    if (m_viewManager) {
        connect(m_viewManager, &KisViewManager::viewChanged, this, &KisPortraitWorkspace::updateDocumentBar);
        if (m_viewManager->toolManager()) {
            connect(m_viewManager->toolManager(), &KoToolManager::changedTool, this, [this]() {
                if (m_toolPickerView && m_viewManager && m_viewManager->toolManager()) {
                    m_toolPickerView->setActiveToolId(m_viewManager->toolManager()->activeToolId());
                }
            });
        }
    }
    updateDocumentBar();

    connect(m_utilityStrip, &KisPortraitUtilityStrip::rulerCanvasAidsRequested, this, &KisPortraitWorkspace::rulerCanvasAidsUtilityRequested);
    connect(m_utilityStrip, &KisPortraitUtilityStrip::moreRequested, this, [this]() {
        const bool visible = m_sheetHost->isVisible() && m_sheetStack->currentWidget() == m_morePanel;
        if (visible) {
            m_sheetHost->hide();
            return;
        }
        m_morePanel->refresh();
        m_sheetStack->setCurrentWidget(m_morePanel);
        m_sheetHost->show();
    });

    connect(m_utilityStrip, &KisPortraitUtilityStrip::referenceBoardRequested, this, [this]() {
        if (m_referenceBoardWindow) {
            m_referenceBoardWindow->showBoard();
        }
    });

    connect(m_mainToolbar, &KisPortraitMainToolbar::brushEraserToggleRequested, this, &KisPortraitWorkspace::brushEraserToggleRequested);
    connect(m_mainToolbar, &KisPortraitMainToolbar::toolPickerRequested, this, [this]() {
        const bool visible = m_sheetHost->isVisible() && m_sheetStack->currentWidget() == m_toolPickerView;
        if (visible) {
            m_sheetHost->hide();
            return;
        }
        if (m_toolPickerModel) {
            m_toolPickerModel->refresh();
        }
        if (m_viewManager && m_viewManager->toolManager()) {
            m_toolPickerView->setActiveToolId(m_viewManager->toolManager()->activeToolId());
        }
        m_sheetStack->setCurrentWidget(m_toolPickerView);
        m_sheetHost->show();
    });

    connect(m_toolPickerView, &KisToolPickerView::toolActivated, this, [this](const QString &toolId) {
        if (m_viewManager && m_viewManager->toolManager()) {
            m_viewManager->toolManager()->switchToolRequested(toolId);
        }
        m_sheetHost->hide();
    });

    connect(m_toolPickerView, &KisToolPickerView::toolSettingsRequested, this, [this](const QString &toolId) {
        if (m_viewManager && m_viewManager->toolManager()) {
            m_viewManager->toolManager()->switchToolRequested(toolId);
        }
        m_sheetStack->setCurrentWidget(m_propertiesSheet);
        m_sheetHost->show();
    });

    connect(m_mainToolbar, &KisPortraitMainToolbar::backDocumentRequested, this, [this]() {
        if (!m_viewManager || !m_viewManager->actionCollection()) {
            return;
        }
        QAction *closeAction = m_viewManager->actionCollection()->action(QStringLiteral("file_close"));
        if (closeAction && closeAction->isEnabled()) {
            closeAction->trigger();
        }
    });
    connect(m_mainToolbar, &KisPortraitMainToolbar::propertiesRequested, this, [this]() {
        const bool visible = m_sheetHost->isVisible() && m_sheetStack->currentWidget() == m_propertiesSheet;
        if (visible) {
            m_sheetHost->hide();
            return;
        }
        m_sheetStack->setCurrentWidget(m_propertiesSheet);
        m_sheetHost->show();
        emit propertiesRequested();
    });

    connect(m_mainToolbar, &KisPortraitMainToolbar::layersSheetRequested, this, [this]() {
        const bool visible = m_sheetHost->isVisible() && m_sheetStack->currentWidget() == m_layersSheet;
        if (visible) {
            m_sheetHost->hide();
            return;
        }
        m_sheetStack->setCurrentWidget(m_layersSheet);
        m_sheetHost->show();
        emit layersSheetRequested();
    });

    connect(m_mainToolbar, &KisPortraitMainToolbar::colorRequested, this, [this]() {
        const bool visible = m_sheetHost->isVisible() && m_sheetStack->currentWidget() == m_colorSheet;
        if (visible) {
            m_sheetHost->hide();
            return;
        }
        m_sheetStack->setCurrentWidget(m_colorSheet);
        m_sheetHost->show();
        emit colorRequested();
    });

    connect(m_utilityStrip, &KisPortraitUtilityStrip::rulerCanvasAidsRequested, this, [this]() {
        const bool visible = m_sheetHost->isVisible() && m_sheetStack->currentWidget() == m_canvasAidsPanel;
        if (visible) {
            m_sheetHost->hide();
            return;
        }
        m_canvasAidsPanel->refresh();
        m_sheetStack->setCurrentWidget(m_canvasAidsPanel);
        m_sheetHost->show();
    });

    connect(m_propertiesSheet, &KisPropertiesSheet::brushPresetBrowserRequested, this, [this]() {
        const bool visible = m_sheetHost->isVisible() && m_sheetStack->currentWidget() == m_brushPresetBrowser;
        if (visible) {
            m_sheetHost->hide();
            return;
        }
        m_sheetStack->setCurrentWidget(m_brushPresetBrowser);
        m_sheetHost->show();
    });

    
    connect(m_mainToolbar, &KisPortraitMainToolbar::colorRequested, this, &KisPortraitWorkspace::colorRequested);
    connect(m_mainToolbar, &KisPortraitMainToolbar::layersSheetRequested, this, &KisPortraitWorkspace::layersSheetRequested);

    connect(KisPart::instance(), &KisPart::sigDocumentAdded, this, [this](KisDocument *) {
        KisConfig cfg(false);
        cfg.writeEntry("first_run_done", true);
        if (m_startOverlay) {
            m_startOverlay->hide();
        }
    });

    m_startOverlay->setParent(m_canvasHost);
    m_startOverlay->setGeometry(m_canvasHost->rect());
    QVBoxLayout *overlayLayout = new QVBoxLayout(m_startOverlay);
    overlayLayout->setContentsMargins(24, 24, 24, 24);
    QLabel *title = new QLabel(tr("IllustrationS"), m_startOverlay);
    QLabel *subtitle = new QLabel(tr("Draw and paint on your phone."), m_startOverlay);
    overlayLayout->addWidget(title);
    overlayLayout->addWidget(subtitle);

    auto createCanvas = [this](int w, int h) {
        KisDocument *doc = KisPart::instance()->createDocument();
        const KoColorSpace *cs = KoColorSpaceRegistry::instance()->colorSpace("RGBA", "U8", "");
        if (cs) {
            doc->newImage(tr("Unnamed"), w, h, cs, KoColor(QColor(Qt::white), cs), KisConfig::CANVAS_COLOR, 1, "", 100.0);
        }
        KisPart::instance()->addDocument(doc);
        KisMainWindow *mw = qobject_cast<KisMainWindow *>(window());
        if (mw) {
            mw->addViewAndNotifyLoadingCompleted(doc);
        }
        KisConfig cfg(false);
        cfg.writeEntry("first_run_done", true);
        m_startOverlay->hide();
    };

    QPushButton *portraitButton = new QPushButton(tr("New portrait canvas (1080x1920)"), m_startOverlay);
    QPushButton *squareButton = new QPushButton(tr("New square canvas (2048x2048)"), m_startOverlay);
    QPushButton *screenButton = new QPushButton(tr("New screen-size canvas"), m_startOverlay);
    QPushButton *openButton = new QPushButton(tr("Open existing file"), m_startOverlay);

    connect(portraitButton, &QPushButton::clicked, this, [createCanvas]() { createCanvas(1080, 1920); });
    connect(squareButton, &QPushButton::clicked, this, [createCanvas]() { createCanvas(2048, 2048); });
    connect(screenButton, &QPushButton::clicked, this, [createCanvas, this]() {
        QSize s = QGuiApplication::primaryScreen() ? QGuiApplication::primaryScreen()->size() : QSize(1080, 1920);
        createCanvas(s.width(), s.height());
    });
    connect(openButton, &QPushButton::clicked, this, [this]() {
        QAction *openAction = m_viewManager->actionCollection() ? m_viewManager->actionCollection()->action("file_open") : nullptr;
        if (openAction) openAction->trigger();
        KisConfig cfg(false);
        cfg.writeEntry("first_run_done", true);
        m_startOverlay->hide();
    });

    overlayLayout->addWidget(portraitButton);
    overlayLayout->addWidget(squareButton);
    overlayLayout->addWidget(screenButton);
    overlayLayout->addWidget(openButton);
    overlayLayout->addStretch();

    KisConfig cfg(true);
    bool firstRunDone = cfg.readEntry("first_run_done", false);
    m_startOverlay->setVisible(!firstRunDone && m_viewManager->document() == nullptr);
}

void KisPortraitWorkspace::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    if (m_startOverlay && m_canvasHost) {
        m_startOverlay->setGeometry(m_canvasHost->rect());
    }
}

bool KisPortraitWorkspace::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_canvasHost && (event->type() == QEvent::Resize || event->type() == QEvent::LayoutRequest || event->type() == QEvent::Show)) {
        if (m_startOverlay) {
            m_startOverlay->setGeometry(m_canvasHost->rect());
        }
    }
    return QWidget::eventFilter(watched, event);
}

void KisPortraitWorkspace::setCanvasWidget(QWidget *canvas)
{
    if (!canvas || canvas == m_canvasWidget) {
        return;
    }

    if (QLayout *layout = m_canvasHost->layout()) {
        while (QLayoutItem *item = layout->takeAt(0)) {
            delete item;
        }
    }
    m_canvasHost->layout()->addWidget(canvas);
    m_canvasWidget = canvas;
}

KisPropertiesSheet *KisPortraitWorkspace::propertiesSheet() const
{
    return m_propertiesSheet;
}

KisLayersSheet *KisPortraitWorkspace::layersSheet() const
{
    return m_layersSheet;
}

KisColorSheet *KisPortraitWorkspace::colorSheet() const
{
    return m_colorSheet;
}

KisBrushPresetBrowser *KisPortraitWorkspace::brushPresetBrowser() const
{
    return m_brushPresetBrowser;
}

KisCanvasAidsPanel *KisPortraitWorkspace::canvasAidsPanel() const
{
    return m_canvasAidsPanel;
}

KisReferenceBoardWindow *KisPortraitWorkspace::referenceBoardWindow() const
{
    return m_referenceBoardWindow;
}

void KisPortraitWorkspace::updateDocumentBar()
{
    KisDocument *document = m_viewManager ? m_viewManager->document() : nullptr;
    if (m_currentDocument.data() != document) {
        if (m_currentDocument) {
            disconnect(m_currentDocument.data(), nullptr, this, nullptr);
        }

        m_currentDocument = document;
        if (document) {
            connect(document, &KisDocument::modified, this, [this](bool modified) {
                if (m_documentBar) {
                    m_documentBar->setUnsaved(modified);
                }
            });
            connect(document, &KisDocument::sigPathChanged, this, [this](const QString &) {
                updateDocumentBar();
            });
        }
    }

    const QString path = document ? document->path() : QString();
    const QString fileName = path.isEmpty() ? tr("Untitled") : QFileInfo(path).fileName();
    m_documentBar->setDocumentName(fileName);
    m_documentBar->setUnsaved(document && document->isModified());
}
