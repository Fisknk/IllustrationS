/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisLayersSheet.h"

#include "KisViewManager.h"

#include <KoCanvasBase.h>
#include <KoCompositeOp.h>

#include <KisNodeManager.h>
#include <kis_node_model.h>
#include <kis_node_filter_proxy_model.h>
#include <KisSelectionActionsAdapter.h>
#include <KisDummiesFacadeBase.h>
#include <KisShapeController.h>

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QListView>
#include <QPushButton>
#include <QShowEvent>
#include <QSlider>
#include <QVBoxLayout>

#include <KisDocument.h>
#include <KisView.h>

KisLayersSheet::KisLayersSheet(KisViewManager *viewManager, QWidget *parent)
    : QWidget(parent)
    , m_viewManager(viewManager)
    , m_nodeManager(viewManager ? viewManager->nodeManager() : nullptr)
    , m_nodeModel(new KisNodeModel(this, 2))
    , m_filteringModel(new KisNodeFilterProxyModel(this))
    , m_canvas(nullptr)
    , m_listView(new QListView(this))
    , m_opacitySlider(new QSlider(Qt::Horizontal, this))
    , m_compositeCombo(new QComboBox(this))
    , m_advancedWidget(new QWidget(this))
{
    m_filteringModel->setNodeModel(m_nodeModel);
    m_listView->setModel(m_filteringModel);
    m_listView->setDragEnabled(true);
    m_listView->setAcceptDrops(true);
    m_listView->setDropIndicatorShown(true);
    m_listView->setDefaultDropAction(Qt::MoveAction);

    m_opacitySlider->setRange(0, 100);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 4, 4, 4);
    layout->setSpacing(4);

    QHBoxLayout *actions = new QHBoxLayout();
    QPushButton *addButton = new QPushButton(tr("Add"), this);
    QPushButton *duplicateButton = new QPushButton(tr("Duplicate"), this);
    QPushButton *deleteButton = new QPushButton(tr("Delete"), this);
    actions->addWidget(addButton);
    actions->addWidget(duplicateButton);
    actions->addWidget(deleteButton);
    layout->addLayout(actions);

    layout->addWidget(m_listView, 1);

    QVBoxLayout *advancedLayout = new QVBoxLayout(m_advancedWidget);
    advancedLayout->setContentsMargins(0, 0, 0, 0);
    advancedLayout->addWidget(new QLabel(tr("Opacity"), m_advancedWidget));
    advancedLayout->addWidget(m_opacitySlider);
    QPushButton *propertiesButton = new QPushButton(tr("Layer properties"), m_advancedWidget);
    connect(propertiesButton, &QPushButton::clicked, this, [this]() {
        if (m_nodeManager && m_nodeManager->activeNode()) {
            m_nodeManager->nodeProperties(m_nodeManager->activeNode());
        }
    });
    advancedLayout->addWidget(propertiesButton);
    m_advancedWidget->setVisible(false);

    QPushButton *advancedToggle = new QPushButton(tr("Advanced"), this);
    connect(advancedToggle, &QPushButton::clicked, this, [this]() {
        m_advancedWidget->setVisible(!m_advancedWidget->isVisible());
    });
    layout->addWidget(advancedToggle);
    layout->addWidget(m_advancedWidget);

    connect(addButton, &QPushButton::clicked, this, &KisLayersSheet::addPaintLayer);
    connect(duplicateButton, &QPushButton::clicked, this, &KisLayersSheet::duplicateLayer);
    connect(deleteButton, &QPushButton::clicked, this, &KisLayersSheet::removeLayer);
    connect(m_opacitySlider, &QSlider::valueChanged, this, &KisLayersSheet::opacityChanged);
    connect(m_compositeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &KisLayersSheet::compositeOpChanged);

    // Canvas is refreshed when the sheet is shown.
}

void KisLayersSheet::setCanvas(KoCanvasBase *canvas)
{
    if (m_canvas == canvas) {
        return;
    }

    if (m_canvas) {
        m_filteringModel->unsetDummiesFacade();
        disconnect(m_canvas, 0, this, 0);
        if (m_nodeManager) {
            disconnect(m_nodeManager, 0, this, 0);
            m_nodeManager->slotSetSelectedNodes(KisNodeList());
        }
    }

    m_canvas = dynamic_cast<KoCanvasBase *>(canvas);

    if (m_canvas && m_viewManager) {
        KisDocument *doc = static_cast<KisDocument *>(m_canvas->imageView()->document());
        KisShapeController *shapeController = dynamic_cast<KisShapeController *>(doc->shapeController());
        KisDummiesFacadeBase *dummiesFacade = static_cast<KisDummiesFacadeBase *>(shapeController);

        QScopedPointer<KisSelectionActionsAdapter> adapter(
            new KisSelectionActionsAdapter(m_viewManager->selectionManager()));

        m_nodeModel->setDummiesFacade(dummiesFacade,
                                      m_canvas->image(),
                                      shapeController,
                                      adapter.data(),
                                      m_nodeManager);
        adapter.take();

        if (m_nodeManager) {
            connect(m_nodeManager, SIGNAL(sigUiNeedChangeActiveNode(KisNodeSP)),
                    m_filteringModel, SLOT(setActiveNode(KisNodeSP)));
        }
    }
}

void KisLayersSheet::updateCanvas()
{
    if (m_viewManager) {
        setCanvas(m_viewManager->canvasBase());
    }
}

void KisLayersSheet::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    updateCanvas();
}

void KisLayersSheet::addPaintLayer()
{
    if (m_nodeManager) {
        m_nodeManager->createPaintLayer();
    }
}

void KisLayersSheet::duplicateLayer()
{
    if (m_nodeManager) {
        m_nodeManager->duplicateActiveNode();
    }
}

void KisLayersSheet::removeLayer()
{
    if (m_nodeManager) {
        m_nodeManager->removeNode();
    }
}

void KisLayersSheet::opacityChanged(int value)
{
    if (m_nodeManager) {
        m_nodeManager->nodeOpacityChanged(value / 100.0);
    }
}

void KisLayersSheet::compositeOpChanged(int index)
{
    Q_UNUSED(index);
    // Composite op is handled by Krita's node manager through its own actions.
}