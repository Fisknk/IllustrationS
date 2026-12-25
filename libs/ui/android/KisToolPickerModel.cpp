/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisToolPickerModel.h"

#include "KisViewManager.h"

#include <KoToolManager.h>

#include <QIcon>

KisToolPickerModel::KisToolPickerModel(KisViewManager *viewManager, QObject *parent)
    : QAbstractListModel(parent)
    , m_viewManager(viewManager)
    , m_toolManager(viewManager ? viewManager->toolManager() : nullptr)
{
    if (m_toolManager) {
        connect(m_toolManager, SIGNAL(addedTool(KoToolAction*,KoCanvasController*)),
                this, SLOT(slotToolAdded()));
    }
    refresh();
}

int KisToolPickerModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return m_entries.count();
}

QVariant KisToolPickerModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_entries.count()) {
        return QVariant();
    }

    const Entry &entry = m_entries.at(index.row());

    switch (role) {
    case ToolIdRole:
        return entry.toolId;
    case ToolNameRole:
        return entry.toolName;
    case IconNameRole:
        return entry.iconName;
    case GroupRole:
        return entry.group;
    case ToolTipRole:
        return entry.toolTip;
    case Qt::DisplayRole:
        return entry.toolName;
    case Qt::DecorationRole:
        return QIcon::fromTheme(entry.iconName);
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> KisToolPickerModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[ToolIdRole] = "toolId";
    roles[ToolNameRole] = "toolName";
    roles[IconNameRole] = "iconName";
    roles[GroupRole] = "group";
    roles[ToolTipRole] = "toolTip";
    return roles;
}

void KisToolPickerModel::refresh()
{
    beginResetModel();
    m_entries.clear();

    if (m_toolManager) {
        const QList<KoToolAction *> actions = m_toolManager->toolActionList();
        for (KoToolAction *action : actions) {
            if (!action) {
                continue;
            }

            Entry entry;
            entry.toolId = action->id();
            entry.toolName = action->toolName();
            entry.iconName = action->iconName();
            entry.toolTip = action->toolTip();
            entry.group = groupForSection(action->section());

            // Only registry entries are added. Optional tools that are not
            // compiled in never appear because the registry does not contain them.
            m_entries.append(entry);
        }
    }

    endResetModel();
}

void KisToolPickerModel::slotToolAdded()
{
    refresh();
}

QString KisToolPickerModel::groupForSection(const QString &section)
{
    if (section.contains(QStringLiteral("Select"))) {
        return QStringLiteral("Selection");
    }
    if (section.contains(QStringLiteral("Shape"))) {
        return QStringLiteral("Paint and stroke");
    }
    if (section.contains(QStringLiteral("Transform"))) {
        return QStringLiteral("Edit and transform");
    }
    if (section.contains(QStringLiteral("Fill"))) {
        return QStringLiteral("Fill and color");
    }
    if (section.contains(QStringLiteral("View"))) {
        return QStringLiteral("Canvas aids");
    }
    if (section.contains(QStringLiteral("Navigation"))) {
        return QStringLiteral("Navigation");
    }
    if (section.contains(QStringLiteral("main"))) {
        return QStringLiteral("Vector and general");
    }
    return QStringLiteral("Other tools");
}