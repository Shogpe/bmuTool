/********************************************************************************
** Form generated from reading UI file 'modchker.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MODCHKER_H
#define UI_MODCHKER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MODchker
{
public:
    QHBoxLayout *horizontalLayout;
    QCheckBox *chk_AllSel;
    QHBoxLayout *hL;

    void setupUi(QWidget *MODchker)
    {
        if (MODchker->objectName().isEmpty())
            MODchker->setObjectName(QString::fromUtf8("MODchker"));
        MODchker->resize(400, 108);
        horizontalLayout = new QHBoxLayout(MODchker);
        horizontalLayout->setSpacing(2);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(1, 1, 1, 1);
        chk_AllSel = new QCheckBox(MODchker);
        chk_AllSel->setObjectName(QString::fromUtf8("chk_AllSel"));
        chk_AllSel->setMinimumSize(QSize(60, 0));
        chk_AllSel->setMaximumSize(QSize(60, 16777215));

        horizontalLayout->addWidget(chk_AllSel);

        hL = new QHBoxLayout();
        hL->setSpacing(2);
        hL->setObjectName(QString::fromUtf8("hL"));

        horizontalLayout->addLayout(hL);


        retranslateUi(MODchker);

        QMetaObject::connectSlotsByName(MODchker);
    } // setupUi

    void retranslateUi(QWidget *MODchker)
    {
        MODchker->setWindowTitle(QCoreApplication::translate("MODchker", "Form", nullptr));
        chk_AllSel->setText(QCoreApplication::translate("MODchker", "\345\205\250\351\200\211", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MODchker: public Ui_MODchker {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MODCHKER_H
