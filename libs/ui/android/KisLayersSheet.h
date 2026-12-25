/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_LAYERS_SHEET_H
#define KIS_LAYERS_SHEET_H

#include <QWidget>

#include <QPointer>

class KisViewManager;
class KoCanvasBase;
class KoCompositeOp;
class KisNodeManager;
class KisNodeModel;
class KisNodeFilterProxyModel;
class QComboBox;
class QShowEvent;
class QListView;
class QSlider;
class QToolButton;

/**
 * Portrait bottom sheet for the layer stack.
 *
 * It reuses Krita's KisNodeModel and node manager instead of keeping a copy
 * of layer state.
 */
class KisLayersSheet : public QWidget
{
    Q_OBJECT

public:
    explicit KisLayersSheet(KisViewManager *viewManager, QWidget *parent = nullptr);

    void setCanvas(KoCanvasBase *canvas);

protected:
    void showEvent(QShowEvent *event) override;

private slots:
    void updateCanvas();
    void addPaintLayer();
    void duplicateLayer();
    void toggleVisibility();
    void toggleLock();
    void updateLayerState();
    void removeLayer();
    void opacityChanged(int value);
    void compositeOpChanged(int index);

private:
    KisViewManager *m_viewManager;
    KisNodeManager *m_nodeManager;
    KisNodeModel *m_nodeModel;
    KisNodeFilterProxyModel *m_filteringModel;
    KoCanvasBase *m_canvas;
    QListView *m_listView;
    QSlider *m_opacitySlider;
    QComboBox *m_compositeCombo;
    QToolButton *m_visibilityButton;
    QToolButton *m_lockButton;
    QWidget *m_advancedWidget;
};

#endif // KIS_LAYERS_SHEET_H