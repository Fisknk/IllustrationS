/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisPortraitDocumentBar.h"

#include "KisViewManager.h"

#include "kactioncollection.h"

#include <QAction>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QToolButton>

KisPortraitDocumentBar::KisPortraitDocumentBar(KisViewManager *viewManager, QWidget *parent)
    : QWidget(parent)
    , m_viewManager(viewManager)
    , m_nameLabel(new QLabel(tr("Untitled"), this))
    , m_unsavedLabel(new QLabel(QStringLiteral("*"), this))
    , m_menuButton(new QToolButton(this))
    , m_menu(new QMenu(this))
{
    // Touch target: at least 40 x 40 px for the menu button.
    m_menuButton->setMinimumSize(40, 40);
    m_menuButton->setText(tr("Document"));
    m_menuButton->setPopupMode(QToolButton::InstantPopup);
    m_menuButton->setMenu(m_menu);
    connect(m_menu, &QMenu::aboutToShow, this, &KisPortraitDocumentBar::rebuildMenu);
    m_unsavedLabel->hide();

    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setContentsMargins(4, 2, 4, 2);
    layout->setSpacing(4);
    layout->addWidget(m_nameLabel, 1);
    layout->addWidget(m_unsavedLabel);
    layout->addWidget(m_menuButton);

}

void KisPortraitDocumentBar::rebuildMenu()
{
    m_menu->clear();
    if (!m_viewManager || !m_viewManager->actionCollection()) {
        return;
    }

    KisKActionCollection *collection = m_viewManager->actionCollection();
    const auto addAction = [this, collection](const QString &name) {
        if (QAction *action = collection->action(name)) {
            m_menu->addAction(action);
        }
    };

    addAction(QStringLiteral("file_save"));
    addAction(QStringLiteral("file_export_file"));
    addAction(QStringLiteral("file_import_file"));
    addAction(QStringLiteral("options_configure"));
    addAction(QStringLiteral("file_close"));

    if (m_menu->isEmpty()) {
        QAction *settingsAction = new QAction(tr("Settings"), m_menu);
        connect(settingsAction, &QAction::triggered, this, &KisPortraitDocumentBar::settingsRequested);
        m_menu->addAction(settingsAction);
    }
}

void KisPortraitDocumentBar::setDocumentName(const QString &name)
{
    m_nameLabel->setText(name.isEmpty() ? tr("Untitled") : name);
}

void KisPortraitDocumentBar::setUnsaved(bool unsaved)
{
    m_unsavedLabel->setVisible(unsaved);
}