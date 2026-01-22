#pragma once

#include <QString>
#include <QHash>
#include <QReadWriteLock>
#include <QVector>

struct Snapshot
{
    quint64 packets = 0;
    quint64 bytes_total = 0;
    quint64 bytes_in = 0;
    quint64 bytes_out = 0;

    quint64 p_tcp = 0;
    quint64 p_udp = 0;
    quint64 p_icmp = 0;
    quint64 p_other = 0;
};

struct TopIpEntry
{
    QString ip;
    quint64 bytes = 0;
    quint64 packets = 0;
};

class StatsStore
{
public:
    void reset();

    void addPacket(bool inbound, int protoClass, quint32 wireLen, const QString& remoteIp);

    Snapshot snapshot() const;

    QVector<TopIpEntry> topRemoteIps(int limit) const;

private:
    mutable QReadWriteLock lock;

    Snapshot snap;

    struct IpAgg { quint64 bytes = 0; quint64 packets = 0; };
    QHash<QString, IpAgg> remote;
};
