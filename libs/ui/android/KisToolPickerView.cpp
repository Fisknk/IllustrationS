/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisToolPickerView.h"

#include "KisToolPickerModel.h"
#include "KisViewManager.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QFont>
#include <QIcon>
#include <QLabel>
#include <QLineEdit>
#include <QScrollArea>
#include <QSet>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

KisToolPickerView::KisToolPickerView(KisToolPickerModel *model, KisViewManager *viewManager, QWidget *parent)
    : QWidget(parent)
    , m_model(model)
    , m_viewManager(viewManager)
    , m_searchField(new QLineEdit(this))
    , m_scrollArea(new QScrollArea(this))
    , m_content(new QWidget(this))
    , m_contentLayout(new QVBoxLayout(m_content))
    , m_longPressTimer(new QTimer(this))
{
    m_longPressTimer->setSingleShot(true);
    m_longPressTimer->setInterval(500);
    connect(m_longPressTimer, &QTimer::timeout, this, &KisToolPickerView::handleLongPressTimeout);

    m_searchField->setPlaceholderText(tr("Search tools"));
    m_searchField->setClearButtonEnabled(true);
    connect(m_searchField, &QLineEdit::textChanged, this, &KisToolPickerView::applyFilter);

    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setFrameShape(QFrame::NoFrame);
    m_contentLayout->setContentsMargins(4, 4, 4, 4);
    m_contentLayout->setSpacing(4);
    m_scrollArea->setWidget(m_content);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 4, 4, 4);
    layout->setSpacing(4);
    layout->addWidget(m_searchField);
    layout->addWidget(m_scrollArea, 1);

    if (m_model) {
        connect(m_model, &QAbstractItemModel::modelReset, this, &KisToolPickerView::rebuild);
        connect(m_model, &QAbstractItemModel::rowsInserted, this, &KisToolPickerView::rebuild);
        connect(m_model, &QAbstractItemModel::rowsRemoved, this, &KisToolPickerView::rebuild);
    }

    rebuild();
}

void KisToolPickerView::setActiveToolId(const QString &toolId)
{
    m_activeToolId = toolId;
    for (const Row &row : m_rows) {
        if (row.mainButton) {
            row.mainButton->setChecked(row.toolId == m_activeToolId);
        }
    }
}

