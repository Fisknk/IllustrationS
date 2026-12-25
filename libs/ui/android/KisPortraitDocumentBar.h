/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_PORTRAIT_DOCUMENT_BAR_H
#define KIS_PORTRAIT_DOCUMENT_BAR_H

#include <QWidget>

class KisViewManager;
class QLabel;
class QMenu;
class QToolButton;

/**
 * Compact document bar for Portrait mode.
 *
 * It shows the document name, an unsaved-change marker and a document menu.
 * It reuses existing Krita actions where they exist and emits settingsRequested()
 * when no preferences action is available.
 */
class KisPortraitDocumentBar : public QWidget
{
    Q_OBJECT

public:
    explicit KisPortraitDocumentBar(KisViewManager *viewManager, QWidget *parent = nullptr);

    void setDocumentName(const QString &name);
    void setUnsaved(bool unsaved);

signals:
    void settingsRequested();

private slots:
    void rebuildMenu();

private:
    KisViewManager *m_viewManager;
    QLabel *m_nameLabel;
    QLabel *m_unsavedLabel;
    QToolButton *m_menuButton;
    QMenu *m_menu;
};

#endif // KIS_PORTRAIT_DOCUMENT_BAR_H