#include "packetdecoder.h"

#include <QtNetwork/QHostAddress>
#include <cstring>

static inline std::uint16_t rd16(const std::uint8_t* p)
{
    return (std::uint16_t(p[0]) << 8) | std::uint16_t(p[1]);
}

QString PacketDecoder::ipv4ToString(const std::uint8_t* p)
{
    const quint32 v = (quint32(p[0]) << 24) | (quint32(p[1]) << 16) | (quint32(p[2]) << 8) | quint32(p[3]);
    return QHostAddress(v).toString();
}

QString PacketDecoder::ipv6ToString(const std::uint8_t* p)
{
    Q_IPV6ADDR a{};
    std::memcpy(a.c, p, 16);
    return QHostAddress(a).toString();
}

PacketInfo PacketDecoder::decode(const std::uint8_t* data, std::uint32_t capLen, std::uint32_t wireLen)
{
    PacketInfo out;
    out.wireLen = wireLen;

    if (!data || capLen < 14) return out;

    const std::uint16_t ethType = rd16(data + 12);

    if (ethType == 0x0800) {
        if (capLen < 14 + 20) return out;
        const std::uint8_t* ip = data + 14;

        const std::uint8_t verIhl = ip[0];
        const std::uint8_t ver = verIhl >> 4;
        const std::uint8_t ihl = (verIhl & 0x0F) * 4;

        if (ver != 4 || ihl < 20) return out;
        if (capLen < 14u + ihl) return out;

        const std::uint8_t proto = ip[9];
        const std::uint8_t* src = ip + 12;
        const std::uint8_t* dst = ip + 16;

        const QString srcIp = ipv4ToString(src);
        const QString dstIp = ipv4ToString(dst);

        auto isLocalV4 = [](const std::uint8_t* a) -> bool {
            if (a[0] == 10) return true;
            if (a[0] == 192 && a[1] == 168) return true;
            if (a[0] == 172 && (a[1] >= 16 && a[1] <= 31)) return true;
            if (a[0] == 127) return true;
            return false;
        };

        const bool srcLocal = isLocalV4(src);
        const bool dstLocal = isLocalV4(dst);

        out.inbound = (!srcLocal && dstLocal);
        out.remoteIp = out.inbound ? srcIp : dstIp;

        if (proto == 6) out.protoClass = 1;
        else if (proto == 17) out.protoClass = 2;
        else if (proto == 1) out.protoClass = 3;
        else out.protoClass = 4;

        out.ok = true;
        return out;
    }

    if (ethType == 0x86DD) {
        if (capLen < 14 + 40) return out;
        const std::uint8_t* ip = data + 14;

        const std::uint8_t ver = ip[0] >> 4;
        if (ver != 6) return out;

        const std::uint8_t next = ip[6];
        const std::uint8_t* src = ip + 8;
        const std::uint8_t* dst = ip + 24;

        const QString srcIp = ipv6ToString(src);
        const QString dstIp = ipv6ToString(dst);

        auto isLocalV6 = [](const std::uint8_t* a) -> bool {
            if (a[0] == 0xFE && (a[1] & 0xC0) == 0x80) return true;
            if (a[0] == 0xFC || a[0] == 0xFD) return true;
            if (a[0] == 0 && a[1] == 0 && a[2] == 0 && a[3] == 0 &&
                a[4] == 0 && a[5] == 0 && a[6] == 0 && a[7] == 0 &&
                a[8] == 0 && a[9] == 0 && a[10] == 0 && a[11] == 0 &&
                a[12] == 0 && a[13] == 0 && a[14] == 0 && a[15] == 1) return true;
            return false;
        };

        const bool srcLocal = isLocalV6(src);
        const bool dstLocal = isLocalV6(dst);

        out.inbound = (!srcLocal && dstLocal);
        out.remoteIp = out.inbound ? srcIp : dstIp;

        if (next == 6) out.protoClass = 1;
        else if (next == 17) out.protoClass = 2;
        else if (next == 58) out.protoClass = 3;
        else out.protoClass = 4;

        out.ok = true;
        return out;
    }

    return out;
}
