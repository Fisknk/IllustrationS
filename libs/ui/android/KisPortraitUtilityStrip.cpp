/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisPortraitUtilityStrip.h"

#include "KisViewManager.h"

#include <QAction>
#include <QFrame>
#include <QHBoxLayout>
#include <QMenu>
#include <QScrollArea>
#include <QToolButton>

KisPortraitUtilityStrip::KisPortraitUtilityStrip(KisViewManager *viewManager, QWidget *parent)
    : QWidget(parent)
    , m_viewManager(viewManager)
{
    QScrollArea *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setFrameShape(QFrame::NoFrame);

    QWidget *content = new QWidget(scrollArea);
    QHBoxLayout *layout = new QHBoxLayout(content);
    layout->setContentsMargins(4, 2, 4, 2);
    layout->setSpacing(4);

    addButton(layout, tr("View"), 0);
    addButton(layout, tr("Selection Area"), 1);
    addButton(layout, tr("Stabilizer"), 2);
    addButton(layout, tr("Shape"), 3);
    addButton(layout, tr("Ruler"), 4);
    addButton(layout, tr("Material"), 5);

    scrollArea->setWidget(content);

    QHBoxLayout *outerLayout = new QHBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->addWidget(scrollArea);
}

void KisPortraitUtilityStrip::addButton(QHBoxLayout *layout, const QString &text, int index)
{
    QToolButton *button = new QToolButton(this);
    button->setMinimumSize(40, 40);
    button->setText(text);
    button->setToolButtonStyle(Qt::ToolButtonTextOnly);

    QMenu *menu = createMenu(index);
    if (menu && !menu->actions().isEmpty()) {
        button->setMenu(menu);
        button->setPopupMode(QToolButton::InstantPopup);
    }

    switch (index) {
    case 0:
        connect(button, &QToolButton::clicked, this, &KisPortraitUtilityStrip::viewRequested);
        break;
    case 1:
        connect(button, &QToolButton::clicked, this, &KisPortraitUtilityStrip::selectionAreaRequested);
        break;
    case 2:
        connect(button, &QToolButton::clicked, this, &KisPortraitUtilityStrip::stabilizerRequested);
        break;
    case 3:
        connect(button, &QToolButton::clicked, this, &KisPortraitUtilityStrip::shapeRequested);
        break;
    case 4:
        connect(button, &QToolButton::clicked, this, &KisPortraitUtilityStrip::rulerCanvasAidsRequested);
        break;
    case 5:
        connect(button, &QToolButton::clicked, this, &KisPortraitUtilityStrip::materialResourcesRequested);
        break;
    default:
        break;
    }

    layout->addWidget(button);
}

QMenu *KisPortraitUtilityStrip::createMenu(int index)
{
    QMenu *menu = new QMenu(this);
    if (!m_viewManager) {
        return menu;
    }
    KisActionCollection *collection = m_viewManager->actionCollection();
    auto addAction = [menu, collection](const QString &name) {
        if (!collection) return;
        QAction *action = collection->action(name);
        if (action) {
            menu->addAction(action);
        }
    };

    switch (index) {
    case 0: // View
        addAction(QStringLiteral("view_show_canvas_only"));
        addAction(QStringLiteral("view_grid"));
        addAction(QStringLiteral("view_pixel_grid"));
        addAction(QStringLiteral("view_show_guides"));
        addAction(QStringLiteral("view_lock_guides"));
        addAction(QStringLiteral("view_toggle_painting_assistants"));
        addAction(QStringLiteral("view_toggle_assistant_previews"));
        // reference board visibility is deferred to Phase 5
        break;
    case 1: // Selection Area
        addAction(QStringLiteral("selection_replace"));
        addAction(QStringLiteral("selection_add"));
        addAction(QStringLiteral("selection_subtract"));
        addAction(QStringLiteral("selection_intersect"));
        addAction(QStringLiteral("invert_selection"));
        addAction(QStringLiteral("feather_selection"));
        addAction(QStringLiteral("grow_selection"));
        addAction(QStringLiteral("shrink_selection_unlocked"));
        addAction(QStringLiteral("edit_deselect"));
        break;
    case 2: // Stabilizer
        addAction(QStringLiteral("set_no_brush_smoothing"));
        addAction(QStringLiteral("set_simple_brush_smoothing"));
        addAction(QStringLiteral("set_weighted_brush_smoothing"));
        addAction(QStringLiteral("set_stabilizer_brush_smoothing"));
        addAction(QStringLiteral("set_pixel_perfect_smoothing"));
        break;
    case 3: // Shape
        addAction(QStringLiteral("KisToolPath"));
        addAction(QStringLiteral("KisToolPolygon"));
        addAction(QStringLiteral("KisToolPolyline"));
        addAction(QStringLiteral("KisToolSelectPath"));
        break;
    case 4: // Ruler/Canvas Aids
        addAction(QStringLiteral("view_grid"));
        addAction(QStringLiteral("view_show_guides"));
        addAction(QStringLiteral("view_lock_guides"));
        addAction(QStringLiteral("view_snap_to_grid"));
        addAction(QStringLiteral("view_snap_to_guides"));
        addAction(QStringLiteral("view_snap_to_pixel"));
        addAction(QStringLiteral("view_toggle_painting_assistants"));
        addAction(QStringLiteral("view_toggle_assistant_previews"));
        addAction(QStringLiteral("mirror_canvas"));
        {
            QAction *panelAction = menu->addAction(tr("Canvas Aids Panel..."));
            connect(panelAction, &QAction::triggered, this, &KisPortraitUtilityStrip::rulerCanvasAidsRequested);
        }
        break;
    case 5: // Material/Resources
        addAction(QStringLiteral("manage_resources"));
        break;
    default:
        break;
    }

    return menu;
}