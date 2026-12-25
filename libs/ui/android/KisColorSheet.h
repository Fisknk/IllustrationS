/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_COLOR_SHEET_H
#define KIS_COLOR_SHEET_H

#include <QWidget>

#include <QPointer>

class KisViewManager;
class KisVisualColorSelector;
class KisUniqueColorSet;
class KisPaletteModel;
class KisPaletteView;
class KisPaletteChooser;
class QGridLayout;
class QShowEvent;
class QScrollArea;

/**
 * Portrait bottom sheet for color selection.
 *
 * It reuses Krita's visual color selector and canvas color history.
 */
class KisColorSheet : public QWidget
{
    Q_OBJECT

public:
    explicit KisColorSheet(KisViewManager *viewManager, QWidget *parent = nullptr);

    void setExpanded(bool expanded);

signals:
    void expandRequested(bool expanded);

protected:
    void showEvent(QShowEvent *event) override;

private slots:
    void colorSelected();
    void swapColors();

private:
    KisViewManager *m_viewManager;
    KisVisualColorSelector *m_selector;
    KisUniqueColorSet *m_colorHistoryModel;
    QGridLayout *m_historyLayout;
    KisPaletteModel *m_paletteModel;
    KisPaletteView *m_paletteView;
    KisPaletteChooser *m_paletteChooser;
    bool m_expanded;
};

#endif // KIS_COLOR_SHEET_H