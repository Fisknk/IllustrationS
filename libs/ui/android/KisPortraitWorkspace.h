/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_PORTRAIT_WORKSPACE_H
#define KIS_PORTRAIT_WORKSPACE_H

#include <QWidget>
#include <QPointer>

class KisPortraitDocumentBar;
class KisPropertiesSheet;
class KisLayersSheet;
class KisColorSheet;
class KisBrushPresetBrowser;
class KisCanvasAidsPanel;
class KisReferenceBoardWindow;
class KisMorePanel;
class KisPortraitMainToolbar;
class KisPortraitUtilityStrip;
class KisToolPickerModel;
class KisToolPickerView;
class KisDocument;
class KisViewManager;
class QStackedWidget;

/**
 * Portrait workspace shell.
 *
 * It owns the portrait chrome and hosts the existing canvas widget. It does
 * not own painting state.
 */
class KisPortraitWorkspace : public QWidget
{
    Q_OBJECT

public:
    explicit KisPortraitWorkspace(KisViewManager *viewManager, QWidget *canvas, QWidget *parent = nullptr);

    void setCanvasWidget(QWidget *canvas);

signals:
    void toolPickerRequested();
    void propertiesRequested();
    void colorRequested();
    void layersSheetRequested();
    void backDocumentRequested();
    void brushEraserToggleRequested();

    void viewUtilityRequested();
    void selectionAreaUtilityRequested();
    void stabilizerUtilityRequested();
    void shapeUtilityRequested();
    void rulerCanvasAidsUtilityRequested();
    void materialResourcesUtilityRequested();

    void settingsRequested();

private:
    KisViewManager *m_viewManager;
    KisPortraitDocumentBar *m_documentBar;
    KisPortraitUtilityStrip *m_utilityStrip;
    QWidget *m_canvasHost;
    QWidget *m_canvasWidget;
    KisPortraitMainToolbar *m_mainToolbar;
    QWidget *m_sheetHost;
    QStackedWidget *m_sheetStack;
    KisPropertiesSheet *m_propertiesSheet;
    KisLayersSheet *m_layersSheet;
    KisColorSheet *m_colorSheet;
    KisBrushPresetBrowser *m_brushPresetBrowser;
    KisToolPickerModel *m_toolPickerModel;
    KisToolPickerView *m_toolPickerView;
    KisCanvasAidsPanel *m_canvasAidsPanel;
    KisReferenceBoardWindow *m_referenceBoardWindow;
    KisMorePanel *m_morePanel;
    QWidget *m_startOverlay;
    QPointer<KisDocument> m_currentDocument;

    void updateDocumentBar();

protected:
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

public:
    KisPropertiesSheet *propertiesSheet() const;
    KisLayersSheet *layersSheet() const;
    KisColorSheet *colorSheet() const;
    KisBrushPresetBrowser *brushPresetBrowser() const;
    KisCanvasAidsPanel *canvasAidsPanel() const;
    KisReferenceBoardWindow *referenceBoardWindow() const;

#endif // KIS_PORTRAIT_WORKSPACE_H