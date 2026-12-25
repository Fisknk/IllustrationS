/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisFirstRunScreen.h"

#include "KisViewManager.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

KisFirstRunScreen::KisFirstRunScreen(KisViewManager *viewManager, QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 16, 16, 16);

    layout->addWidget(new QLabel(tr("IllustrationS"), this));
    layout->addWidget(new QLabel(tr("Draw and paint on your phone."), this));

    QPushButton *portraitButton = new QPushButton(tr("New 1080x1920 portrait canvas"), this);
    QPushButton *squareButton = new QPushButton(tr("New 2048x2048 square canvas"), this);
    QPushButton *screenButton = new QPushButton(tr("New screen-size canvas"), this);
    QPushButton *openButton = new QPushButton(tr("Open existing file"), this);

    layout->addWidget(portraitButton);
    layout->addWidget(squareButton);
    layout->addWidget(screenButton);
    layout->addWidget(openButton);
    layout->addStretch();

    Q_UNUSED(viewManager);
}