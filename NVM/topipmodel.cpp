#include "topipmodel.h"

TopIpModel::TopIpModel(StatsStore* s, QObject* parent)
    : QAbstractTableModel(parent), store(s)
{
}

int TopIpModel::rowCount(const QModelIndex&) const
{
    return rows.size();
}

int TopIpModel::columnCount(const QModelIndex&) const
{
    return 3;
}

QVariant TopIpModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) return {};
    switch (section) {
    case 0: return "Remote IP";
    case 1: return "Bytes";
    case 2: return "Packets";
    default: return {};
    }
}

QVariant TopIpModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= rows.size()) return {};
    if (role != Qt::DisplayRole) return {};

    const auto& r = rows[index.row()];
    switch (index.column()) {
    case 0: return r.ip;
    case 1: return QString::number(r.bytes);
    case 2: return QString::number(r.packets);
    default: return {};
    }
}

void TopIpModel::refreshTop(int limit)
{
    if (!store) return;

    beginResetModel();
    rows = store->topRemoteIps(limit);
    endResetModel();
}
