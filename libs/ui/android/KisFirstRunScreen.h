/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_FIRST_RUN_SCREEN_H
#define KIS_FIRST_RUN_SCREEN_H

#include <QWidget>

class KisViewManager;

class KisFirstRunScreen : public QWidget
{
    Q_OBJECT

public:
    explicit KisFirstRunScreen(KisViewManager *viewManager, QWidget *parent = nullptr);
};

#endif // KIS_FIRST_RUN_SCREEN_H