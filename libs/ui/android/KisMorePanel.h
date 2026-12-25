/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_MORE_PANEL_H
#define KIS_MORE_PANEL_H

#include <QWidget>

class KisViewManager;

class KisMorePanel : public QWidget
{
    Q_OBJECT

public:
    explicit KisMorePanel(KisViewManager *viewManager, QWidget *parent = nullptr);
};

#endif // KIS_MORE_PANEL_H