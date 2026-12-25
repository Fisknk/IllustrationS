/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisPropertiesSheet.h"

#include "KisViewManager.h"

#include <QDoubleSpinBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QMetaObject>
#include <QPushButton>
#include <QScrollArea>
#include <QSlider>
#include <QVBoxLayout>

KisPropertiesSheet::KisPropertiesSheet(KisViewManager *viewManager, QWidget *parent)
    : QWidget(parent)
    , m_viewManager(viewManager)
    , m_scrollArea(new QScrollArea(this))
    , m_content(new QWidget(this))
    , m_contentLayout(new QVBoxLayout(m_content))
    , m_hiderWidget(new QWidget(this))
    , m_emptyLabel(new QLabel(tr("No options for this tool."), this))
    , m_quickRow(new QWidget(this))
    , m_sizeSlider(new QSlider(Qt::Horizontal, this))
    , m_opacitySlider(new QSlider(Qt::Horizontal, this))
    , m_sizeControl(nullptr)
    , m_opacityControl(nullptr)
{
    m_hiderWidget->hide();
    m_contentLayout->setContentsMargins(4, 4, 4, 4);
    m_contentLayout->setSpacing(4);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_scrollArea->setFrameShape(QFrame::NoFrame);
    m_scrollArea->setWidget(m_content);

    m_sizeSlider->setRange(0, 1000);
    m_opacitySlider->setRange(0, 1000);
    m_sizeSlider->setMinimumWidth(80);
    m_opacitySlider->setMinimumWidth(80);

    QHBoxLayout *quickLayout = new QHBoxLayout(m_quickRow);
    quickLayout->setContentsMargins(4, 2, 4, 2);
    quickLayout->setSpacing(4);
    quickLayout->addWidget(new QLabel(tr("Size"), m_quickRow));
    quickLayout->addWidget(m_sizeSlider);
    quickLayout->addWidget(new QLabel(tr("Opacity"), m_quickRow));
    quickLayout->addWidget(m_opacitySlider);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(m_quickRow);
    layout->addWidget(m_scrollArea, 1);
    layout->addWidget(m_emptyLabel);

    QPushButton *brushPresetsButton = new QPushButton(tr("Brush presets"), this);
    connect(brushPresetsButton, &QPushButton::clicked, this, &KisPropertiesSheet::brushPresetBrowserRequested);
    layout->addWidget(brushPresetsButton);

    m_quickRow->hide();
    m_emptyLabel->hide();
}

void KisPropertiesSheet::clear()
{
    setOptionWidgets(QList<QPointer<QWidget>>());
}

