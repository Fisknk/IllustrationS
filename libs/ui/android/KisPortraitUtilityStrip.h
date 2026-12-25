/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_PORTRAIT_UTILITY_STRIP_H
#define KIS_PORTRAIT_UTILITY_STRIP_H

#include <QWidget>

/**
 * Horizontally scrollable utility strip for Portrait mode.
 *
 * Each button emits a request signal. The actual popovers are added in later
 * phases, so no panel content is faked here.
 */
class KisViewManager;
class QHBoxLayout;
class QMenu;

class KisPortraitUtilityStrip : public QWidget
{
    Q_OBJECT

public:
    explicit KisPortraitUtilityStrip(KisViewManager *viewManager, QWidget *parent = nullptr);

signals:
    void rulerCanvasAidsRequested();
    void referenceBoardRequested();
    void moreRequested();

private:
    KisViewManager *m_viewManager;
    void addButton(QHBoxLayout *layout, const QString &text, int index);
    QMenu *createMenu(int index);
};

#endif // KIS_PORTRAIT_UTILITY_STRIP_H