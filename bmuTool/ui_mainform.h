/********************************************************************************
** Form generated from reading UI file 'mainform.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINFORM_H
#define UI_MAINFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "mainform.h"

QT_BEGIN_NAMESPACE

class Ui_MainForm
{
public:
    QHBoxLayout *horizontalLayout_2;
    QSplitter *splitter;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QPushButton *btnHome;
    QLabel *label;
    pageListView *listView;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *pb_RefreshDev;
    QPushButton *btnAddxxx;
    QPushButton *btnAdd;
    QStackedWidget *stackedWidget;
    QWidget *home;
    QVBoxLayout *verticalLayout_2;
    QLabel *label_2;
    QGroupBox *gSet;
    QHBoxLayout *horizontalLayout;
    QComboBox *canAdapterComboBox;
    QSpacerItem *horizontalSpacer_2;
    QLabel *label_3;
    QComboBox *cbProtoVer;
    QLabel *status;
    QComboBox *CANBaudrate;
    QPushButton *btnOpenPoll;
    QPushButton *btnOpenListen;
    QTableView *tableView;

    void setupUi(QWidget *MainForm)
    {
        if (MainForm->objectName().isEmpty())
            MainForm->setObjectName(QString::fromUtf8("MainForm"));
        MainForm->resize(876, 647);
        horizontalLayout_2 = new QHBoxLayout(MainForm);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        splitter = new QSplitter(MainForm);
        splitter->setObjectName(QString::fromUtf8("splitter"));
        splitter->setOrientation(Qt::Horizontal);
        splitter->setChildrenCollapsible(false);
        verticalLayoutWidget = new QWidget(splitter);
        verticalLayoutWidget->setObjectName(QString::fromUtf8("verticalLayoutWidget"));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setSpacing(5);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(5, 5, 0, 5);
        btnHome = new QPushButton(verticalLayoutWidget);
        btnHome->setObjectName(QString::fromUtf8("btnHome"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(btnHome->sizePolicy().hasHeightForWidth());
        btnHome->setSizePolicy(sizePolicy);
        btnHome->setFocusPolicy(Qt::NoFocus);
        btnHome->setContextMenuPolicy(Qt::NoContextMenu);
        btnHome->setAutoDefault(false);
        btnHome->setFlat(false);

        verticalLayout->addWidget(btnHome);

        label = new QLabel(verticalLayoutWidget);
        label->setObjectName(QString::fromUtf8("label"));
        sizePolicy.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy);

        verticalLayout->addWidget(label);

        listView = new pageListView(verticalLayoutWidget);
        listView->setObjectName(QString::fromUtf8("listView"));
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(listView->sizePolicy().hasHeightForWidth());
        listView->setSizePolicy(sizePolicy1);
        listView->setContextMenuPolicy(Qt::CustomContextMenu);
        listView->setFrameShape(QFrame::NoFrame);
        listView->setFrameShadow(QFrame::Plain);
        listView->setLineWidth(0);
        listView->setResizeMode(QListView::Adjust);
        listView->setSpacing(0);
        listView->setBatchSize(50);

        verticalLayout->addWidget(listView);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setSizeConstraint(QLayout::SetDefaultConstraint);
        pb_RefreshDev = new QPushButton(verticalLayoutWidget);
        pb_RefreshDev->setObjectName(QString::fromUtf8("pb_RefreshDev"));
        sizePolicy.setHeightForWidth(pb_RefreshDev->sizePolicy().hasHeightForWidth());
        pb_RefreshDev->setSizePolicy(sizePolicy);
        pb_RefreshDev->setFocusPolicy(Qt::NoFocus);
        pb_RefreshDev->setContextMenuPolicy(Qt::NoContextMenu);

        horizontalLayout_3->addWidget(pb_RefreshDev);

        btnAddxxx = new QPushButton(verticalLayoutWidget);
        btnAddxxx->setObjectName(QString::fromUtf8("btnAddxxx"));
        sizePolicy.setHeightForWidth(btnAddxxx->sizePolicy().hasHeightForWidth());
        btnAddxxx->setSizePolicy(sizePolicy);
        btnAddxxx->setFocusPolicy(Qt::NoFocus);
        btnAddxxx->setContextMenuPolicy(Qt::NoContextMenu);

        horizontalLayout_3->addWidget(btnAddxxx);


        verticalLayout->addLayout(horizontalLayout_3);

        btnAdd = new QPushButton(verticalLayoutWidget);
        btnAdd->setObjectName(QString::fromUtf8("btnAdd"));
        sizePolicy.setHeightForWidth(btnAdd->sizePolicy().hasHeightForWidth());
        btnAdd->setSizePolicy(sizePolicy);
        btnAdd->setFocusPolicy(Qt::NoFocus);
        btnAdd->setContextMenuPolicy(Qt::NoContextMenu);

        verticalLayout->addWidget(btnAdd);

        splitter->addWidget(verticalLayoutWidget);
        stackedWidget = new QStackedWidget(splitter);
        stackedWidget->setObjectName(QString::fromUtf8("stackedWidget"));
        stackedWidget->setFocusPolicy(Qt::StrongFocus);
        home = new QWidget();
        home->setObjectName(QString::fromUtf8("home"));
        verticalLayout_2 = new QVBoxLayout(home);
        verticalLayout_2->setSpacing(5);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(5, 5, 5, 5);
        label_2 = new QLabel(home);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        sizePolicy.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy);

        verticalLayout_2->addWidget(label_2);

        gSet = new QGroupBox(home);
        gSet->setObjectName(QString::fromUtf8("gSet"));
        horizontalLayout = new QHBoxLayout(gSet);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        canAdapterComboBox = new QComboBox(gSet);
        canAdapterComboBox->setObjectName(QString::fromUtf8("canAdapterComboBox"));
        canAdapterComboBox->setEnabled(false);
        QSizePolicy sizePolicy2(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(canAdapterComboBox->sizePolicy().hasHeightForWidth());
        canAdapterComboBox->setSizePolicy(sizePolicy2);

        horizontalLayout->addWidget(canAdapterComboBox);

        horizontalSpacer_2 = new QSpacerItem(0, 13, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);

        label_3 = new QLabel(gSet);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout->addWidget(label_3);

        cbProtoVer = new QComboBox(gSet);
        cbProtoVer->addItem(QString());
        cbProtoVer->addItem(QString());
        cbProtoVer->setObjectName(QString::fromUtf8("cbProtoVer"));
        cbProtoVer->setMinimumSize(QSize(140, 0));
        cbProtoVer->setEditable(false);

        horizontalLayout->addWidget(cbProtoVer);

        status = new QLabel(gSet);
        status->setObjectName(QString::fromUtf8("status"));

        horizontalLayout->addWidget(status);

        CANBaudrate = new QComboBox(gSet);
        CANBaudrate->addItem(QString());
        CANBaudrate->addItem(QString());
        CANBaudrate->addItem(QString());
        CANBaudrate->setObjectName(QString::fromUtf8("CANBaudrate"));

        horizontalLayout->addWidget(CANBaudrate);

        btnOpenPoll = new QPushButton(gSet);
        btnOpenPoll->setObjectName(QString::fromUtf8("btnOpenPoll"));
        sizePolicy2.setHeightForWidth(btnOpenPoll->sizePolicy().hasHeightForWidth());
        btnOpenPoll->setSizePolicy(sizePolicy2);

        horizontalLayout->addWidget(btnOpenPoll);

        btnOpenListen = new QPushButton(gSet);
        btnOpenListen->setObjectName(QString::fromUtf8("btnOpenListen"));
        sizePolicy2.setHeightForWidth(btnOpenListen->sizePolicy().hasHeightForWidth());
        btnOpenListen->setSizePolicy(sizePolicy2);

        horizontalLayout->addWidget(btnOpenListen);


        verticalLayout_2->addWidget(gSet);

        tableView = new QTableView(home);
        tableView->setObjectName(QString::fromUtf8("tableView"));
        tableView->setAlternatingRowColors(true);
        tableView->horizontalHeader()->setMinimumSectionSize(25);
        tableView->horizontalHeader()->setDefaultSectionSize(60);
        tableView->horizontalHeader()->setStretchLastSection(true);

        verticalLayout_2->addWidget(tableView);

        stackedWidget->addWidget(home);
        splitter->addWidget(stackedWidget);

        horizontalLayout_2->addWidget(splitter);


        retranslateUi(MainForm);

        btnHome->setDefault(false);
        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainForm);
    } // setupUi

    void retranslateUi(QWidget *MainForm)
    {
        MainForm->setWindowTitle(QCoreApplication::translate("MainForm", "Form", nullptr));
        btnHome->setText(QCoreApplication::translate("MainForm", "\344\270\273\351\241\265\351\235\242", nullptr));
        label->setText(QCoreApplication::translate("MainForm", "\350\256\276\345\244\207\345\210\227\350\241\250", nullptr));
        pb_RefreshDev->setText(QCoreApplication::translate("MainForm", "\346\220\234\345\257\273\350\256\276\345\244\207", nullptr));
        btnAddxxx->setText(QCoreApplication::translate("MainForm", "Add CUBCHGxxx", nullptr));
        btnAdd->setText(QCoreApplication::translate("MainForm", "\346\267\273\345\212\240\350\256\276\345\244\207", nullptr));
        label_2->setText(QCoreApplication::translate("MainForm", "\350\256\276\345\244\207\346\246\202\350\277\260", nullptr));
        gSet->setTitle(QCoreApplication::translate("MainForm", "\350\256\276\347\275\256", nullptr));
        label_3->setText(QCoreApplication::translate("MainForm", "\345\215\217\350\256\256\357\274\232", nullptr));
        cbProtoVer->setItemText(0, QCoreApplication::translate("MainForm", "BMU\344\270\273\345\212\250&\350\242\253\345\212\250\345\235\207\350\241\241", nullptr));
        cbProtoVer->setItemText(1, QCoreApplication::translate("MainForm", "BMU\346\266\262\345\206\267&\345\271\266\345\205\205", nullptr));

        cbProtoVer->setCurrentText(QCoreApplication::translate("MainForm", "BMU\344\270\273\345\212\250&\350\242\253\345\212\250\345\235\207\350\241\241", nullptr));
        status->setText(QCoreApplication::translate("MainForm", "\346\234\252\350\277\236\346\216\245", nullptr));
        CANBaudrate->setItemText(0, QCoreApplication::translate("MainForm", "125K", nullptr));
        CANBaudrate->setItemText(1, QCoreApplication::translate("MainForm", "250K", nullptr));
        CANBaudrate->setItemText(2, QCoreApplication::translate("MainForm", "500K", nullptr));

#if QT_CONFIG(tooltip)
        btnOpenPoll->setToolTip(QCoreApplication::translate("MainForm", "\346\211\223\345\274\200CAN\346\216\245\345\217\243", nullptr));
#endif // QT_CONFIG(tooltip)
        btnOpenPoll->setText(QCoreApplication::translate("MainForm", "CAN\350\277\236\347\272\277", nullptr));
        btnOpenListen->setText(QCoreApplication::translate("MainForm", "\346\211\223\345\274\200\344\276\246\345\220\254", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainForm: public Ui_MainForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINFORM_H
