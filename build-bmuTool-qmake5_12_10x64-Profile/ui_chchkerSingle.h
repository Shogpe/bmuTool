/********************************************************************************
** Form generated from reading UI file 'chchkerSingle.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHCHKERSINGLE_H
#define UI_CHCHKERSINGLE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CHchkerSingle
{
public:
    QVBoxLayout *verticalLayout;
    QGroupBox *gp_A;
    QHBoxLayout *horizontalLayout_2;
    QHBoxLayout *hL_A;
    QGroupBox *gp_B;
    QHBoxLayout *horizontalLayout_3;
    QHBoxLayout *hL_B;
    QGroupBox *gp_C;
    QHBoxLayout *horizontalLayout_4;
    QHBoxLayout *hL_C;
    QGroupBox *gp_D;
    QHBoxLayout *horizontalLayout_5;
    QHBoxLayout *hL_D;

    void setupUi(QWidget *CHchkerSingle)
    {
        if (CHchkerSingle->objectName().isEmpty())
            CHchkerSingle->setObjectName(QString::fromUtf8("CHchkerSingle"));
        CHchkerSingle->resize(321, 119);
        verticalLayout = new QVBoxLayout(CHchkerSingle);
        verticalLayout->setSpacing(1);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(2, 1, 2, 1);
        gp_A = new QGroupBox(CHchkerSingle);
        gp_A->setObjectName(QString::fromUtf8("gp_A"));
        gp_A->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        horizontalLayout_2 = new QHBoxLayout(gp_A);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(-1, 3, -1, 3);
        hL_A = new QHBoxLayout();
        hL_A->setSpacing(8);
        hL_A->setObjectName(QString::fromUtf8("hL_A"));

        horizontalLayout_2->addLayout(hL_A);


        verticalLayout->addWidget(gp_A);

        gp_B = new QGroupBox(CHchkerSingle);
        gp_B->setObjectName(QString::fromUtf8("gp_B"));
        gp_B->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        horizontalLayout_3 = new QHBoxLayout(gp_B);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(-1, 3, -1, 3);
        hL_B = new QHBoxLayout();
        hL_B->setSpacing(8);
        hL_B->setObjectName(QString::fromUtf8("hL_B"));

        horizontalLayout_3->addLayout(hL_B);


        verticalLayout->addWidget(gp_B);

        gp_C = new QGroupBox(CHchkerSingle);
        gp_C->setObjectName(QString::fromUtf8("gp_C"));
        gp_C->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        horizontalLayout_4 = new QHBoxLayout(gp_C);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalLayout_4->setContentsMargins(-1, 3, -1, 3);
        hL_C = new QHBoxLayout();
        hL_C->setSpacing(8);
        hL_C->setObjectName(QString::fromUtf8("hL_C"));

        horizontalLayout_4->addLayout(hL_C);


        verticalLayout->addWidget(gp_C);

        gp_D = new QGroupBox(CHchkerSingle);
        gp_D->setObjectName(QString::fromUtf8("gp_D"));
        gp_D->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        horizontalLayout_5 = new QHBoxLayout(gp_D);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalLayout_5->setContentsMargins(-1, 3, -1, 3);
        hL_D = new QHBoxLayout();
        hL_D->setSpacing(8);
        hL_D->setObjectName(QString::fromUtf8("hL_D"));

        horizontalLayout_5->addLayout(hL_D);


        verticalLayout->addWidget(gp_D);


        retranslateUi(CHchkerSingle);

        QMetaObject::connectSlotsByName(CHchkerSingle);
    } // setupUi

    void retranslateUi(QWidget *CHchkerSingle)
    {
        CHchkerSingle->setWindowTitle(QCoreApplication::translate("CHchkerSingle", "Form", nullptr));
        gp_A->setTitle(QCoreApplication::translate("CHchkerSingle", "A", nullptr));
        gp_B->setTitle(QCoreApplication::translate("CHchkerSingle", "B", nullptr));
        gp_C->setTitle(QCoreApplication::translate("CHchkerSingle", "C", nullptr));
        gp_D->setTitle(QCoreApplication::translate("CHchkerSingle", "D", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CHchkerSingle: public Ui_CHchkerSingle {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHCHKERSINGLE_H
