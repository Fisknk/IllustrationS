/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_TOOL_PICKER_VIEW_H
#define KIS_TOOL_PICKER_VIEW_H

#include <QWidget>
#include <QList>
#include <QString>

class KisToolPickerModel;
class KisViewManager;
class QLineEdit;
class QScrollArea;
class QTimer;
class QToolButton;
class QVBoxLayout;

/**
 * Grouped, searchable Tool Picker for Portrait mode.
 *
 * Tap activates a tool and closes the picker. Press-and-hold or the visible
 * Settings button requests settings for the exact held entry.
 */
class KisToolPickerView : public QWidget
{
    Q_OBJECT

public:
    explicit KisToolPickerView(KisToolPickerModel *model, KisViewManager *viewManager = nullptr, QWidget *parent = nullptr);

    void setActiveToolId(const QString &toolId);

signals:
    void toolActivated(const QString &toolId);
    void toolSettingsRequested(const QString &toolId);

private slots:
    void rebuild();
    void applyFilter();
    void handleLongPressTimeout();

private:
    struct Row {
        QWidget *container = nullptr;
        QToolButton *mainButton = nullptr;
        QToolButton *settingsButton = nullptr;
        QString toolId;
        QString toolName;
        QString group;
    };

    KisToolPickerModel *m_model;
    KisViewManager *m_viewManager;
    QLineEdit *m_searchField;
    QScrollArea *m_scrollArea;
    QWidget *m_content;
    QVBoxLayout *m_contentLayout;
    QString m_activeToolId;
    QList<Row> m_rows;
    QString m_pressedToolId;
    bool m_longPressTriggered = false;
    QTimer *m_longPressTimer;
};

#endif // KIS_TOOL_PICKER_VIEW_H