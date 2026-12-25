/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_MORE_PANEL_H
#define KIS_MORE_PANEL_H

#include <QWidget>

class KisViewManager;
class QVBoxLayout;

class KisMorePanel : public QWidget
{
    Q_OBJECT

public:
    explicit KisMorePanel(KisViewManager *viewManager, QWidget *parent = nullptr);

    void refresh();

private:
    KisViewManager *m_viewManager;
    QWidget *m_content;
    QVBoxLayout *m_contentLayout;
};

#endif // KIS_MORE_PANEL_H