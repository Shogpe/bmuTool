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
    QHBoxLayout *horizontalLayout;
    QSplitter *splitter;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QPushButton *btnHome;
    QLabel *label;
    pageListView *listView;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *btnAdd100;
    QPushButton *btnAddxxx;
    QPushButton *btnAdd;
    QStackedWidget *stackedWidget;
    QWidget *home;
    QVBoxLayout *verticalLayout_2;
    QLabel *label_2;
    QGroupBox *gSet;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *enable_all;
    QPushButton *disable_all;
    QSpacerItem *horizontalSpacer;
    QPushButton *setCutOffVoltage;
    QPushButton *setMaxI;
    QTableView *tableView;

    void setupUi(QWidget *MainForm)
    {
        if (MainForm->objectName().isEmpty())
            MainForm->setObjectName(QString::fromUtf8("MainForm"));
        MainForm->resize(1139, 693);
        horizontalLayout = new QHBoxLayout(MainForm);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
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
        btnAdd100 = new QPushButton(verticalLayoutWidget);
        btnAdd100->setObjectName(QString::fromUtf8("btnAdd100"));
        sizePolicy.setHeightForWidth(btnAdd100->sizePolicy().hasHeightForWidth());
        btnAdd100->setSizePolicy(sizePolicy);
        btnAdd100->setFocusPolicy(Qt::NoFocus);
        btnAdd100->setContextMenuPolicy(Qt::NoContextMenu);

        horizontalLayout_3->addWidget(btnAdd100);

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
        horizontalLayout_2 = new QHBoxLayout(gSet);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(-1, 9, -1, 5);
        enable_all = new QPushButton(gSet);
        enable_all->setObjectName(QString::fromUtf8("enable_all"));
        enable_all->setFocusPolicy(Qt::NoFocus);

        horizontalLayout_2->addWidget(enable_all);

        disable_all = new QPushButton(gSet);
        disable_all->setObjectName(QString::fromUtf8("disable_all"));
        disable_all->setFocusPolicy(Qt::NoFocus);

        horizontalLayout_2->addWidget(disable_all);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        setCutOffVoltage = new QPushButton(gSet);
        setCutOffVoltage->setObjectName(QString::fromUtf8("setCutOffVoltage"));
        setCutOffVoltage->setFocusPolicy(Qt::NoFocus);

        horizontalLayout_2->addWidget(setCutOffVoltage);

        setMaxI = new QPushButton(gSet);
        setMaxI->setObjectName(QString::fromUtf8("setMaxI"));
        setMaxI->setFocusPolicy(Qt::NoFocus);

        horizontalLayout_2->addWidget(setMaxI);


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

        horizontalLayout->addWidget(splitter);


        retranslateUi(MainForm);

        btnHome->setDefault(false);
        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainForm);
    } // setupUi

    void retranslateUi(QWidget *MainForm)
    {
        MainForm->setWindowTitle(QCoreApplication::translate("MainForm", "Form", nullptr));
        btnHome->setText(QCoreApplication::translate("MainForm", "Home", nullptr));
        label->setText(QCoreApplication::translate("MainForm", "Device List", nullptr));
        btnAdd100->setText(QCoreApplication::translate("MainForm", "Add CUBCHG100", nullptr));
        btnAddxxx->setText(QCoreApplication::translate("MainForm", "Add CUBCHGxxx", nullptr));
        btnAdd->setText(QCoreApplication::translate("MainForm", "Add Device", nullptr));
        label_2->setText(QCoreApplication::translate("MainForm", "Devices Summary", nullptr));
        gSet->setTitle(QCoreApplication::translate("MainForm", "All Channel Setting", nullptr));
        enable_all->setText(QCoreApplication::translate("MainForm", "Enable Charge", nullptr));
        disable_all->setText(QCoreApplication::translate("MainForm", "Disable Charge", nullptr));
        setCutOffVoltage->setText(QCoreApplication::translate("MainForm", "Cut-off Voltage", nullptr));
        setMaxI->setText(QCoreApplication::translate("MainForm", "Max Charge Current", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainForm: public Ui_MainForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINFORM_H
