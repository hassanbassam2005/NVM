#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QThread>
#include <QMessageBox>
#include <QDateTime>

#include "captureworker.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , model(&stats)
{
    ui->setupUi(this);

    ui->tableTopIps->setModel(&model);
    ui->tableTopIps->setSortingEnabled(true);
    ui->tableTopIps->horizontalHeader()->setStretchLastSection(true);

    connect(ui->btnRefresh, &QPushButton::clicked, this, &MainWindow::onRefreshAdapters);
    connect(ui->btnStart, &QPushButton::clicked, this, &MainWindow::onStart);
    connect(ui->btnStop, &QPushButton::clicked, this, &MainWindow::onStop);

    uiTimer.setInterval(200);
    connect(&uiTimer, &QTimer::timeout, this, &MainWindow::onUiTick);
    uiTimer.start();

    loadAdapters();
    setUiEnabled(false);
    ui->lblStatus->setText("Idle");
}

MainWindow::~MainWindow()
{
    onStop();
    delete ui;
}

void MainWindow::setUiEnabled(bool capturing)
{
    ui->btnStart->setEnabled(!capturing);
    ui->btnStop->setEnabled(capturing);
    ui->comboAdapters->setEnabled(!capturing);
    ui->btnRefresh->setEnabled(!capturing);
    ui->editFilter->setEnabled(!capturing);
}

void MainWindow::loadAdapters()
{
    ui->comboAdapters->clear();

    QString err;
    const auto adapters = CaptureWorker::ListAdapters(err);
    if (!err.isEmpty()) {
        ui->lblStatus->setText(err);
        return;
    }

    for (const auto& a : adapters) {
        ui->comboAdapters->addItem(a.display, a.name);
    }

    if (ui->comboAdapters->count() == 0)
        ui->lblStatus->setText("No adapters found.");
    else
        ui->lblStatus->setText("Ready");
}

void MainWindow::onRefreshAdapters()
{
    loadAdapters();
}

void MainWindow::onStart()
{
    if (ui->comboAdapters->count() == 0) {
        QMessageBox::warning(this, "NVM", "No adapters available.");
        return;
    }

    const QString dev = ui->comboAdapters->currentData().toString();
    const QString filter = ui->editFilter->text().trimmed();

    stats.reset();

    thread = new QThread(this);
    worker = new CaptureWorker(&stats);
    worker->moveToThread(thread);

    connect(thread, &QThread::started, worker, [=]() {
        worker->start(dev, filter);
    });

    connect(worker, &CaptureWorker::status, this, &MainWindow::onWorkerStatus, Qt::QueuedConnection);
    connect(worker, &CaptureWorker::finished, thread, &QThread::quit);
    connect(worker, &CaptureWorker::finished, worker, &QObject::deleteLater);
    connect(thread, &QThread::finished, thread, &QObject::deleteLater);

    thread->start();

    setUiEnabled(true);
    ui->lblStatus->setText("Starting...");
}

void MainWindow::onStop()
{
    if (worker) {
        QMetaObject::invokeMethod(worker, "stop", Qt::QueuedConnection);
        worker = nullptr;
    }
    thread = nullptr;

    setUiEnabled(false);
}

void MainWindow::onWorkerStatus(const QString& s)
{
    ui->lblStatus->setText(s);
}

void MainWindow::onUiTick()
{
    const auto snap = stats.snapshot();

    ui->labelTotals->setText(
        QString("Packets: %1   Bytes: %2   RX: %3   TX: %4")
            .arg(snap.packets)
            .arg(snap.bytes_total)
            .arg(snap.bytes_in)
            .arg(snap.bytes_out)
        );

    ui->labelProto->setText(
        QString("TCP: %1   UDP: %2   ICMP: %3   Other: %4")
            .arg(snap.p_tcp)
            .arg(snap.p_udp)
            .arg(snap.p_icmp)
            .arg(snap.p_other)
        );

    model.refreshTop(50);
}
