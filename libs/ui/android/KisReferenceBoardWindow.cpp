/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisReferenceBoardWindow.h"

#include "KisViewManager.h"

#include <KisReferenceImage.h>
#include <KisDocument.h>
#include <kis_canvas2.h>
#include <kis_config.h>

#include <KoColor.h>

#include <QCheckBox>
#include <QComboBox>
#include <QFileDialog>
#include <QFrame>
#include <QHBoxLayout>
#include <QImage>
#include <QLabel>
#include <QMouseEvent>
#include <QShowEvent>
#include <QTabletEvent>
#include <QTouchEvent>
#include <QHideEvent>
#include <QPushButton>
#include <QShowEvent>
#include <QHideEvent>
#include <QSlider>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

KisReferenceBoardWindow::KisReferenceBoardWindow(KisViewManager *viewManager, QWidget *parent)
    : QWidget(parent)
    , m_viewManager(viewManager)
    , m_currentIndex(-1)
    , m_collapsed(false)
    , m_mode(0)
    , m_titleBar(new QFrame(this))
    , m_imageLabel(new QLabel(this))
    , m_thumbnailStrip(new QWidget(this))
    , m_thumbnailLayout(new QHBoxLayout(m_thumbnailStrip))
    , m_opacitySlider(new QSlider(Qt::Horizontal, this))
    , m_saturationSlider(new QSlider(Qt::Horizontal, this))
    , m_modeCombo(new QComboBox(this))
    , m_loupe(new QLabel(this))
    , m_dragging(false)
    , m_resizing(false)
    , m_longPressActive(false)
{
    setWindowTitle(tr("Reference Board"));
    setAttribute(Qt::WA_DeleteOnClose, false);

    m_titleBar->setFrameShape(QFrame::StyledPanel);
    QHBoxLayout *titleLayout = new QHBoxLayout(m_titleBar);
    titleLayout->setContentsMargins(4, 2, 4, 2);
    titleLayout->addWidget(new QLabel(tr("Reference Board"), m_titleBar));
    titleLayout->addStretch();
    QPushButton *collapseButton = new QPushButton(tr("_"), m_titleBar);
    QPushButton *hideButton = new QPushButton(tr("Hide"), m_titleBar);
    titleLayout->addWidget(collapseButton);
    titleLayout->addWidget(hideButton);

    m_imageLabel->setMinimumSize(120, 120);
    m_imageLabel->setScaledContents(true);
    m_imageLabel->setAlignment(Qt::AlignCenter);

    m_thumbnailStrip->setMinimumHeight(48);

    m_opacitySlider->setRange(0, 100);
    m_saturationSlider->setRange(0, 100);

    m_modeCombo->addItem(tr("Reference Mode"));
    m_modeCombo->addItem(tr("Canvas Overview"));

    m_lockCheckBox = new QCheckBox(tr("Interaction Lock"), this);
    m_placeOnCanvasButton = new QPushButton(tr("Place on Canvas"), this);

    m_loupe->setFixedSize(96, 96);
    m_loupe->setScaledContents(true);
    m_loupe->setStyleSheet("border: 2px solid white; border-radius: 48px;");
    m_loupe->hide();

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 4, 4, 4);
    layout->setSpacing(4);
    layout->addWidget(m_titleBar);
    layout->addWidget(m_imageLabel, 1);
    layout->addWidget(m_thumbnailStrip);
    layout->addWidget(m_modeCombo);
    layout->addWidget(m_lockCheckBox);
    layout->addWidget(m_placeOnCanvasButton);
    layout->addWidget(new QLabel(tr("Opacity"), this));
    layout->addWidget(m_opacitySlider);
    layout->addWidget(new QLabel(tr("Saturation"), this));
    layout->addWidget(m_saturationSlider);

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

    connect(collapseButton, &QPushButton::clicked, this, &KisReferenceBoardWindow::toggleCollapse);
    connect(hideButton, &QPushButton::clicked, this, &KisReferenceBoardWindow::hideBoard);
    connect(prevButton, &QPushButton::clicked, this, &KisReferenceBoardWindow::previousReference);
    connect(nextButton, &QPushButton::clicked, this, &KisReferenceBoardWindow::nextReference);
    connect(addButton, &QPushButton::clicked, this, &KisReferenceBoardWindow::addReference);
    connect(removeButton, &QPushButton::clicked, this, &KisReferenceBoardWindow::removeReference);
    connect(m_opacitySlider, &QSlider::valueChanged, this, &KisReferenceBoardWindow::setOpacity);
    connect(m_saturationSlider, &QSlider::valueChanged, this, &KisReferenceBoardWindow::setSaturation);
    connect(m_modeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int index) {
        m_mode = index;
        updateImage();
        saveState();
    });
    connect(m_lockCheckBox, &QCheckBox::toggled, this, [this](bool locked) {
        // Lock only affects overlay placement; board interaction remains.
        Q_UNUSED(locked);
    });
    connect(m_placeOnCanvasButton, &QPushButton::clicked, this, [this]() {
        if (m_currentIndex < 0 || m_currentIndex >= m_references.size()) return;
        if (!m_viewManager) return;
        KisCanvas2 *canvas = dynamic_cast<KisCanvas2 *>(m_viewManager->canvasBase());
        if (!canvas || !canvas->imageView()) return;
        KisDocument *doc = static_cast<KisDocument *>(canvas->imageView()->document());
        if (!doc || !doc->referenceImagesLayer()) return;
        KisReferenceImage *ref = m_references[m_currentIndex];
        if (m_lockCheckBox->isChecked()) {
            ref->setSelectable(false);
        } else {
            ref->setSelectable(true);
        }
        doc->referenceImagesLayer()->addReferenceImages(doc, {ref});
    });

    m_longPressTimer = new QTimer(this);
    m_longPressTimer->setSingleShot(true);
    m_longPressTimer->setInterval(450);
    connect(m_longPressTimer, &QTimer::timeout, this, &KisReferenceBoardWindow::longPressTimeout);

    restoreState();
}

