/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_BRUSH_PRESET_BROWSER_H
#define KIS_BRUSH_PRESET_BROWSER_H

#include <QWidget>
#include <QShowEvent>

class KisViewManager;
class KisPaintOpPresetsChooserPopup;
class QTabWidget;

/**
 * Tall sheet for browsing and selecting brush presets.
 *
 * It reuses Krita's existing preset chooser popup instead of a new store.
 */
class KisBrushPresetBrowser : public QWidget
{
    Q_OBJECT

public:
    explicit KisBrushPresetBrowser(KisViewManager *viewManager, QWidget *parent = nullptr);

    void setCanvas(KoCanvasBase *canvas);

protected:
    void showEvent(QShowEvent *event) override;

private:
    KisViewManager *m_viewManager;
    QTabWidget *m_tabs;
    QList<KisPaintOpPresetsChooserPopup *> m_choosers;
    KoCanvasBase *m_canvas;
};

#endif // KIS_BRUSH_PRESET_BROWSER_H