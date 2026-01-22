#pragma once

#include <QString>
#include <cstdint>

struct PacketInfo
{
    bool ok = false;
    bool inbound = false;
    int protoClass = 0;
    quint32 wireLen = 0;
    QString remoteIp;
};

class PacketDecoder
{
public:
    PacketInfo decode(const std::uint8_t* data, std::uint32_t capLen, std::uint32_t wireLen);

private:
    static QString ipv4ToString(const std::uint8_t* p);
    static QString ipv6ToString(const std::uint8_t* p);
};