void KisReferenceBoardWindow::showBoard()
{
    restoreState();
    show();
    raise();
    clampToParent();
}

void KisReferenceBoardWindow::hideBoard()
{
    saveState();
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
    rebuildThumbnails();
    updateImage();
    saveState();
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
    rebuildThumbnails();
    updateImage();
    saveState();
}

void KisReferenceBoardWindow::previousReference()
{
    if (m_references.isEmpty()) return;
    m_currentIndex = (m_currentIndex - 1 + m_references.size()) % m_references.size();
    updateImage();
    rebuildThumbnails();
}

void KisReferenceBoardWindow::nextReference()
{
    if (m_references.isEmpty()) return;
    m_currentIndex = (m_currentIndex + 1) % m_references.size();
    updateImage();
    rebuildThumbnails();
}

void KisReferenceBoardWindow::updateImage()
{
    if (m_mode == 1) {
        // Canvas Overview
        if (m_viewManager && m_viewManager->canvasBase()) {
            KisCanvas2 *canvas = dynamic_cast<KisCanvas2 *>(m_viewManager->canvasBase());
            if (canvas && canvas->image()) {
                QImage img = canvas->image()->convertToQImage(m_imageLabel->size(), nullptr);
                m_imageLabel->setPixmap(QPixmap::fromImage(img));
            }
        }
        m_opacitySlider->setEnabled(false);
        m_saturationSlider->setEnabled(false);
        return;
    }

    m_opacitySlider->setEnabled(true);
    m_saturationSlider->setEnabled(true);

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
    if (m_mode != 0) return;
    if (m_currentIndex < 0 || m_currentIndex >= m_references.size()) return;
    m_references[m_currentIndex]->setTransparency(1.0 - value / 100.0);
}

void KisReferenceBoardWindow::setSaturation(int value)
{
    if (m_mode != 0) return;
    if (m_currentIndex < 0 || m_currentIndex >= m_references.size()) return;
    m_references[m_currentIndex]->setSaturation(value / 100.0);
}

void KisReferenceBoardWindow::toggleCollapse()
{
    m_collapsed = !m_collapsed;
    m_imageLabel->setVisible(!m_collapsed);
    m_thumbnailStrip->setVisible(!m_collapsed);
    m_modeCombo->setVisible(!m_collapsed);
    m_opacitySlider->setVisible(!m_collapsed);
    m_saturationSlider->setVisible(!m_collapsed);
    saveState();
}

void KisReferenceBoardWindow::rebuildThumbnails()
{
    QLayoutItem *item;
    while ((item = m_thumbnailLayout->takeAt(0))) {
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }
    for (int i = 0; i < m_references.size(); ++i) {
        QLabel *thumb = new QLabel(m_thumbnailStrip);
        thumb->setFixedSize(40, 40);
        thumb->setScaledContents(true);
        thumb->setPixmap(QPixmap::fromImage(m_references[i]->getCachedImage()));
        thumb->setStyleSheet(i == m_currentIndex ? "border:2px solid blue;" : "border:1px solid gray;");
        int index = i;
        thumb->installEventFilter(this);
        thumb->setProperty("index", index);
        m_thumbnailLayout->addWidget(thumb);
    }
}

