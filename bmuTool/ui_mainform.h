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
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "mainform.h"

QT_BEGIN_NAMESPACE

class Ui_MainForm
{
public:
    QVBoxLayout *verticalLayout_4;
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
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout;
    QComboBox *canAdapterComboBox;
    QSpacerItem *horizontalSpacer_2;
    QLabel *label_3;
    QComboBox *cbProtoVer;
    QLabel *com;
    QLabel *status;
    QComboBox *CANBaudrate;
    QPushButton *btnOpenPoll;
    QPushButton *btnOpenListen;
    QHBoxLayout *horizontalLayout_4;
    QGroupBox *groupBox_2;
    QVBoxLayout *verticalLayout_5;
    QWidget *widget;
    QPushButton *pb_update_app_status;
    QTableWidget *tb_BMUStatus;
    QGroupBox *groupBox;
    QVBoxLayout *verticalLayout_6;
    QWidget *widget_2;
    QPushButton *pb_update_boot_status;
    QTableWidget *tb_BootStatus;
    QPushButton *pushButton;
    QPushButton *pushButton_2;
    QLabel *statusBar;

    void setupUi(QWidget *MainForm)
    {
        if (MainForm->objectName().isEmpty())
            MainForm->setObjectName(QString::fromUtf8("MainForm"));
        MainForm->resize(1004, 597);
        verticalLayout_4 = new QVBoxLayout(MainForm);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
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
        verticalLayout_3 = new QVBoxLayout(gSet);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        horizontalLayout = new QHBoxLayout();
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

        com = new QLabel(gSet);
        com->setObjectName(QString::fromUtf8("com"));

        horizontalLayout->addWidget(com);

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


        verticalLayout_3->addLayout(horizontalLayout);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        groupBox_2 = new QGroupBox(gSet);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        QSizePolicy sizePolicy3(QSizePolicy::Expanding, QSizePolicy::Preferred);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(groupBox_2->sizePolicy().hasHeightForWidth());
        groupBox_2->setSizePolicy(sizePolicy3);
        groupBox_2->setMinimumSize(QSize(350, 0));
        groupBox_2->setMaximumSize(QSize(65535, 65535));
        verticalLayout_5 = new QVBoxLayout(groupBox_2);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        widget = new QWidget(groupBox_2);
        widget->setObjectName(QString::fromUtf8("widget"));
        sizePolicy1.setHeightForWidth(widget->sizePolicy().hasHeightForWidth());
        widget->setSizePolicy(sizePolicy1);
        widget->setMinimumSize(QSize(0, 31));
        widget->setMaximumSize(QSize(16777215, 31));
        pb_update_app_status = new QPushButton(widget);
        pb_update_app_status->setObjectName(QString::fromUtf8("pb_update_app_status"));
        pb_update_app_status->setGeometry(QRect(0, 0, 80, 24));

        verticalLayout_5->addWidget(widget);

        tb_BMUStatus = new QTableWidget(groupBox_2);
        if (tb_BMUStatus->columnCount() < 5)
            tb_BMUStatus->setColumnCount(5);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tb_BMUStatus->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tb_BMUStatus->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tb_BMUStatus->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tb_BMUStatus->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        tb_BMUStatus->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        tb_BMUStatus->setObjectName(QString::fromUtf8("tb_BMUStatus"));
        QSizePolicy sizePolicy4(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy4.setHorizontalStretch(0);
        sizePolicy4.setVerticalStretch(0);
        sizePolicy4.setHeightForWidth(tb_BMUStatus->sizePolicy().hasHeightForWidth());
        tb_BMUStatus->setSizePolicy(sizePolicy4);
        tb_BMUStatus->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        tb_BMUStatus->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        tb_BMUStatus->horizontalHeader()->setVisible(true);
        tb_BMUStatus->horizontalHeader()->setDefaultSectionSize(70);
        tb_BMUStatus->horizontalHeader()->setStretchLastSection(true);
        tb_BMUStatus->verticalHeader()->setVisible(true);
        tb_BMUStatus->verticalHeader()->setDefaultSectionSize(30);
        tb_BMUStatus->verticalHeader()->setStretchLastSection(false);

        verticalLayout_5->addWidget(tb_BMUStatus);


        horizontalLayout_4->addWidget(groupBox_2);

        groupBox = new QGroupBox(gSet);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        sizePolicy4.setHeightForWidth(groupBox->sizePolicy().hasHeightForWidth());
        groupBox->setSizePolicy(sizePolicy4);
        groupBox->setMinimumSize(QSize(310, 0));
        verticalLayout_6 = new QVBoxLayout(groupBox);
        verticalLayout_6->setObjectName(QString::fromUtf8("verticalLayout_6"));
        widget_2 = new QWidget(groupBox);
        widget_2->setObjectName(QString::fromUtf8("widget_2"));
        sizePolicy1.setHeightForWidth(widget_2->sizePolicy().hasHeightForWidth());
        widget_2->setSizePolicy(sizePolicy1);
        widget_2->setMinimumSize(QSize(0, 31));
        widget_2->setMaximumSize(QSize(16777215, 31));
        pb_update_boot_status = new QPushButton(widget_2);
        pb_update_boot_status->setObjectName(QString::fromUtf8("pb_update_boot_status"));
        pb_update_boot_status->setGeometry(QRect(0, 0, 80, 24));

        verticalLayout_6->addWidget(widget_2);

        tb_BootStatus = new QTableWidget(groupBox);
        if (tb_BootStatus->columnCount() < 3)
            tb_BootStatus->setColumnCount(3);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        tb_BootStatus->setHorizontalHeaderItem(0, __qtablewidgetitem5);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        tb_BootStatus->setHorizontalHeaderItem(1, __qtablewidgetitem6);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        tb_BootStatus->setHorizontalHeaderItem(2, __qtablewidgetitem7);
        tb_BootStatus->setObjectName(QString::fromUtf8("tb_BootStatus"));
        sizePolicy4.setHeightForWidth(tb_BootStatus->sizePolicy().hasHeightForWidth());
        tb_BootStatus->setSizePolicy(sizePolicy4);
        tb_BootStatus->horizontalHeader()->setVisible(true);
        tb_BootStatus->horizontalHeader()->setDefaultSectionSize(80);
        tb_BootStatus->horizontalHeader()->setStretchLastSection(true);
        tb_BootStatus->verticalHeader()->setStretchLastSection(false);

        verticalLayout_6->addWidget(tb_BootStatus);


        horizontalLayout_4->addWidget(groupBox);


        verticalLayout_3->addLayout(horizontalLayout_4);


        verticalLayout_2->addWidget(gSet);

        stackedWidget->addWidget(home);
        splitter->addWidget(stackedWidget);

        verticalLayout_4->addWidget(splitter);

        pushButton = new QPushButton(MainForm);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));

