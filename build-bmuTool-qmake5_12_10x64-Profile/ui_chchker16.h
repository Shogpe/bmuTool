/********************************************************************************
** Form generated from reading UI file 'chchker16.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHCHKER16_H
#define UI_CHCHKER16_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CHchker16
{
public:
    QVBoxLayout *verticalLayout;
    QGroupBox *gp_L;
    QHBoxLayout *horizontalLayout_2;
    QCheckBox *chk_AllSelL;
    QHBoxLayout *hL_L;
    QGroupBox *gp_B;
    QHBoxLayout *horizontalLayout_3;
    QCheckBox *chk_AllSelH;
    QHBoxLayout *hL_H;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *btn_AllSel;
    QPushButton *btn_OddEvenSel;
    QSpacerItem *horizontalSpacer_2;

    void setupUi(QWidget *CHchker16)
    {
        if (CHchker16->objectName().isEmpty())
            CHchker16->setObjectName(QString::fromUtf8("CHchker16"));
        CHchker16->resize(404, 166);
        verticalLayout = new QVBoxLayout(CHchker16);
        verticalLayout->setSpacing(1);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(2, 1, 2, 1);
        gp_L = new QGroupBox(CHchker16);
        gp_L->setObjectName(QString::fromUtf8("gp_L"));
        gp_L->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        horizontalLayout_2 = new QHBoxLayout(gp_L);
        horizontalLayout_2->setSpacing(9);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(-1, 3, -1, 3);
        chk_AllSelL = new QCheckBox(gp_L);
        chk_AllSelL->setObjectName(QString::fromUtf8("chk_AllSelL"));
        chk_AllSelL->setMinimumSize(QSize(60, 0));
        chk_AllSelL->setMaximumSize(QSize(60, 16777215));

        horizontalLayout_2->addWidget(chk_AllSelL);

        hL_L = new QHBoxLayout();
        hL_L->setSpacing(2);
        hL_L->setObjectName(QString::fromUtf8("hL_L"));

        horizontalLayout_2->addLayout(hL_L);


        verticalLayout->addWidget(gp_L);

        gp_B = new QGroupBox(CHchker16);
        gp_B->setObjectName(QString::fromUtf8("gp_B"));
        gp_B->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        horizontalLayout_3 = new QHBoxLayout(gp_B);
        horizontalLayout_3->setSpacing(9);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(-1, 3, -1, 3);
        chk_AllSelH = new QCheckBox(gp_B);
        chk_AllSelH->setObjectName(QString::fromUtf8("chk_AllSelH"));
        chk_AllSelH->setMinimumSize(QSize(60, 0));
        chk_AllSelH->setMaximumSize(QSize(60, 16777215));

        horizontalLayout_3->addWidget(chk_AllSelH);

        hL_H = new QHBoxLayout();
        hL_H->setSpacing(2);
        hL_H->setObjectName(QString::fromUtf8("hL_H"));

        horizontalLayout_3->addLayout(hL_H);


        verticalLayout->addWidget(gp_B);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        btn_AllSel = new QPushButton(CHchker16);
        btn_AllSel->setObjectName(QString::fromUtf8("btn_AllSel"));

        horizontalLayout->addWidget(btn_AllSel);

        btn_OddEvenSel = new QPushButton(CHchker16);
        btn_OddEvenSel->setObjectName(QString::fromUtf8("btn_OddEvenSel"));

        horizontalLayout->addWidget(btn_OddEvenSel);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);


        verticalLayout->addLayout(horizontalLayout);


        retranslateUi(CHchker16);

        QMetaObject::connectSlotsByName(CHchker16);
    } // setupUi

    void retranslateUi(QWidget *CHchker16)
    {
        CHchker16->setWindowTitle(QCoreApplication::translate("CHchker16", "Form", nullptr));
        gp_L->setTitle(QCoreApplication::translate("CHchker16", "L", nullptr));
        chk_AllSelL->setText(QCoreApplication::translate("CHchker16", "\345\205\250\351\200\211", nullptr));
        gp_B->setTitle(QCoreApplication::translate("CHchker16", "H", nullptr));
        chk_AllSelH->setText(QCoreApplication::translate("CHchker16", "\345\205\250\351\200\211", nullptr));
        btn_AllSel->setText(QCoreApplication::translate("CHchker16", "\345\205\250\351\200\211", nullptr));
        btn_OddEvenSel->setText(QCoreApplication::translate("CHchker16", "\351\200\211\346\213\251\345\245\207\346\225\260\351\200\232\351\201\223", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CHchker16: public Ui_CHchker16 {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHCHKER16_H
