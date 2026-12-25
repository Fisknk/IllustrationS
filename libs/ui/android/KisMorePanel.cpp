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
{
    QVBoxLayout *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);

    QScrollArea *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    QWidget *content = new QWidget(scroll);
    QVBoxLayout *layout = new QVBoxLayout(content);
    layout->setContentsMargins(4, 4, 4, 4);

    KisKActionCollection *collection = viewManager ? viewManager->actionCollection() : nullptr;
    if (collection) {
        for (QAction *action : collection->actions()) {
            QString name = action->objectName();
            if (name.contains("filter", Qt::CaseInsensitive) ||
                name.contains("generator", Qt::CaseInsensitive) ||
                name.contains("animation", Qt::CaseInsensitive) ||
                name.contains("document", Qt::CaseInsensitive) ||
                name.contains("search", Qt::CaseInsensitive)) {
                QToolButton *button = new QToolButton(content);
                button->setDefaultAction(action);
                button->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
                layout->addWidget(button);
            }
        }
    }
    layout->addStretch();
    scroll->setWidget(content);
    outer->addWidget(scroll);
}