bool KisReferenceBoardWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        QWidget *w = qobject_cast<QWidget *>(watched);
        if (w && w->property("index").isValid()) {
            m_currentIndex = w->property("index").toInt();
            updateImage();
            rebuildThumbnails();
            return true;
        }
    }
    return QWidget::eventFilter(watched, event);
}

bool KisReferenceBoardWindow::event(QEvent *event)
{
    if (event->type() == QEvent::TouchBegin) {
        QTouchEvent *te = static_cast<QTouchEvent *>(event);
        if (!te->touchPoints().isEmpty()) {
            QMouseEvent me(QEvent::MouseButtonPress, te->touchPoints().first().pos(), Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
            mousePressEvent(&me);
            return true;
        }
    } else if (event->type() == QEvent::TouchUpdate) {
        QTouchEvent *te = static_cast<QTouchEvent *>(event);
        if (!te->touchPoints().isEmpty()) {
            QMouseEvent me(QEvent::MouseMove, te->touchPoints().first().pos(), Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
            mouseMoveEvent(&me);
            return true;
        }
    } else if (event->type() == QEvent::TouchEnd) {
        QTouchEvent *te = static_cast<QTouchEvent *>(event);
        if (!te->touchPoints().isEmpty()) {
            QMouseEvent me(QEvent::MouseButtonRelease, te->touchPoints().first().pos(), Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
            mouseReleaseEvent(&me);
            return true;
        }
    } else if (event->type() == QEvent::TabletPress) {
        QTabletEvent *te = static_cast<QTabletEvent *>(event);
        QMouseEvent me(QEvent::MouseButtonPress, te->pos(), Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
        mousePressEvent(&me);
        return true;
    } else if (event->type() == QEvent::TabletMove) {
        QTabletEvent *te = static_cast<QTabletEvent *>(event);
        QMouseEvent me(QEvent::MouseMove, te->pos(), Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
        mouseMoveEvent(&me);
        return true;
    } else if (event->type() == QEvent::TabletRelease) {
        QTabletEvent *te = static_cast<QTabletEvent *>(event);
        QMouseEvent me(QEvent::MouseButtonRelease, te->pos(), Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
        mouseReleaseEvent(&me);
        return true;
    }
    return QWidget::event(event);
}

void KisReferenceBoardWindow::mousePressEvent(QMouseEvent *event)
{
    if (m_titleBar->geometry().contains(event->pos())) {
        m_dragging = true;
        m_dragOffset = event->pos();
        event->accept();
        return;
    }
    QRect resizeHandle(width() - 20, height() - 20, 20, 20);
    if (resizeHandle.contains(event->pos())) {
        m_resizing = true;
        m_resizeStart = event->globalPos();
        m_resizeStartSize = size();
        event->accept();
        return;
    }

    // Long press for eyedropper
    m_longPressPos = event->pos();
    m_longPressTimer->start();
    m_longPressActive = false;

    QWidget::mousePressEvent(event);
}

void KisReferenceBoardWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging) {
        move(pos() + event->pos() - m_dragOffset);
        clampToParent();
        event->accept();
        return;
    }
    if (m_resizing) {
        QPoint delta = event->globalPos() - m_resizeStart;
        resize(qMax(160, m_resizeStartSize.width() + delta.x()),
               qMax(120, m_resizeStartSize.height() + delta.y()));
        clampToParent();
        event->accept();
        return;
    }
    if (m_longPressActive) {
        handleTouchMove(event);
    }
    QWidget::mouseMoveEvent(event);
}

void KisReferenceBoardWindow::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_dragging || m_resizing) {
        m_dragging = false;
        m_resizing = false;
        saveState();
        event->accept();
        return;
    }
    m_longPressTimer->stop();
    if (m_longPressActive) {
        handleTouchRelease();
    }
    QWidget::mouseReleaseEvent(event);
}

void KisReferenceBoardWindow::longPressTimeout()
{
    m_longPressActive = true;
    sampleAt(m_longPressPos);
}

void KisReferenceBoardWindow::handleTouchMove(QMouseEvent *event)
{
    if (!m_longPressActive) return;
    sampleAt(event->pos());
}

void KisReferenceBoardWindow::handleTouchRelease()
{
    m_longPressActive = false;
    hideLoupe();
}

void KisReferenceBoardWindow::sampleAt(const QPoint &pos)
{
    if (m_mode == 0) {
        // Reference Mode: sample reference image's own pixels.
        if (m_currentIndex < 0 || m_currentIndex >= m_references.size()) return;
        KisReferenceImage *ref = m_references[m_currentIndex];
        QImage img = ref->getCachedImage();
        if (img.isNull()) return;
        // Map label pos to image pixel.
        QSize labelSize = m_imageLabel->size();
        int x = pos.x() * img.width() / qMax(1, labelSize.width());
        int y = pos.y() * img.height() / qMax(1, labelSize.height());
        x = qBound(0, x, img.width() - 1);
        y = qBound(0, y, img.height() - 1);
        QColor pixel = img.pixelColor(x, y);
        KoColor color = KoColor(pixel);
        if (m_viewManager && m_viewManager->canvasResourceProvider()) {
            m_viewManager->canvasResourceProvider()->setFGColor(color);
        }
        showLoupe(pos, color);
    } else {
        // Canvas Overview: sample composited canvas at matching point.
        if (!m_viewManager || !m_viewManager->canvasBase()) return;
        KisCanvas2 *canvas = dynamic_cast<KisCanvas2 *>(m_viewManager->canvasBase());
        if (!canvas || !canvas->image()) return;
        QImage img = canvas->image()->convertToQImage(m_imageLabel->size(), nullptr);
        int x = pos.x() * img.width() / qMax(1, m_imageLabel->width());
        int y = pos.y() * img.height() / qMax(1, m_imageLabel->height());
        x = qBound(0, x, img.width() - 1);
        y = qBound(0, y, img.height() - 1);
        QColor pixel = img.pixelColor(x, y);
        KoColor color = KoColor(pixel);
        if (m_viewManager && m_viewManager->canvasResourceProvider()) {
            m_viewManager->canvasResourceProvider()->setFGColor(color);
        }
        showLoupe(pos, color);
    }
}

void KisReferenceBoardWindow::showLoupe(const QPoint &pos, const KoColor &color)
{
    m_loupe->move(pos + QPoint(12, 12));
    m_loupe->setStyleSheet(QString("background-color: %1; border: 2px solid white; border-radius: 48px;").arg(color.toQColor().name()));
    m_loupe->show();
    m_loupe->raise();
}

void KisReferenceBoardWindow::hideLoupe()
{
    m_loupe->hide();
}

void KisReferenceBoardWindow::clampToParent()
{
    if (!parentWidget()) return;
    QRect parentRect = parentWidget()->rect();
    QPoint p = pos();
    p.setX(qBound(0, p.x(), qMax(0, parentRect.width() - width())));
    p.setY(qBound(0, p.y(), qMax(0, parentRect.height() - height())));
    move(p);
}

void KisReferenceBoardWindow::restoreState()
{
    KisConfig cfg(true);
    int x = cfg.readEntry<int>("referenceBoardX", 40);
    int y = cfg.readEntry<int>("referenceBoardY", 40);
    int w = cfg.readEntry<int>("referenceBoardW", 320);
    int h = cfg.readEntry<int>("referenceBoardH", 320);
    m_collapsed = cfg.readEntry<bool>("referenceBoardCollapsed", false);
    m_mode = cfg.readEntry<int>("referenceBoardMode", 0);
    resize(w, h);
    move(x, y);
    m_modeCombo->setCurrentIndex(m_mode);
    m_imageLabel->setVisible(!m_collapsed);
    m_thumbnailStrip->setVisible(!m_collapsed);
    m_modeCombo->setVisible(!m_collapsed);
    m_opacitySlider->setVisible(!m_collapsed);
    m_saturationSlider->setVisible(!m_collapsed);
}

void KisReferenceBoardWindow::saveState()
{
    KisConfig cfg(true);
    cfg.writeEntry("referenceBoardX", x());
    cfg.writeEntry("referenceBoardY", y());
    cfg.writeEntry("referenceBoardW", width());
    cfg.writeEntry("referenceBoardH", height());
    cfg.writeEntry("referenceBoardCollapsed", m_collapsed);
    cfg.writeEntry("referenceBoardMode", m_mode);
}

void KisReferenceBoardWindow::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    restoreState();
    clampToParent();
    updateImage();
    rebuildThumbnails();
}

void KisReferenceBoardWindow::hideEvent(QHideEvent *event)
{
    saveState();
    QWidget::hideEvent(event);
}