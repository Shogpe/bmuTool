/********************************************************************************
** Form generated from reading UI file 'chchker16single.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHCHKER16SINGLE_H
#define UI_CHCHKER16SINGLE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CHchker16Single
{
public:
    QVBoxLayout *verticalLayout;
    QGroupBox *gp_L;
    QHBoxLayout *horizontalLayout_2;
    QHBoxLayout *hL_L;
    QGroupBox *gp_B;
    QHBoxLayout *horizontalLayout_3;
    QHBoxLayout *hL_H;

    void setupUi(QWidget *CHchker16Single)
    {
        if (CHchker16Single->objectName().isEmpty())
            CHchker16Single->setObjectName(QString::fromUtf8("CHchker16Single"));
        CHchker16Single->resize(305, 87);
        verticalLayout = new QVBoxLayout(CHchker16Single);
        verticalLayout->setSpacing(1);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(2, 1, 2, 1);
        gp_L = new QGroupBox(CHchker16Single);
        gp_L->setObjectName(QString::fromUtf8("gp_L"));
        gp_L->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        horizontalLayout_2 = new QHBoxLayout(gp_L);
        horizontalLayout_2->setSpacing(9);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(-1, 3, -1, 3);
        hL_L = new QHBoxLayout();
        hL_L->setSpacing(2);
        hL_L->setObjectName(QString::fromUtf8("hL_L"));

        horizontalLayout_2->addLayout(hL_L);


        verticalLayout->addWidget(gp_L);

        gp_B = new QGroupBox(CHchker16Single);
        gp_B->setObjectName(QString::fromUtf8("gp_B"));
        gp_B->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        horizontalLayout_3 = new QHBoxLayout(gp_B);
        horizontalLayout_3->setSpacing(9);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(-1, 3, -1, 3);
        hL_H = new QHBoxLayout();
        hL_H->setSpacing(2);
        hL_H->setObjectName(QString::fromUtf8("hL_H"));

        horizontalLayout_3->addLayout(hL_H);


        verticalLayout->addWidget(gp_B);


        retranslateUi(CHchker16Single);

        QMetaObject::connectSlotsByName(CHchker16Single);
    } // setupUi

    void retranslateUi(QWidget *CHchker16Single)
    {
        CHchker16Single->setWindowTitle(QCoreApplication::translate("CHchker16Single", "Form", nullptr));
        gp_L->setTitle(QCoreApplication::translate("CHchker16Single", "L", nullptr));
        gp_B->setTitle(QCoreApplication::translate("CHchker16Single", "H", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CHchker16Single: public Ui_CHchker16Single {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHCHKER16SINGLE_H
