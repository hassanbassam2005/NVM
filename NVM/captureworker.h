#pragma once

#include <QObject>
#include <QString>
#include <QVector>
#include <atomic>
#include "statsstore.h"

struct pcap;

class CaptureWorker : public QObject
{
    Q_OBJECT

public:
    struct AdapterInfo { QString name; QString display; };

    explicit CaptureWorker(StatsStore* s);
    ~CaptureWorker();

    static QVector<AdapterInfo> ListAdapters(QString& error);

public slots:
    void start(const QString& deviceName, const QString& bpfFilter);
    void stop();

signals:
    void status(const QString& s);
    void finished();

private:
    StatsStore* store = nullptr;
    std::atomic_bool stopping{false};
    pcap* handle = nullptr;

    void closeHandle();
};