        verticalLayout_4->addWidget(pushButton);

        pushButton_2 = new QPushButton(MainForm);
        pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));

        verticalLayout_4->addWidget(pushButton_2);

        statusBar = new QLabel(MainForm);
        statusBar->setObjectName(QString::fromUtf8("statusBar"));
        statusBar->setMaximumSize(QSize(16777215, 20));

        verticalLayout_4->addWidget(statusBar);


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
        com->setText(QString());
        status->setText(QCoreApplication::translate("MainForm", "\346\234\252\350\277\236\346\216\245", nullptr));
        CANBaudrate->setItemText(0, QCoreApplication::translate("MainForm", "125K", nullptr));
        CANBaudrate->setItemText(1, QCoreApplication::translate("MainForm", "250K", nullptr));
        CANBaudrate->setItemText(2, QCoreApplication::translate("MainForm", "500K", nullptr));

#if QT_CONFIG(tooltip)
        btnOpenPoll->setToolTip(QCoreApplication::translate("MainForm", "\346\211\223\345\274\200CAN\346\216\245\345\217\243", nullptr));
#endif // QT_CONFIG(tooltip)
        btnOpenPoll->setText(QCoreApplication::translate("MainForm", "CAN\350\277\236\347\272\277", nullptr));
        btnOpenListen->setText(QCoreApplication::translate("MainForm", "\346\211\223\345\274\200\344\276\246\345\220\254", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("MainForm", "BMU\344\270\212\344\274\240\347\212\266\346\200\201", nullptr));
        pb_update_app_status->setText(QCoreApplication::translate("MainForm", "\345\210\267\346\226\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tb_BMUStatus->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("MainForm", "ID\345\234\260\345\235\200", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tb_BMUStatus->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("MainForm", "\346\213\250\347\240\201\345\234\260\345\235\200", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tb_BMUStatus->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("MainForm", "\351\200\232\344\277\241\345\234\260\345\235\200", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = tb_BMUStatus->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("MainForm", "\347\212\266\346\200\201\344\277\241\346\201\257(H)", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = tb_BMUStatus->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("MainForm", "        MCU_ID(H)        ", nullptr));
        groupBox->setTitle(QCoreApplication::translate("MainForm", "Boot\344\270\212\344\274\240\347\212\266\346\200\201", nullptr));
        pb_update_boot_status->setText(QCoreApplication::translate("MainForm", "\345\210\267\346\226\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = tb_BootStatus->horizontalHeaderItem(0);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("MainForm", "\346\230\257\345\220\246\345\244\204\344\272\216Boot", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = tb_BootStatus->horizontalHeaderItem(1);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("MainForm", "\350\277\233\345\205\245Boot\350\256\241\346\225\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = tb_BootStatus->horizontalHeaderItem(2);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("MainForm", "Boot\347\211\210\346\234\254", nullptr));
        pushButton->setText(QCoreApplication::translate("MainForm", "+", nullptr));
        pushButton_2->setText(QCoreApplication::translate("MainForm", "-", nullptr));
        statusBar->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class MainForm: public Ui_MainForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINFORM_H
