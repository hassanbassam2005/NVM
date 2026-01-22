#pragma once

#include <QMainWindow>
#include <QScopedPointer>
#include <QTimer>
#include "statsstore.h"
#include "topipmodel.h"

class CaptureWorker;

namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onRefreshAdapters();
    void onStart();
    void onStop();
    void onUiTick();
    void onWorkerStatus(const QString& s);

private:
    void setUiEnabled(bool capturing);
    void loadAdapters();

    Ui::MainWindow* ui = nullptr;

    QThread* thread = nullptr;
    CaptureWorker* worker = nullptr;

    StatsStore stats;
    TopIpModel model;

    QTimer uiTimer;
};
