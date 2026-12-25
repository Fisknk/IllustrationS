/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_EMPTY_CANVAS_STATE_H
#define KIS_EMPTY_CANVAS_STATE_H

#include <QWidget>

class KisViewManager;

class KisEmptyCanvasState : public QWidget
{
    Q_OBJECT

public:
    explicit KisEmptyCanvasState(KisViewManager *viewManager, QWidget *parent = nullptr);
};

#endif // KIS_EMPTY_CANVAS_STATE_H