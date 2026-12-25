/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_CANVAS_AIDS_PANEL_H
#define KIS_CANVAS_AIDS_PANEL_H

#include <QWidget>
#include <QString>

class KisViewManager;

class KisCanvasAidsPanel : public QWidget
{
    Q_OBJECT

public:
    explicit KisCanvasAidsPanel(KisViewManager *viewManager, QWidget *parent = nullptr);

private:
    void addSection(const QString &title);
    void addAction(const QString &actionName);
    KisViewManager *m_viewManager;
};

#endif // KIS_CANVAS_AIDS_PANEL_H