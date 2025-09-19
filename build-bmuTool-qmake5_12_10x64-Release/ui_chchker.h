/********************************************************************************
** Form generated from reading UI file 'chchker.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHCHKER_H
#define UI_CHCHKER_H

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

class Ui_CHchker
{
public:
    QVBoxLayout *verticalLayout;
    QGroupBox *gp_A;
    QHBoxLayout *horizontalLayout_2;
    QCheckBox *chk_AllSelA;
    QHBoxLayout *hL_A;
    QGroupBox *gp_B;
    QHBoxLayout *horizontalLayout_3;
    QCheckBox *chk_AllSelB;
    QHBoxLayout *hL_B;
    QGroupBox *gp_C;
    QHBoxLayout *horizontalLayout_4;
    QCheckBox *chk_AllSelC;
    QHBoxLayout *hL_C;
    QGroupBox *gp_D;
    QHBoxLayout *horizontalLayout_5;
    QCheckBox *chk_AllSelD;
    QHBoxLayout *hL_D;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *btn_AllSel;
    QPushButton *btn_OddEvenSel;
    QSpacerItem *horizontalSpacer_2;

    void setupUi(QWidget *CHchker)
    {
        if (CHchker->objectName().isEmpty())
            CHchker->setObjectName(QString::fromUtf8("CHchker"));
        CHchker->resize(472, 204);
        verticalLayout = new QVBoxLayout(CHchker);
        verticalLayout->setSpacing(1);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(1, 1, 1, 1);
        gp_A = new QGroupBox(CHchker);
        gp_A->setObjectName(QString::fromUtf8("gp_A"));
        gp_A->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
        horizontalLayout_2 = new QHBoxLayout(gp_A);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(-1, 3, -1, 3);
        chk_AllSelA = new QCheckBox(gp_A);
        chk_AllSelA->setObjectName(QString::fromUtf8("chk_AllSelA"));
        chk_AllSelA->setMinimumSize(QSize(60, 0));
        chk_AllSelA->setMaximumSize(QSize(60, 16777215));

        horizontalLayout_2->addWidget(chk_AllSelA);

        hL_A = new QHBoxLayout();
        hL_A->setSpacing(2);
        hL_A->setObjectName(QString::fromUtf8("hL_A"));

        horizontalLayout_2->addLayout(hL_A);


        verticalLayout->addWidget(gp_A);

        gp_B = new QGroupBox(CHchker);
        gp_B->setObjectName(QString::fromUtf8("gp_B"));
        gp_B->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
        horizontalLayout_3 = new QHBoxLayout(gp_B);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(-1, 3, -1, 3);
        chk_AllSelB = new QCheckBox(gp_B);
        chk_AllSelB->setObjectName(QString::fromUtf8("chk_AllSelB"));
        chk_AllSelB->setMinimumSize(QSize(60, 0));
        chk_AllSelB->setMaximumSize(QSize(60, 16777215));

        horizontalLayout_3->addWidget(chk_AllSelB);

        hL_B = new QHBoxLayout();
        hL_B->setSpacing(2);
        hL_B->setObjectName(QString::fromUtf8("hL_B"));

        horizontalLayout_3->addLayout(hL_B);


        verticalLayout->addWidget(gp_B);

        gp_C = new QGroupBox(CHchker);
        gp_C->setObjectName(QString::fromUtf8("gp_C"));
        gp_C->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
        horizontalLayout_4 = new QHBoxLayout(gp_C);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalLayout_4->setContentsMargins(-1, 3, -1, 3);
        chk_AllSelC = new QCheckBox(gp_C);
        chk_AllSelC->setObjectName(QString::fromUtf8("chk_AllSelC"));
        chk_AllSelC->setMinimumSize(QSize(60, 0));
        chk_AllSelC->setMaximumSize(QSize(60, 16777215));

        horizontalLayout_4->addWidget(chk_AllSelC);

        hL_C = new QHBoxLayout();
        hL_C->setSpacing(2);
        hL_C->setObjectName(QString::fromUtf8("hL_C"));

        horizontalLayout_4->addLayout(hL_C);


        verticalLayout->addWidget(gp_C);

        gp_D = new QGroupBox(CHchker);
        gp_D->setObjectName(QString::fromUtf8("gp_D"));
        gp_D->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
        horizontalLayout_5 = new QHBoxLayout(gp_D);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalLayout_5->setContentsMargins(-1, 3, -1, 3);
        chk_AllSelD = new QCheckBox(gp_D);
        chk_AllSelD->setObjectName(QString::fromUtf8("chk_AllSelD"));
        chk_AllSelD->setMinimumSize(QSize(60, 0));
        chk_AllSelD->setMaximumSize(QSize(60, 16777215));

        horizontalLayout_5->addWidget(chk_AllSelD);

        hL_D = new QHBoxLayout();
        hL_D->setSpacing(2);
        hL_D->setObjectName(QString::fromUtf8("hL_D"));

        horizontalLayout_5->addLayout(hL_D);


        verticalLayout->addWidget(gp_D);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        btn_AllSel = new QPushButton(CHchker);
        btn_AllSel->setObjectName(QString::fromUtf8("btn_AllSel"));

        horizontalLayout->addWidget(btn_AllSel);

        btn_OddEvenSel = new QPushButton(CHchker);
        btn_OddEvenSel->setObjectName(QString::fromUtf8("btn_OddEvenSel"));

        horizontalLayout->addWidget(btn_OddEvenSel);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);


        verticalLayout->addLayout(horizontalLayout);


        retranslateUi(CHchker);

        QMetaObject::connectSlotsByName(CHchker);
    } // setupUi

    void retranslateUi(QWidget *CHchker)
    {
        CHchker->setWindowTitle(QCoreApplication::translate("CHchker", "Form", nullptr));
        gp_A->setTitle(QCoreApplication::translate("CHchker", "A", nullptr));
        chk_AllSelA->setText(QCoreApplication::translate("CHchker", "\345\205\250\351\200\211", nullptr));
        gp_B->setTitle(QCoreApplication::translate("CHchker", "B", nullptr));
        chk_AllSelB->setText(QCoreApplication::translate("CHchker", "\345\205\250\351\200\211", nullptr));
        gp_C->setTitle(QCoreApplication::translate("CHchker", "C", nullptr));
        chk_AllSelC->setText(QCoreApplication::translate("CHchker", "\345\205\250\351\200\211", nullptr));
        gp_D->setTitle(QCoreApplication::translate("CHchker", "D", nullptr));
        chk_AllSelD->setText(QCoreApplication::translate("CHchker", "\345\205\250\351\200\211", nullptr));
        btn_AllSel->setText(QCoreApplication::translate("CHchker", "\345\205\250\351\200\211", nullptr));
        btn_OddEvenSel->setText(QCoreApplication::translate("CHchker", "\351\200\211\346\213\251\345\245\207\346\225\260\351\200\232\351\201\223", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CHchker: public Ui_CHchker {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHCHKER_H
