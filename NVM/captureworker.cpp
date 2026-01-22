#include "captureworker.h"
#include "packetdecoder.h"

#include <pcap.h>

CaptureWorker::CaptureWorker(StatsStore* s) : store(s) {}

CaptureWorker::~CaptureWorker()
{
    closeHandle();
}

void CaptureWorker::closeHandle()
{
    if (handle) {
        pcap_breakloop(reinterpret_cast<pcap_t*>(handle));
        pcap_close(reinterpret_cast<pcap_t*>(handle));
        handle = nullptr;
    }
}

QVector<CaptureWorker::AdapterInfo> CaptureWorker::ListAdapters(QString& error)
{
    error.clear();
    QVector<AdapterInfo> out;

    char errbuf[PCAP_ERRBUF_SIZE]{0};
    pcap_if_t* alldevs = nullptr;

    if (pcap_findalldevs(&alldevs, errbuf) == -1) {
        error = QString("pcap_findalldevs failed: %1").arg(errbuf);
        return out;
    }

    for (pcap_if_t* d = alldevs; d; d = d->next) {
        AdapterInfo a;
        a.name = d->name ? QString::fromUtf8(d->name) : QString();
        const QString desc = d->description ? QString::fromUtf8(d->description) : QString();
        a.display = desc.isEmpty() ? a.name : (desc + "  (" + a.name + ")");
        if (!a.name.isEmpty()) out.push_back(a);
    }

    pcap_freealldevs(alldevs);
    return out;
}

void CaptureWorker::start(const QString& deviceName, const QString& bpfFilter)
{
    stopping.store(false);

    char errbuf[PCAP_ERRBUF_SIZE]{0};

    pcap_t* h = pcap_open_live(deviceName.toStdString().c_str(), 65535, 1, 1000, errbuf);
    if (!h) {
        emit status(QString("Open failed: %1").arg(errbuf));
        emit finished();
        return;
    }

    handle = reinterpret_cast<pcap*>(h);

    if (!bpfFilter.isEmpty()) {
        bpf_program prog{};
        if (pcap_compile(h, &prog, bpfFilter.toStdString().c_str(), 1, PCAP_NETMASK_UNKNOWN) == 0) {
            if (pcap_setfilter(h, &prog) != 0) {
                emit status(QString("Filter set failed: %1").arg(pcap_geterr(h)));
            } else {
                emit status("Capturing (filter applied)...");
            }
            pcap_freecode(&prog);
        } else {
            emit status(QString("Filter compile failed: %1").arg(pcap_geterr(h)));
        }
    } else {
        emit status("Capturing...");
    }

    PacketDecoder decoder;

    while (!stopping.load()) {
        pcap_pkthdr* hdr = nullptr;
        const u_char* data = nullptr;
        const int rc = pcap_next_ex(h, &hdr, &data);

        if (rc == 1 && hdr && data) {
            const auto info = decoder.decode(reinterpret_cast<const std::uint8_t*>(data),
                                             static_cast<std::uint32_t>(hdr->caplen),
                                             static_cast<std::uint32_t>(hdr->len));
            if (info.ok && store) {
                store->addPacket(info.inbound, info.protoClass, info.wireLen, info.remoteIp);
            }
        } else if (rc == 0) {
            continue;
        } else if (rc == -1) {
            emit status(QString("Capture error: %1").arg(pcap_geterr(h)));
            break;
        } else {
            break;
        }
    }

    closeHandle();
    emit status("Stopped");
    emit finished();
}

void CaptureWorker::stop()
{
    stopping.store(true);
    if (handle) {
        pcap_breakloop(reinterpret_cast<pcap_t*>(handle));
    }
}