void KisToolPickerView::rebuild()
{
    // Clear previous rows.
    QLayoutItem *item = nullptr;
    while ((item = m_contentLayout->takeAt(0)) != nullptr) {
        if (item->widget()) {
            item->widget()->deleteLater();
        }
        delete item;
    }
    m_rows.clear();

    if (!m_model) {
        return;
    }

    // Build grouped entries. The model is flat, so group headers are inserted
    // here while the model remains a plain list of real registry entries.
    QString currentGroup;
    QWidget *currentGroupWidget = nullptr;
    QVBoxLayout *currentGroupLayout = nullptr;

    const int count = m_model->rowCount();
    for (int row = 0; row < count; ++row) {
        const QModelIndex index = m_model->index(row, 0);
        const QString toolId = m_model->data(index, KisToolPickerModel::ToolIdRole).toString();
        const QString toolName = m_model->data(index, KisToolPickerModel::ToolNameRole).toString();
        const QString iconName = m_model->data(index, KisToolPickerModel::IconNameRole).toString();
        const QString group = m_model->data(index, KisToolPickerModel::GroupRole).toString();
        const QString toolTip = m_model->data(index, KisToolPickerModel::ToolTipRole).toString();

        if (group != currentGroup) {
            currentGroup = group;
            currentGroupWidget = new QWidget(m_content);
            QVBoxLayout *groupLayout = new QVBoxLayout(currentGroupWidget);
            groupLayout->setContentsMargins(0, 4, 0, 4);
            groupLayout->setSpacing(2);

            QLabel *header = new QLabel(group, currentGroupWidget);
            QFont font = header->font();
            font.setBold(true);
            header->setFont(font);
            groupLayout->addWidget(header);

            QWidget *entries = new QWidget(currentGroupWidget);
            QVBoxLayout *entriesLayout = new QVBoxLayout(entries);
            entriesLayout->setContentsMargins(0, 0, 0, 0);
            entriesLayout->setSpacing(2);
            groupLayout->addWidget(entries);

            currentGroupLayout = entriesLayout;
            m_contentLayout->addWidget(currentGroupWidget);
        }

        QWidget *rowWidget = new QWidget(m_content);
        QHBoxLayout *rowLayout = new QHBoxLayout(rowWidget);
        rowLayout->setContentsMargins(2, 2, 2, 2);
        rowLayout->setSpacing(4);

        QToolButton *mainButton = new QToolButton(rowWidget);
        // Touch target: at least 40 x 40 px.
        mainButton->setMinimumHeight(44);
        mainButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        mainButton->setIcon(QIcon::fromTheme(iconName));
        mainButton->setText(toolName);
        mainButton->setToolTip(toolTip);
        mainButton->setCheckable(true);
        mainButton->setChecked(toolId == m_activeToolId);

        QToolButton *settingsButton = new QToolButton(rowWidget);
        settingsButton->setMinimumSize(40, 40);
        settingsButton->setText(tr("Settings"));
        settingsButton->setToolButtonStyle(Qt::ToolButtonTextOnly);

        rowLayout->addWidget(mainButton, 1);
        rowLayout->addWidget(settingsButton);

        Row rowEntry;
        rowEntry.container = rowWidget;
        rowEntry.mainButton = mainButton;
        rowEntry.settingsButton = settingsButton;
        rowEntry.toolId = toolId;
        rowEntry.toolName = toolName;
        rowEntry.group = group;
        m_rows.append(rowEntry);

        // Press-and-hold: do not activate on press. The timer decides.
        connect(mainButton, &QToolButton::pressed, this, [this, toolId]() {
            m_pressedToolId = toolId;
            m_longPressTriggered = false;
            m_longPressTimer->start();
        });
        connect(mainButton, &QToolButton::released, this, [this, toolId]() {
            m_longPressTimer->stop();
            if (!m_longPressTriggered && m_pressedToolId == toolId) {
                emit toolActivated(toolId);
                hide();
            }
            m_pressedToolId.clear();
            m_longPressTriggered = false;
        });

        connect(settingsButton, &QToolButton::clicked, this, [this, toolId]() {
            emit toolSettingsRequested(toolId);
        });

        if (currentGroupLayout) {
            currentGroupLayout->addWidget(rowWidget);
        }
    }

    m_contentLayout->addStretch(1);
    applyFilter();
}

void KisToolPickerView::applyFilter()
{
    const QString filter = m_searchField->text().trimmed().toLower();

    // Track which groups have at least one visible row.
    QSet<QString> visibleGroups;

    for (const Row &row : m_rows) {
        const bool visible = filter.isEmpty() || row.toolName.toLower().contains(filter);
        if (row.container) {
            row.container->setVisible(visible);
        }
        if (visible) {
            visibleGroups.insert(row.group);
        }
    }

    // Hide group containers with no visible rows.
    for (int i = 0; i < m_contentLayout->count(); ++i) {
        QLayoutItem *item = m_contentLayout->itemAt(i);
        if (!item || !item->widget()) {
            continue;
        }
        QWidget *groupWidget = item->widget();
        // The header label is the first child; group name is its text.
        QLabel *header = groupWidget->findChild<QLabel *>();
        const QString groupName = header ? header->text() : QString();
        groupWidget->setVisible(visibleGroups.contains(groupName) || filter.isEmpty());
    }
}

void KisToolPickerView::handleLongPressTimeout()
{
    if (m_pressedToolId.isEmpty() || !isVisible()) {
        return;
    }
    m_longPressTriggered = true;
    emit toolSettingsRequested(m_pressedToolId);
}