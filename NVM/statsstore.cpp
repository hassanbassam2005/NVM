#include "statsstore.h"
#include <algorithm>

void StatsStore::reset()
{
    QWriteLocker g(&lock);
    snap = Snapshot{};
    remote.clear();
}

void StatsStore::addPacket(bool inbound, int protoClass, quint32 wireLen, const QString& remoteIp)
{
    QWriteLocker g(&lock);

    snap.packets++;
    snap.bytes_total += wireLen;
    if (inbound) snap.bytes_in += wireLen;
    else snap.bytes_out += wireLen;

    switch (protoClass) {
    case 1: snap.p_tcp++; break;
    case 2: snap.p_udp++; break;
    case 3: snap.p_icmp++; break;
    default: snap.p_other++; break;
    }

    if (!remoteIp.isEmpty()) {
        auto &agg = remote[remoteIp];
        agg.bytes += wireLen;
        agg.packets++;
    }
}

Snapshot StatsStore::snapshot() const
{
    QReadLocker g(&lock);
    return snap;
}

QVector<TopIpEntry> StatsStore::topRemoteIps(int limit) const
{
    QReadLocker g(&lock);

    QVector<TopIpEntry> out;
    out.reserve(remote.size());

    for (auto it = remote.constBegin(); it != remote.constEnd(); ++it) {
        TopIpEntry e;
        e.ip = it.key();
        e.bytes = it.value().bytes;
        e.packets = it.value().packets;
        out.push_back(e);
    }

    std::sort(out.begin(), out.end(), [](const TopIpEntry& a, const TopIpEntry& b){
        return a.bytes > b.bytes;
    });

    if (limit > 0 && out.size() > limit)
        out.resize(limit);

    return out;
}
