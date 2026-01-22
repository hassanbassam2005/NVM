/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableView>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QComboBox *comboAdapters;
    QLineEdit *editFilter;
    QPushButton *btnRefresh;
    QPushButton *btnStart;
    QPushButton *btnStop;
    QLabel *labelTotals;
    QLabel *lblStatus;
    QLabel *labelProto;
    QTableView *tableTopIps;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        comboAdapters = new QComboBox(centralwidget);
        comboAdapters->setObjectName("comboAdapters");
        comboAdapters->setGeometry(QRect(320, 150, 171, 28));
        editFilter = new QLineEdit(centralwidget);
        editFilter->setObjectName("editFilter");
        editFilter->setGeometry(QRect(100, 150, 191, 28));
        btnRefresh = new QPushButton(centralwidget);
        btnRefresh->setObjectName("btnRefresh");
        btnRefresh->setGeometry(QRect(510, 150, 90, 29));
        btnStart = new QPushButton(centralwidget);
        btnStart->setObjectName("btnStart");
        btnStart->setGeometry(QRect(100, 190, 191, 29));
        btnStop = new QPushButton(centralwidget);
        btnStop->setObjectName("btnStop");
        btnStop->setGeometry(QRect(100, 230, 191, 29));
        labelTotals = new QLabel(centralwidget);
        labelTotals->setObjectName("labelTotals");
        labelTotals->setGeometry(QRect(110, 330, 191, 20));
        lblStatus = new QLabel(centralwidget);
        lblStatus->setObjectName("lblStatus");
        lblStatus->setGeometry(QRect(110, 300, 181, 20));
        labelProto = new QLabel(centralwidget);
        labelProto->setObjectName("labelProto");
        labelProto->setGeometry(QRect(110, 360, 191, 20));
        tableTopIps = new QTableView(centralwidget);
        tableTopIps->setObjectName("tableTopIps");
        tableTopIps->setGeometry(QRect(380, 250, 281, 271));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 25));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        btnRefresh->setText(QCoreApplication::translate("MainWindow", "Refresh", nullptr));
        btnStart->setText(QCoreApplication::translate("MainWindow", "Start", nullptr));
        btnStop->setText(QCoreApplication::translate("MainWindow", "Stop", nullptr));
        labelTotals->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
        lblStatus->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
        labelProto->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
