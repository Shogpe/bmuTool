/********************************************************************************
** Form generated from reading UI file 'extremumform.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_EXTREMUMFORM_H
#define UI_EXTREMUMFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ExtremumForm
{
public:
    QGridLayout *gridLayout;
    QGroupBox *groupBox;
    QVBoxLayout *verticalLayout;
    QTableView *tableView;
    QGroupBox *groupBox_2;
    QVBoxLayout *verticalLayout_2;
    QTableView *tableView_2;

    void setupUi(QWidget *ExtremumForm)
    {
        if (ExtremumForm->objectName().isEmpty())
            ExtremumForm->setObjectName(QString::fromUtf8("ExtremumForm"));
        ExtremumForm->resize(621, 346);
        gridLayout = new QGridLayout(ExtremumForm);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        groupBox = new QGroupBox(ExtremumForm);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        verticalLayout = new QVBoxLayout(groupBox);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        tableView = new QTableView(groupBox);
        tableView->setObjectName(QString::fromUtf8("tableView"));

        verticalLayout->addWidget(tableView);


        gridLayout->addWidget(groupBox, 0, 0, 1, 1);

        groupBox_2 = new QGroupBox(ExtremumForm);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        verticalLayout_2 = new QVBoxLayout(groupBox_2);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        tableView_2 = new QTableView(groupBox_2);
        tableView_2->setObjectName(QString::fromUtf8("tableView_2"));

        verticalLayout_2->addWidget(tableView_2);


        gridLayout->addWidget(groupBox_2, 0, 1, 1, 1);


        retranslateUi(ExtremumForm);

        QMetaObject::connectSlotsByName(ExtremumForm);
    } // setupUi

    void retranslateUi(QWidget *ExtremumForm)
    {
        ExtremumForm->setWindowTitle(QCoreApplication::translate("ExtremumForm", "Form", nullptr));
        groupBox->setTitle(QCoreApplication::translate("ExtremumForm", "\347\224\265\345\216\213\346\234\200\345\244\247\344\272\224\344\270\252", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("ExtremumForm", "\347\224\265\345\216\213\346\234\200\345\260\217\344\272\224\344\270\252", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ExtremumForm: public Ui_ExtremumForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_EXTREMUMFORM_H
