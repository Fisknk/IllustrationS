/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisEmptyCanvasState.h"

#include "KisViewManager.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

KisEmptyCanvasState::KisEmptyCanvasState(KisViewManager *viewManager, QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 16, 16, 16);

    layout->addWidget(new QLabel(tr("No document open"), this));
    layout->addWidget(new QPushButton(tr("Create"), this));
    layout->addWidget(new QPushButton(tr("Open"), this));
    layout->addStretch();

    Q_UNUSED(viewManager);
}