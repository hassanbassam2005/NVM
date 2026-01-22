#pragma once

#include <QAbstractTableModel>
#include "statsstore.h"

class TopIpModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit TopIpModel(StatsStore* s, QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    void refreshTop(int limit);

private:
    StatsStore* store = nullptr;
    QVector<TopIpEntry> rows;
};
