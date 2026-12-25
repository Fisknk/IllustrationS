/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_PROPERTIES_SHEET_H
#define KIS_PROPERTIES_SHEET_H

#include <QWidget>

#include <QPointer>
#include <QList>
#include <QMetaObject>

class KisViewManager;
class QDoubleSpinBox;
class QLabel;
class QScrollArea;
class QSlider;
class QVBoxLayout;

/**
 * Host for the active tool's option widgets on Android.
 *
 * It reuses Krita's existing option widgets instead of duplicating their
 * settings model. Quick Size and Opacity sliders are connected to the hosted
 * widgets when they exist.
 */
class KisPropertiesSheet : public QWidget
{
    Q_OBJECT

public:
    explicit KisPropertiesSheet(KisViewManager *viewManager, QWidget *parent = nullptr);

    void setOptionWidgets(const QList<QPointer<QWidget>> &optionWidgetList);
    void clear();

signals:
    void brushPresetBrowserRequested();

private slots:
    void syncSizeFromControl();
    void syncOpacityFromControl();

private:
    void clearConnections();

    KisViewManager *m_viewManager;
    QScrollArea *m_scrollArea;
    QWidget *m_content;
    QVBoxLayout *m_contentLayout;
    QWidget *m_hiderWidget;
    QList<QPointer<QWidget>> m_currentWidgets;
    QList<QPointer<QWidget>> m_auxWidgets;
    QLabel *m_emptyLabel;

    QWidget *m_quickRow;
    QSlider *m_sizeSlider;
    QSlider *m_opacitySlider;
    QDoubleSpinBox *m_sizeControl;
    QDoubleSpinBox *m_opacityControl;
    QList<QMetaObject::Connection> m_connections;
};

#endif // KIS_PROPERTIES_SHEET_H