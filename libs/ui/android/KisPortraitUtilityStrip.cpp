/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisPortraitUtilityStrip.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QToolButton>

KisPortraitUtilityStrip::KisPortraitUtilityStrip(QWidget *parent)
    : QWidget(parent)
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
    // Touch target: at least 40 x 40 px.
    button->setMinimumSize(40, 40);
    button->setText(text);
    button->setToolButtonStyle(Qt::ToolButtonTextOnly);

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