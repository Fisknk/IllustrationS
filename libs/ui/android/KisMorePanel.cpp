/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisMorePanel.h"

#include "KisViewManager.h"
#include "kactioncollection.h"

#include <QAction>
#include <QScrollArea>
#include <QToolButton>
#include <QVBoxLayout>
#include <QWidget>

KisMorePanel::KisMorePanel(KisViewManager *viewManager, QWidget *parent)
    : QWidget(parent)
    , m_viewManager(viewManager)
    , m_content(nullptr)
    , m_contentLayout(nullptr)
{
    QVBoxLayout *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);

    QScrollArea *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    m_content = new QWidget(scroll);
    m_contentLayout = new QVBoxLayout(m_content);
    m_contentLayout->setContentsMargins(4, 4, 4, 4);
    scroll->setWidget(m_content);
    outer->addWidget(scroll);

    refresh();
}

void KisMorePanel::refresh()
{
    if (!m_contentLayout) {
        return;
    }

    while (QLayoutItem *item = m_contentLayout->takeAt(0)) {
        if (QWidget *widget = item->widget()) {
            widget->deleteLater();
        }
        delete item;
    }

    KisKActionCollection *collection = m_viewManager ? m_viewManager->actionCollection() : nullptr;
    if (collection) {
        for (QAction *action : collection->actions()) {
            const QString name = action->objectName();
            if (name.contains(QStringLiteral("filter"), Qt::CaseInsensitive) ||
                name.contains(QStringLiteral("generator"), Qt::CaseInsensitive) ||
                name.contains(QStringLiteral("animation"), Qt::CaseInsensitive) ||
                name.contains(QStringLiteral("document"), Qt::CaseInsensitive) ||
                name.contains(QStringLiteral("search"), Qt::CaseInsensitive)) {
                QToolButton *button = new QToolButton(m_content);
                button->setDefaultAction(action);
                button->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
                m_contentLayout->addWidget(button);
            }
        }
    }

    m_contentLayout->addStretch();
}
