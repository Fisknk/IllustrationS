/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisPortraitMainToolbar.h"

#include "KisViewManager.h"

#include "KisCanvas2.h"
#include "kis_popup_palette.h"
#include "kactioncollection.h"

#include <QAction>
#include <QHBoxLayout>
#include <QLabel>
#include <QSlider>
#include <QToolButton>

KisPortraitMainToolbar::KisPortraitMainToolbar(KisViewManager *viewManager, QWidget *parent)
    : QWidget(parent)
    , m_viewManager(viewManager)
    , m_brushEraserButton(new QToolButton(this))
    , m_toolSelectorButton(new QToolButton(this))
    , m_propertiesButton(new QToolButton(this))
    , m_colorButton(new QToolButton(this))
    , m_quickPaletteButton(new QToolButton(this))
    , m_canvasOnlyButton(new QToolButton(this))
    , m_undoButton(new QToolButton(this))
    , m_redoButton(new QToolButton(this))
    , m_layersButton(new QToolButton(this))
    , m_backDocumentButton(new QToolButton(this))
    , m_sizeSlider(new QSlider(Qt::Horizontal, this))
    , m_opacitySlider(new QSlider(Qt::Horizontal, this))
    , m_fullSettingsButton(new QToolButton(this))
{
    // Touch targets: at least 40 x 40 px for every button.
    const QList<QToolButton *> buttons = {
        m_brushEraserButton, m_toolSelectorButton, m_propertiesButton, m_colorButton,
        m_quickPaletteButton, m_canvasOnlyButton, m_undoButton, m_redoButton, m_layersButton,
        m_backDocumentButton, m_fullSettingsButton
    };
    for (QToolButton *button : buttons) {
        button->setMinimumSize(40, 40);
    }

    m_brushEraserButton->setText(tr("Brush/Eraser"));
    m_toolSelectorButton->setText(tr("Tool"));
    m_propertiesButton->setText(tr("Properties"));
    m_colorButton->setText(tr("Color"));
    m_quickPaletteButton->setText(tr("Quick Palette"));
    m_canvasOnlyButton->setText(tr("Canvas Only"));
    m_undoButton->setText(tr("Undo"));
    m_redoButton->setText(tr("Redo"));
    m_layersButton->setText(tr("Layers"));
    m_backDocumentButton->setText(tr("Back"));
    m_fullSettingsButton->setText(tr("Settings"));

    m_sizeSlider->setRange(1, 100);
    m_opacitySlider->setRange(0, 100);
    m_sizeSlider->setMinimumWidth(80);
    m_opacitySlider->setMinimumWidth(80);

    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setContentsMargins(4, 2, 4, 2);
    layout->setSpacing(4);
    layout->addWidget(m_brushEraserButton);
    layout->addWidget(m_toolSelectorButton);
    layout->addWidget(m_propertiesButton);
    layout->addWidget(m_colorButton);
    layout->addWidget(m_quickPaletteButton);
    layout->addWidget(m_canvasOnlyButton);
    layout->addWidget(m_undoButton);
    layout->addWidget(m_redoButton);
    layout->addWidget(m_layersButton);
    layout->addWidget(m_backDocumentButton);

    // Quick controls for brush-like tools. Full settings are opened by the
    // Properties request; the sliders are placeholders until Phase 2 wires
    // them to the active tool.
    QHBoxLayout *quickLayout = new QHBoxLayout();
    quickLayout->addWidget(new QLabel(tr("Size"), this));
    quickLayout->addWidget(m_sizeSlider);
    quickLayout->addWidget(new QLabel(tr("Opacity"), this));
    quickLayout->addWidget(m_opacitySlider);
    quickLayout->addWidget(m_fullSettingsButton);
    layout->addLayout(quickLayout);

    connect(m_brushEraserButton, &QToolButton::clicked, this, &KisPortraitMainToolbar::slotBrushEraserToggle);
    connect(m_quickPaletteButton, &QToolButton::clicked, this, &KisPortraitMainToolbar::slotQuickPalette);
    connect(m_toolSelectorButton, &QToolButton::clicked, this, &KisPortraitMainToolbar::toolPickerRequested);
    connect(m_propertiesButton, &QToolButton::clicked, this, &KisPortraitMainToolbar::propertiesRequested);
    connect(m_colorButton, &QToolButton::clicked, this, &KisPortraitMainToolbar::colorRequested);
    connect(m_layersButton, &QToolButton::clicked, this, &KisPortraitMainToolbar::layersSheetRequested);
    connect(m_backDocumentButton, &QToolButton::clicked, this, &KisPortraitMainToolbar::backDocumentRequested);
    connect(m_fullSettingsButton, &QToolButton::clicked, this, &KisPortraitMainToolbar::propertiesRequested);

    if (m_viewManager && m_viewManager->actionCollection()) {
        KisKActionCollection *collection = m_viewManager->actionCollection();

        if (QAction *action = collection->action(QStringLiteral("edit_undo"))) {
            m_undoButton->setDefaultAction(action);
        }
        if (QAction *action = collection->action(QStringLiteral("edit_redo"))) {
            m_redoButton->setDefaultAction(action);
        }
        if (QAction *action = collection->action(QStringLiteral("view_show_canvas_only"))) {
            m_canvasOnlyButton->setDefaultAction(action);
        }
    }
}

QSlider *KisPortraitMainToolbar::sizeSlider() const
{
    return m_sizeSlider;
}

QSlider *KisPortraitMainToolbar::opacitySlider() const
{
    return m_opacitySlider;
}

void KisPortraitMainToolbar::slotBrushEraserToggle()
{
    if (!m_viewManager || !m_viewManager->paintOpBox()) {
        return;
    }

    if (m_usingEraser) {
        m_viewManager->paintOpBox()->slotSelectBrushPreset();
    } else {
        m_viewManager->paintOpBox()->slotSelectEraserPreset();
    }
    m_usingEraser = !m_usingEraser;
    emit brushEraserToggleRequested();
}

void KisPortraitMainToolbar::slotQuickPalette()
{
    if (!m_viewManager) {
        return;
    }

    KisCanvas2 *canvas = m_viewManager->canvasBase();
    if (!canvas) {
        return;
    }

    if (!canvas->popupPalette() && m_viewManager->paintOpBox()) {
        canvas->setFavoriteResourceManager(m_viewManager->paintOpBox()->favoriteResourcesManager());
    }

    KisPopupPalette *palette = canvas->popupPalette();
    if (palette) {
        palette->popup(canvas->mapToGlobal(canvas->rect().center()));
    }
}