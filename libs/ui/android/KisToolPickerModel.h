/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_TOOL_PICKER_MODEL_H
#define KIS_TOOL_PICKER_MODEL_H

#include <QAbstractListModel>

class KisViewManager;
class KoToolManager;

/**
 * Runtime model for the phone Tool Picker.
 *
 * The model is filled from Krita's real tool registry through the view
 * manager's tool manager. It never contains a hand-written tool list.
 */
class KisToolPickerModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Role {
        ToolIdRole = Qt::UserRole + 1,
        ToolNameRole,
        IconNameRole,
        GroupRole,
        ToolTipRole
    };

    explicit KisToolPickerModel(KisViewManager *viewManager, QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void refresh();

private slots:
    void slotToolAdded();

private:
    struct Entry {
        QString toolId;
        QString toolName;
        QString iconName;
        QString toolTip;
        QString group;
    };

    static QString groupForSection(const QString &section);

    KisViewManager *m_viewManager;
    KoToolManager *m_toolManager;
    QList<Entry> m_entries;
};

#endif // KIS_TOOL_PICKER_MODEL_H