void KisPropertiesSheet::setOptionWidgets(const QList<QPointer<QWidget>> &optionWidgetList)
{
    clearConnections();

    // Move the previous widgets out of the sheet without deleting them.
    for (const QPointer<QWidget> &widget : m_currentWidgets) {
        if (widget) {
            widget->setParent(m_hiderWidget);
            widget->hide();
        }
    }
    qDeleteAll(m_auxWidgets);
    m_auxWidgets.clear();
    m_currentWidgets.clear();
    m_sizeControl = nullptr;
    m_opacityControl = nullptr;

    if (optionWidgetList.isEmpty()) {
        m_quickRow->hide();
        m_scrollArea->hide();
        m_emptyLabel->show();
        return;
    }

    m_emptyLabel->hide();
    m_scrollArea->show();

    for (const QPointer<QWidget> &widgetPtr : optionWidgetList) {
        QWidget *widget = widgetPtr.data();
        if (!widget) {
            continue;
        }

        widget->setParent(m_content);
        widget->show();

        if (!widget->windowTitle().isEmpty()) {
            QLabel *label = new QLabel(widget->windowTitle(), m_content);
            m_contentLayout->addWidget(label);
            m_auxWidgets.append(label);
        }
        m_contentLayout->addWidget(widget);
        m_currentWidgets.append(widget);

        if (widget != optionWidgetList.last()) {
            QFrame *separator = new QFrame(m_content);
            separator->setFrameStyle(QFrame::HLine | QFrame::Sunken);
            m_contentLayout->addWidget(separator);
            m_auxWidgets.append(separator);
        }

        if (widget->objectName() == QStringLiteral("KisBrushSizeOption")) {
            m_sizeControl = widget->findChild<QDoubleSpinBox *>(QStringLiteral("diameter"));
        }
        if (widget->objectName() == QStringLiteral("KisCurveOptionWidget")) {
            const QString title = widget->windowTitle().toLower();
            if (title.contains(QStringLiteral("opacity")) || title.contains(QStringLiteral("flow"))) {
                m_opacityControl = widget->findChild<QDoubleSpinBox *>(QStringLiteral("strengthSlider"));
            } else if (!m_opacityControl) {
                m_opacityControl = widget->findChild<QDoubleSpinBox *>(QStringLiteral("strengthSlider"));
            }
        }
    }

    m_contentLayout->addStretch(1);

    const bool hasQuickControls = m_sizeControl || m_opacityControl;
    m_quickRow->setVisible(hasQuickControls);

    if (m_sizeControl) {
        syncSizeFromControl();
        m_connections << connect(m_sizeSlider, &QSlider::valueChanged, this, [this](int value) {
            if (!m_sizeControl) {
                return;
            }
            const double minimum = m_sizeControl->minimum();
            const double maximum = m_sizeControl->maximum();
            const double newValue = minimum + (maximum - minimum) * value / 1000.0;
            m_sizeControl->blockSignals(true);
            m_sizeControl->setValue(newValue);
            m_sizeControl->blockSignals(false);
        });
        m_connections << connect(m_sizeControl, SIGNAL(valueChanged(double)), this, SLOT(syncSizeFromControl()));
    } else {
        m_sizeSlider->setEnabled(false);
    }

    if (m_opacityControl) {
        syncOpacityFromControl();
        m_connections << connect(m_opacitySlider, &QSlider::valueChanged, this, [this](int value) {
            if (!m_opacityControl) {
                return;
            }
            const double minimum = m_opacityControl->minimum();
            const double maximum = m_opacityControl->maximum();
            const double newValue = minimum + (maximum - minimum) * value / 1000.0;
            m_opacityControl->blockSignals(true);
            m_opacityControl->setValue(newValue);
            m_opacityControl->blockSignals(false);
        });
        m_connections << connect(m_opacityControl, SIGNAL(valueChanged(double)), this, SLOT(syncOpacityFromControl()));
    } else {
        m_opacitySlider->setEnabled(false);
    }
}

void KisPropertiesSheet::clearConnections()
{
    for (const QMetaObject::Connection &connection : m_connections) {
        QObject::disconnect(connection);
    }
    m_connections.clear();
}

void KisPropertiesSheet::syncSizeFromControl()
{
    if (!m_sizeControl) {
        return;
    }
    const double minimum = m_sizeControl->minimum();
    const double maximum = m_sizeControl->maximum();
    const double value = m_sizeControl->value();
    int sliderValue = 0;
    if (maximum > minimum) {
        sliderValue = qRound((value - minimum) / (maximum - minimum) * 1000.0);
    }
    m_sizeSlider->blockSignals(true);
    m_sizeSlider->setValue(sliderValue);
    m_sizeSlider->blockSignals(false);
}

void KisPropertiesSheet::syncOpacityFromControl()
{
    if (!m_opacityControl) {
        return;
    }
    const double minimum = m_opacityControl->minimum();
    const double maximum = m_opacityControl->maximum();
    const double value = m_opacityControl->value();
    int sliderValue = 0;
    if (maximum > minimum) {
        sliderValue = qRound((value - minimum) / (maximum - minimum) * 1000.0);
    }
    m_opacitySlider->blockSignals(true);
    m_opacitySlider->setValue(sliderValue);
    m_opacitySlider->blockSignals(false);
}