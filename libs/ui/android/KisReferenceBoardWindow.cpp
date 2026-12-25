/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisReferenceBoardWindow.h"

#include "KisViewManager.h"

#include <KisReferenceImage.h>
#include <kis_canvas2.h>

#include <QFileDialog>
#include <QHBoxLayout>
#include <QImage>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include <QVBoxLayout>
#include <QWidget>

KisReferenceBoardWindow::KisReferenceBoardWindow(KisViewManager *viewManager, QWidget *parent)
    : QWidget(parent, Qt::Tool | Qt::WindowStaysOnTopHint)
    , m_viewManager(viewManager)
    , m_currentIndex(-1)
    , m_collapsed(false)
    , m_imageLabel(new QLabel(this))
    , m_opacitySlider(new QSlider(Qt::Horizontal, this))
    , m_saturationSlider(new QSlider(Qt::Horizontal, this))
{
    setWindowTitle(tr("Reference Board"));
    resize(320, 320);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 4, 4, 4);

    QHBoxLayout *titleBar = new QHBoxLayout();
    QPushButton *collapseButton = new QPushButton(tr("_"), this);
    QPushButton *closeButton = new QPushButton(tr("X"), this);
    titleBar->addWidget(new QLabel(tr("Reference Board"), this));
    titleBar->addStretch();
    titleBar->addWidget(collapseButton);
    titleBar->addWidget(closeButton);
    layout->addLayout(titleBar);

    m_imageLabel->setMinimumSize(120, 120);
    m_imageLabel->setScaledContents(true);
    layout->addWidget(m_imageLabel, 1);

    QHBoxLayout *nav = new QHBoxLayout();
    QPushButton *prevButton = new QPushButton(tr("<"), this);
    QPushButton *addButton = new QPushButton(tr("Add"), this);
    QPushButton *removeButton = new QPushButton(tr("Remove"), this);
    QPushButton *nextButton = new QPushButton(tr(">"), this);
    nav->addWidget(prevButton);
    nav->addWidget(addButton);
    nav->addWidget(removeButton);
    nav->addWidget(nextButton);
    layout->addLayout(nav);

    m_opacitySlider->setRange(0, 100);
    m_saturationSlider->setRange(0, 100);
    layout->addWidget(new QLabel(tr("Opacity"), this));
    layout->addWidget(m_opacitySlider);
    layout->addWidget(new QLabel(tr("Saturation"), this));
    layout->addWidget(m_saturationSlider);

    connect(collapseButton, &QPushButton::clicked, this, [this]() {
        m_collapsed = !m_collapsed;
        m_imageLabel->setVisible(!m_collapsed);
        m_opacitySlider->setVisible(!m_collapsed);
        m_saturationSlider->setVisible(!m_collapsed);
    });
    connect(closeButton, &QPushButton::clicked, this, &QWidget::hide);
    connect(prevButton, &QPushButton::clicked, this, &KisReferenceBoardWindow::previousReference);
    connect(nextButton, &QPushButton::clicked, this, &KisReferenceBoardWindow::nextReference);
    connect(addButton, &QPushButton::clicked, this, &KisReferenceBoardWindow::addReference);
    connect(removeButton, &QPushButton::clicked, this, &KisReferenceBoardWindow::removeReference);
    connect(m_opacitySlider, &QSlider::valueChanged, this, &KisReferenceBoardWindow::setOpacity);
    connect(m_saturationSlider, &QSlider::valueChanged, this, &KisReferenceBoardWindow::setSaturation);
}

void KisReferenceBoardWindow::showBoard()
{
    show();
    raise();
}

void KisReferenceBoardWindow::hideBoard()
{
    hide();
}

void KisReferenceBoardWindow::addReference()
{
    if (!m_viewManager) return;
    KisCanvas2 *canvas = dynamic_cast<KisCanvas2 *>(m_viewManager->canvasBase());
    if (!canvas) return;
    QString filename = QFileDialog::getOpenFileName(this, tr("Select a Reference Image"));
    if (filename.isEmpty()) return;
    KisReferenceImage *ref = KisReferenceImage::fromFile(filename, *canvas->coordinatesConverter(), this);
    if (!ref) return;
    m_references.append(ref);
    m_currentIndex = m_references.size() - 1;
    updateImage();
}

void KisReferenceBoardWindow::removeReference()
{
    if (m_currentIndex < 0 || m_currentIndex >= m_references.size()) return;
    delete m_references.takeAt(m_currentIndex);
    if (m_references.isEmpty()) {
        m_currentIndex = -1;
    } else {
        m_currentIndex = qBound(0, m_currentIndex, m_references.size() - 1);
    }
    updateImage();
}

void KisReferenceBoardWindow::previousReference()
{
    if (m_references.isEmpty()) return;
    m_currentIndex = (m_currentIndex - 1 + m_references.size()) % m_references.size();
    updateImage();
}

void KisReferenceBoardWindow::nextReference()
{
    if (m_references.isEmpty()) return;
    m_currentIndex = (m_currentIndex + 1) % m_references.size();
    updateImage();
}

void KisReferenceBoardWindow::updateImage()
{
    if (m_currentIndex < 0 || m_currentIndex >= m_references.size()) {
        m_imageLabel->clear();
        return;
    }
    KisReferenceImage *ref = m_references[m_currentIndex];
    QImage img = ref->getCachedImage();
    m_imageLabel->setPixmap(QPixmap::fromImage(img));
    m_opacitySlider->setValue(qRound((1.0 - ref->transparency()) * 100.0));
    m_saturationSlider->setValue(qRound(ref->saturation() * 100.0));
}

void KisReferenceBoardWindow::setOpacity(int value)
{
    if (m_currentIndex < 0 || m_currentIndex >= m_references.size()) return;
    m_references[m_currentIndex]->setTransparency(1.0 - value / 100.0);
}

void KisReferenceBoardWindow::setSaturation(int value)
{
    if (m_currentIndex < 0 || m_currentIndex >= m_references.size()) return;
    m_references[m_currentIndex]->setSaturation(value / 100.0);
}