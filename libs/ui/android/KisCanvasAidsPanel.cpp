/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisCanvasAidsPanel.h"

#include "KisViewManager.h"
#include "kactioncollection.h"

#include <QAction>
#include <QGroupBox>
#include <QToolButton>
#include <QVBoxLayout>

KisCanvasAidsPanel::KisCanvasAidsPanel(KisViewManager *viewManager, QWidget *parent)
    : QWidget(parent)
    , m_viewManager(viewManager)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 4, 4, 4);
    refresh();
}

void KisCanvasAidsPanel::refresh()
{
    QVBoxLayout *layout = qobject_cast<QVBoxLayout *>(this->layout());
    if (!layout) {
        return;
    }

    while (QLayoutItem *item = layout->takeAt(0)) {
        if (QWidget *widget = item->widget()) {
            widget->deleteLater();
        }
        delete item;
    }

    KisKActionCollection *collection = m_viewManager ? m_viewManager->actionCollection() : nullptr;

    QVBoxLayout *currentSectionLayout = nullptr;
    const auto makeButton = [this, collection, &currentSectionLayout](const QString &name) {
        if (!collection) {
            return;
        }
        QAction *action = collection->action(name);
        if (!action) {
            return;
        }
        QToolButton *button = new QToolButton(this);
        button->setDefaultAction(action);
        button->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        if (currentSectionLayout) {
            currentSectionLayout->addWidget(button);
        }
    };

    const auto section = [this, &currentSectionLayout, layout](const QString &title) {
        QGroupBox *box = new QGroupBox(title, this);
        currentSectionLayout = new QVBoxLayout(box);
        layout->addWidget(box);
    };

    section(tr("Guides"));
    makeButton(QStringLiteral("view_show_guides"));
    makeButton(QStringLiteral("view_lock_guides"));

    section(tr("Grid"));
    makeButton(QStringLiteral("view_grid"));
    makeButton(QStringLiteral("view_pixel_grid"));
    makeButton(QStringLiteral("view_snap_to_grid"));
    makeButton(QStringLiteral("view_snap_to_guides"));
    makeButton(QStringLiteral("view_snap_to_pixel"));

    section(tr("Assistants"));
    makeButton(QStringLiteral("view_toggle_painting_assistants"));
    makeButton(QStringLiteral("view_toggle_assistant_previews"));

    section(tr("Symmetry and Mirror"));
    makeButton(QStringLiteral("mirror_canvas"));

    layout->addStretch();
}
