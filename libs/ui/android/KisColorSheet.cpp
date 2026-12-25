/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisColorSheet.h"

#include "KisViewManager.h"

#include <KisVisualColorSelector.h>
#include <kis_canvas_resource_provider.h>

#include <KoColor.h>

#include <QHBoxLayout>
#include <QLabel>
#include <QListView>
#include <QPushButton>
#include <QShowEvent>
#include <QVBoxLayout>

KisColorSheet::KisColorSheet(KisViewManager *viewManager, QWidget *parent)
    : QWidget(parent)
    , m_viewManager(viewManager)
    , m_selector(new KisVisualColorSelector(this))
    , m_recentColors(new QListView(this))
    , m_expanded(false)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 4, 4, 4);
    layout->setSpacing(4);

    QHBoxLayout *actions = new QHBoxLayout();
    QPushButton *swapButton = new QPushButton(tr("Swap"), this);
    QPushButton *expandButton = new QPushButton(tr("Expand"), this);
    actions->addWidget(swapButton);
    actions->addWidget(expandButton);
    layout->addLayout(actions);

    layout->addWidget(m_selector, 1);
    layout->addWidget(new QLabel(tr("Recent colors"), this));
    layout->addWidget(m_recentColors);

    connect(m_selector, &KisColorSelectorInterface::sigNewColor, this, [this](const KoColor &color) {
        if (m_viewManager && m_viewManager->canvasResourceProvider()) {
            m_viewManager->canvasResourceProvider()->setFGColor(color);
        }
    });
    connect(swapButton, &QPushButton::clicked, this, &KisColorSheet::swapColors);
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
        setMaximumHeight(320);
    }
}

void KisColorSheet::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    if (m_viewManager && m_viewManager->canvasResourceProvider()) {
        m_selector->slotSetColor(m_viewManager->canvasResourceProvider()->fgColor());
    }
}

void KisColorSheet::colorSelected()
{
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
}