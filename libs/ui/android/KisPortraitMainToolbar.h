/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_PORTRAIT_MAIN_TOOLBAR_H
#define KIS_PORTRAIT_MAIN_TOOLBAR_H

#include <QWidget>

class KisViewManager;
class QSlider;
class QToolButton;

/**
 * Bottom main toolbar for Portrait mode.
 *
 * Undo, Redo and Canvas Only reuse existing Krita actions. The remaining
 * buttons emit requests for phases that add their sheet content later.
 */
class KisPortraitMainToolbar : public QWidget
{
    Q_OBJECT

public:
    explicit KisPortraitMainToolbar(KisViewManager *viewManager, QWidget *parent = nullptr);

    QSlider *sizeSlider() const;
    QSlider *opacitySlider() const;

signals:
    void brushEraserToggleRequested();
    void toolPickerRequested();
    void propertiesRequested();
    void colorRequested();
    void layersSheetRequested();
    void backDocumentRequested();

private:
    KisViewManager *m_viewManager;

private slots:
    void slotBrushEraserToggle();
    void slotQuickPalette();
    QToolButton *m_brushEraserButton;
    QToolButton *m_toolSelectorButton;
    QToolButton *m_propertiesButton;
    QToolButton *m_colorButton;
    QToolButton *m_quickPaletteButton;
    QToolButton *m_canvasOnlyButton;
    QToolButton *m_undoButton;
    QToolButton *m_redoButton;
    QToolButton *m_layersButton;
    QToolButton *m_backDocumentButton;
    QSlider *m_sizeSlider;
    QSlider *m_opacitySlider;
    QToolButton *m_fullSettingsButton;

    bool m_usingEraser {false};
};

#endif // KIS_PORTRAIT_MAIN_TOOLBAR_H