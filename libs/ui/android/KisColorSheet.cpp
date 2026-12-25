/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisColorSheet.h"

#include "KisViewManager.h"

#include <KisVisualColorSelector.h>
#include <kis_canvas_resource_provider.h>

#include <KisPaletteModel.h>
#include <kis_palette_view.h>
#include <KisPaletteChooser.h>

#include <KisUniqueColorSet.h>

#include <KoColor.h>
#include <KoColorSpaceRegistry.h>
#include <KoResourceServerProvider.h>
#include <KoColorSet.h>

#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QShowEvent>
#include <QVBoxLayout>
#include <QWidget>

KisColorSheet::KisColorSheet(KisViewManager *viewManager, QWidget *parent)
    : QWidget(parent)
    , m_viewManager(viewManager)
    , m_selector(new KisVisualColorSelector(this))
    , m_colorHistoryModel(nullptr)
    , m_historyLayout(new QGridLayout())
    , m_paletteModel(new KisPaletteModel(this))
    , m_paletteView(new KisPaletteView(this))
    , m_paletteChooser(new KisPaletteChooser(this))
    , m_expanded(false)
{
    m_paletteView->setPaletteModel(m_paletteModel);

    QVBoxLayout *content = new QVBoxLayout();
    content->setContentsMargins(4, 4, 4, 4);
    content->setSpacing(4);

    QHBoxLayout *actions = new QHBoxLayout();
    QPushButton *swapButton = new QPushButton(tr("Swap"), this);
    QPushButton *resetButton = new QPushButton(tr("Reset"), this);
    QPushButton *expandButton = new QPushButton(tr("Expand"), this);
    actions->addWidget(swapButton);
    actions->addWidget(resetButton);
    actions->addWidget(expandButton);
    content->addLayout(actions);

    content->addWidget(m_selector, 1);

    content->addWidget(new QLabel(tr("Recent colors"), this));
    QWidget *historyWidget = new QWidget(this);
    historyWidget->setLayout(m_historyLayout);
    content->addWidget(historyWidget);

    content->addWidget(new QLabel(tr("Palette"), this));
    content->addWidget(m_paletteChooser);
    content->addWidget(m_paletteView, 1);

    QScrollArea *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    QWidget *container = new QWidget(scroll);
    container->setLayout(content);
    scroll->setWidget(container);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(scroll);

    connect(m_selector, &KisColorSelectorInterface::sigNewColor, this, [this](const KoColor &color) {
        if (m_viewManager && m_viewManager->canvasResourceProvider()) {
            m_viewManager->canvasResourceProvider()->setFGColor(color);
        }
    });
    connect(m_paletteView, &KisPaletteView::sigColorSelected, this, [this](const KoColor &color) {
        if (m_viewManager && m_viewManager->canvasResourceProvider()) {
            m_viewManager->canvasResourceProvider()->setFGColor(color);
        }
        m_selector->slotSetColor(color);
    });
    connect(m_paletteChooser, &KisPaletteChooser::sigPaletteSelected, this, [this](KoColorSetSP palette) {
        m_paletteModel->setColorSet(palette);
    });
    connect(swapButton, &QPushButton::clicked, this, &KisColorSheet::swapColors);
    connect(resetButton, &QPushButton::clicked, this, [this]() {
        if (m_viewManager && m_viewManager->canvasResourceProvider()) {
            KoColor c;
            c = KoColor(KoColorSpaceRegistry::instance()->rgb8());
            m_viewManager->canvasResourceProvider()->setFGColor(c);
            m_selector->slotSetColor(c);
        }
    });
    connect(expandButton, &QPushButton::clicked, this, [this]() {
        m_expanded = !m_expanded;
        setExpanded(m_expanded);
        emit expandRequested(m_expanded);
    });
}

void KisColorSheet::setExpanded(bool expanded)
{
    m_expanded = expanded;
    if (expanded) {
        setMaximumHeight(QWIDGETSIZE_MAX);
    } else {
        setMaximumHeight(420);
    }
}

void KisColorSheet::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    if (!m_viewManager || !m_viewManager->canvasResourceProvider()) {
        return;
    }
    KoColor fg = m_viewManager->canvasResourceProvider()->fgColor();
    m_selector->slotSetColor(fg);

    m_colorHistoryModel = m_viewManager->canvasResourceProvider()->colorHistoryModel();
    if (m_colorHistoryModel) {
        auto rebuildHistory = [this]() {
            QLayoutItem *item;
            while ((item = m_historyLayout->takeAt(0))) {
                if (item->widget()) {
                    item->widget()->deleteLater();
                }
                delete item;
            }
            if (!m_colorHistoryModel) return;
            int row = 0, col = 0;
            for (int i = 0; i < m_colorHistoryModel->size(); ++i) {
                KoColor c = m_colorHistoryModel->color(i);
                QPushButton *btn = new QPushButton(this);
                btn->setFixedSize(24, 24);
                btn->setStyleSheet(QString("background-color: %1;").arg(c.toQColor().name()));
                connect(btn, &QPushButton::clicked, this, [this, c]() {
                    if (m_viewManager && m_viewManager->canvasResourceProvider()) {
                        m_viewManager->canvasResourceProvider()->setFGColor(c);
                    }
                    m_selector->slotSetColor(c);
                });
                m_historyLayout->addWidget(btn, row, col);
                if (++col >= 8) { col = 0; ++row; }
            }
        };
        connect(m_colorHistoryModel, &KisUniqueColorSet::sigReset, this, rebuildHistory, Qt::UniqueConnection);
        connect(m_colorHistoryModel, &KisUniqueColorSet::sigColorAdded, this, rebuildHistory, Qt::UniqueConnection);
        rebuildHistory();
    }

    m_paletteChooser->setCurrentItem(nullptr);
}

void KisColorSheet::swapColors()
{
    if (!m_viewManager || !m_viewManager->canvasResourceProvider()) {
        return;
    }
    KoColor fg = m_viewManager->canvasResourceProvider()->fgColor();
    KoColor bg = m_viewManager->canvasResourceProvider()->bgColor();
    m_viewManager->canvasResourceProvider()->setFGColor(bg);
    m_viewManager->canvasResourceProvider()->setBGColor(fg);
    m_selector->slotSetColor(bg);
}