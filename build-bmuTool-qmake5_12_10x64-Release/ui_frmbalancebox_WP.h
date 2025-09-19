/********************************************************************************
** Form generated from reading UI file 'frmbalancebox_WP.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMBALANCEBOX_WP_H
#define UI_FRMBALANCEBOX_WP_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <chchker.h>
#include <modchker.h>

QT_BEGIN_NAMESPACE

class Ui_frmBalanceBox_WP
{
public:
    QHBoxLayout *horizontalLayout_6;
    QVBoxLayout *verticalLayout_5;
    QGroupBox *groupBox_2;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_10;
    QLabel *label_12;
    QSpacerItem *horizontalSpacer_5;
    QCheckBox *chk_keepTop;
    QCheckBox *chk_balCfgOutside;
    QGroupBox *gp_balCfgOutside;
    QVBoxLayout *verticalLayout_8;
    MODchker *modchker;
    QCheckBox *chk_balCfgInside;
    QGroupBox *gp_balCfgInside;
    QVBoxLayout *verticalLayout_3;
    CHchker *chchker;
    QFrame *line;
    QCheckBox *chk_balCfgLoop;
    QGroupBox *gp_balCfgLoop;
    QVBoxLayout *verticalLayout_4;
    QGroupBox *gp_loopTime;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_7;
    QLabel *label_2;
    QSpinBox *sp_loopCnt;
    QPushButton *btn_setMaxCnt;
    QSpacerItem *horizontalSpacer;
    QLabel *label;
    QDoubleSpinBox *sp_gapTime;
    QHBoxLayout *horizontalLayout_8;
    QLabel *lb_stopTime;
    QSpacerItem *horizontalSpacer_2;
    QCheckBox *chk_loopVolt;
    QGroupBox *gp_loopVolt;
    QVBoxLayout *verticalLayout_7;
    QLabel *label_11;
    QLabel *label_13;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_4;
    QDoubleSpinBox *sp_cellVolt;
    QLabel *label_6;
    QDoubleSpinBox *sp_cellVolt_diff;
    QSpacerItem *horizontalSpacer_3;
    QLabel *lb_modVolt;
    QHBoxLayout *horizontalLayout_9;
    QLabel *label_5;
    QDoubleSpinBox *sp_modVolt;
    QLabel *label_7;
    QDoubleSpinBox *sp_modVolt_diff;
    QSpacerItem *horizontalSpacer_7;
    QLabel *lb_cellVolt;
    QCheckBox *chk_loopChange;
    QGroupBox *gp_loopInside;
    QVBoxLayout *verticalLayout_6;
    QHBoxLayout *horizontalLayout_2;
    QCheckBox *chk_chInc;
    QSpacerItem *horizontalSpacer_4;
    QLabel *label_8;
    QSpinBox *sp_chInc;
    QLabel *label_9;
    QHBoxLayout *horizontalLayout_4;
    QCheckBox *chk_chReverse;
    QSpacerItem *horizontalSpacer_6;
    QLabel *label_3;
    QGroupBox *gp_loopOutside;
    QVBoxLayout *verticalLayout_9;
    QHBoxLayout *horizontalLayout_5;
    QCheckBox *chk_modReverse;
    QSpacerItem *horizontalSpacer_8;
    QLabel *label_10;
    QGroupBox *groupBox_6;
    QHBoxLayout *horizontalLayout;
    QPushButton *btn_BalStart;
    QPushButton *btn_BalStop;
    QPushButton *btn_expend;
    QTextEdit *cmdOutput;

    void setupUi(QDialog *frmBalanceBox_WP)
    {
        if (frmBalanceBox_WP->objectName().isEmpty())
            frmBalanceBox_WP->setObjectName(QString::fromUtf8("frmBalanceBox_WP"));
        frmBalanceBox_WP->setWindowModality(Qt::ApplicationModal);
        frmBalanceBox_WP->resize(873, 705);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(frmBalanceBox_WP->sizePolicy().hasHeightForWidth());
        frmBalanceBox_WP->setSizePolicy(sizePolicy);
        frmBalanceBox_WP->setMinimumSize(QSize(0, 0));
        horizontalLayout_6 = new QHBoxLayout(frmBalanceBox_WP);
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        groupBox_2 = new QGroupBox(frmBalanceBox_WP);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        verticalLayout = new QVBoxLayout(groupBox_2);
        verticalLayout->setSpacing(5);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(5, 5, 5, 5);
        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setObjectName(QString::fromUtf8("horizontalLayout_10"));
        label_12 = new QLabel(groupBox_2);
        label_12->setObjectName(QString::fromUtf8("label_12"));

        horizontalLayout_10->addWidget(label_12);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_10->addItem(horizontalSpacer_5);

        chk_keepTop = new QCheckBox(groupBox_2);
        chk_keepTop->setObjectName(QString::fromUtf8("chk_keepTop"));

        horizontalLayout_10->addWidget(chk_keepTop);


        verticalLayout->addLayout(horizontalLayout_10);

        chk_balCfgOutside = new QCheckBox(groupBox_2);
        chk_balCfgOutside->setObjectName(QString::fromUtf8("chk_balCfgOutside"));

        verticalLayout->addWidget(chk_balCfgOutside);

        gp_balCfgOutside = new QGroupBox(groupBox_2);
        gp_balCfgOutside->setObjectName(QString::fromUtf8("gp_balCfgOutside"));
        verticalLayout_8 = new QVBoxLayout(gp_balCfgOutside);
        verticalLayout_8->setSpacing(5);
        verticalLayout_8->setObjectName(QString::fromUtf8("verticalLayout_8"));
        verticalLayout_8->setContentsMargins(5, 5, 5, 5);
        modchker = new MODchker(gp_balCfgOutside);
        modchker->setObjectName(QString::fromUtf8("modchker"));

        verticalLayout_8->addWidget(modchker);


        verticalLayout->addWidget(gp_balCfgOutside);

        chk_balCfgInside = new QCheckBox(groupBox_2);
        chk_balCfgInside->setObjectName(QString::fromUtf8("chk_balCfgInside"));

        verticalLayout->addWidget(chk_balCfgInside);

        gp_balCfgInside = new QGroupBox(groupBox_2);
        gp_balCfgInside->setObjectName(QString::fromUtf8("gp_balCfgInside"));
        verticalLayout_3 = new QVBoxLayout(gp_balCfgInside);
        verticalLayout_3->setSpacing(5);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_3->setContentsMargins(5, 5, 5, 5);
        chchker = new CHchker(gp_balCfgInside);
        chchker->setObjectName(QString::fromUtf8("chchker"));

        verticalLayout_3->addWidget(chchker);


        verticalLayout->addWidget(gp_balCfgInside);

        line = new QFrame(groupBox_2);
        line->setObjectName(QString::fromUtf8("line"));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);

        verticalLayout->addWidget(line);

        chk_balCfgLoop = new QCheckBox(groupBox_2);
        chk_balCfgLoop->setObjectName(QString::fromUtf8("chk_balCfgLoop"));

        verticalLayout->addWidget(chk_balCfgLoop);

        gp_balCfgLoop = new QGroupBox(groupBox_2);
        gp_balCfgLoop->setObjectName(QString::fromUtf8("gp_balCfgLoop"));
        verticalLayout_4 = new QVBoxLayout(gp_balCfgLoop);
        verticalLayout_4->setSpacing(5);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        verticalLayout_4->setContentsMargins(5, 5, 5, 5);
        gp_loopTime = new QGroupBox(gp_balCfgLoop);
        gp_loopTime->setObjectName(QString::fromUtf8("gp_loopTime"));
        verticalLayout_2 = new QVBoxLayout(gp_loopTime);
        verticalLayout_2->setSpacing(5);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(5, 5, 5, 5);
        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        label_2 = new QLabel(gp_loopTime);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout_7->addWidget(label_2);

        sp_loopCnt = new QSpinBox(gp_loopTime);
        sp_loopCnt->setObjectName(QString::fromUtf8("sp_loopCnt"));
        sp_loopCnt->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_loopCnt->setMinimum(1);
        sp_loopCnt->setMaximum(999999999);
        sp_loopCnt->setValue(1);

        horizontalLayout_7->addWidget(sp_loopCnt);

        btn_setMaxCnt = new QPushButton(gp_loopTime);
        btn_setMaxCnt->setObjectName(QString::fromUtf8("btn_setMaxCnt"));
        btn_setMaxCnt->setMinimumSize(QSize(35, 0));
        btn_setMaxCnt->setMaximumSize(QSize(35, 16777215));

        horizontalLayout_7->addWidget(btn_setMaxCnt);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_7->addItem(horizontalSpacer);

        label = new QLabel(gp_loopTime);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout_7->addWidget(label);

        sp_gapTime = new QDoubleSpinBox(gp_loopTime);
        sp_gapTime->setObjectName(QString::fromUtf8("sp_gapTime"));
        sp_gapTime->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_gapTime->setDecimals(1);
        sp_gapTime->setMinimum(0.500000000000000);
        sp_gapTime->setMaximum(200.000000000000000);
        sp_gapTime->setSingleStep(0.500000000000000);
        sp_gapTime->setStepType(QAbstractSpinBox::DefaultStepType);
        sp_gapTime->setValue(10.000000000000000);

        horizontalLayout_7->addWidget(sp_gapTime);


        verticalLayout_2->addLayout(horizontalLayout_7);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        lb_stopTime = new QLabel(gp_loopTime);
        lb_stopTime->setObjectName(QString::fromUtf8("lb_stopTime"));

        horizontalLayout_8->addWidget(lb_stopTime);

        horizontalSpacer_2 = new QSpacerItem(85, 17, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer_2);


        verticalLayout_2->addLayout(horizontalLayout_8);


        verticalLayout_4->addWidget(gp_loopTime);

        chk_loopVolt = new QCheckBox(gp_balCfgLoop);
        chk_loopVolt->setObjectName(QString::fromUtf8("chk_loopVolt"));

        verticalLayout_4->addWidget(chk_loopVolt);

        gp_loopVolt = new QGroupBox(gp_balCfgLoop);
        gp_loopVolt->setObjectName(QString::fromUtf8("gp_loopVolt"));
        verticalLayout_7 = new QVBoxLayout(gp_loopVolt);
        verticalLayout_7->setSpacing(5);
        verticalLayout_7->setObjectName(QString::fromUtf8("verticalLayout_7"));
        verticalLayout_7->setContentsMargins(5, 5, 5, 5);
        label_11 = new QLabel(gp_loopVolt);
        label_11->setObjectName(QString::fromUtf8("label_11"));

        verticalLayout_7->addWidget(label_11);

        label_13 = new QLabel(gp_loopVolt);
        label_13->setObjectName(QString::fromUtf8("label_13"));

        verticalLayout_7->addWidget(label_13);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_4 = new QLabel(gp_loopVolt);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout_3->addWidget(label_4);

        sp_cellVolt = new QDoubleSpinBox(gp_loopVolt);
        sp_cellVolt->setObjectName(QString::fromUtf8("sp_cellVolt"));
        sp_cellVolt->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_cellVolt->setSingleStep(0.050000000000000);
        sp_cellVolt->setValue(3.300000000000000);

        horizontalLayout_3->addWidget(sp_cellVolt);

        label_6 = new QLabel(gp_loopVolt);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        horizontalLayout_3->addWidget(label_6);

        sp_cellVolt_diff = new QDoubleSpinBox(gp_loopVolt);
        sp_cellVolt_diff->setObjectName(QString::fromUtf8("sp_cellVolt_diff"));
        sp_cellVolt_diff->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_cellVolt_diff->setDecimals(3);
        sp_cellVolt_diff->setMaximum(1.000000000000000);
        sp_cellVolt_diff->setSingleStep(0.001000000000000);
        sp_cellVolt_diff->setValue(0.001000000000000);

        horizontalLayout_3->addWidget(sp_cellVolt_diff);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_3);

        lb_modVolt = new QLabel(gp_loopVolt);
        lb_modVolt->setObjectName(QString::fromUtf8("lb_modVolt"));

        horizontalLayout_3->addWidget(lb_modVolt);


        verticalLayout_7->addLayout(horizontalLayout_3);

        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        label_5 = new QLabel(gp_loopVolt);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        horizontalLayout_9->addWidget(label_5);

        sp_modVolt = new QDoubleSpinBox(gp_loopVolt);
        sp_modVolt->setObjectName(QString::fromUtf8("sp_modVolt"));
        sp_modVolt->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_modVolt->setSingleStep(0.050000000000000);
        sp_modVolt->setValue(50.000000000000000);

        horizontalLayout_9->addWidget(sp_modVolt);

        label_7 = new QLabel(gp_loopVolt);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        horizontalLayout_9->addWidget(label_7);

        sp_modVolt_diff = new QDoubleSpinBox(gp_loopVolt);
        sp_modVolt_diff->setObjectName(QString::fromUtf8("sp_modVolt_diff"));
        sp_modVolt_diff->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_modVolt_diff->setDecimals(3);
        sp_modVolt_diff->setMaximum(1.000000000000000);
        sp_modVolt_diff->setSingleStep(0.001000000000000);
        sp_modVolt_diff->setValue(0.001000000000000);

        horizontalLayout_9->addWidget(sp_modVolt_diff);

        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_9->addItem(horizontalSpacer_7);

        lb_cellVolt = new QLabel(gp_loopVolt);
        lb_cellVolt->setObjectName(QString::fromUtf8("lb_cellVolt"));

        horizontalLayout_9->addWidget(lb_cellVolt);


        verticalLayout_7->addLayout(horizontalLayout_9);


        verticalLayout_4->addWidget(gp_loopVolt);

        chk_loopChange = new QCheckBox(gp_balCfgLoop);
        chk_loopChange->setObjectName(QString::fromUtf8("chk_loopChange"));

        verticalLayout_4->addWidget(chk_loopChange);

        gp_loopInside = new QGroupBox(gp_balCfgLoop);
        gp_loopInside->setObjectName(QString::fromUtf8("gp_loopInside"));
        verticalLayout_6 = new QVBoxLayout(gp_loopInside);
        verticalLayout_6->setSpacing(5);
        verticalLayout_6->setObjectName(QString::fromUtf8("verticalLayout_6"));
        verticalLayout_6->setContentsMargins(5, 5, 5, 5);
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        chk_chInc = new QCheckBox(gp_loopInside);
        chk_chInc->setObjectName(QString::fromUtf8("chk_chInc"));

        horizontalLayout_2->addWidget(chk_chInc);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_4);

        label_8 = new QLabel(gp_loopInside);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        horizontalLayout_2->addWidget(label_8);

        sp_chInc = new QSpinBox(gp_loopInside);
        sp_chInc->setObjectName(QString::fromUtf8("sp_chInc"));
        sp_chInc->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_chInc->setSingleStep(1);
        sp_chInc->setValue(1);

        horizontalLayout_2->addWidget(sp_chInc);

        label_9 = new QLabel(gp_loopInside);
        label_9->setObjectName(QString::fromUtf8("label_9"));

        horizontalLayout_2->addWidget(label_9);


        verticalLayout_6->addLayout(horizontalLayout_2);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        chk_chReverse = new QCheckBox(gp_loopInside);
        chk_chReverse->setObjectName(QString::fromUtf8("chk_chReverse"));

        horizontalLayout_4->addWidget(chk_chReverse);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_6);

        label_3 = new QLabel(gp_loopInside);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_4->addWidget(label_3);


        verticalLayout_6->addLayout(horizontalLayout_4);


        verticalLayout_4->addWidget(gp_loopInside);

        gp_loopOutside = new QGroupBox(gp_balCfgLoop);
        gp_loopOutside->setObjectName(QString::fromUtf8("gp_loopOutside"));
        verticalLayout_9 = new QVBoxLayout(gp_loopOutside);
        verticalLayout_9->setSpacing(5);
        verticalLayout_9->setObjectName(QString::fromUtf8("verticalLayout_9"));
        verticalLayout_9->setContentsMargins(5, 5, 5, 5);
        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        chk_modReverse = new QCheckBox(gp_loopOutside);
        chk_modReverse->setObjectName(QString::fromUtf8("chk_modReverse"));

        horizontalLayout_5->addWidget(chk_modReverse);

        horizontalSpacer_8 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_8);

        label_10 = new QLabel(gp_loopOutside);
        label_10->setObjectName(QString::fromUtf8("label_10"));

        horizontalLayout_5->addWidget(label_10);


        verticalLayout_9->addLayout(horizontalLayout_5);


        verticalLayout_4->addWidget(gp_loopOutside);


        verticalLayout->addWidget(gp_balCfgLoop);


        verticalLayout_5->addWidget(groupBox_2);

        groupBox_6 = new QGroupBox(frmBalanceBox_WP);
        groupBox_6->setObjectName(QString::fromUtf8("groupBox_6"));
        QSizePolicy sizePolicy1(QSizePolicy::Minimum, QSizePolicy::Minimum);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(groupBox_6->sizePolicy().hasHeightForWidth());
        groupBox_6->setSizePolicy(sizePolicy1);
        horizontalLayout = new QHBoxLayout(groupBox_6);
        horizontalLayout->setSpacing(10);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(5, 5, 5, 5);
        btn_BalStart = new QPushButton(groupBox_6);
        btn_BalStart->setObjectName(QString::fromUtf8("btn_BalStart"));

        horizontalLayout->addWidget(btn_BalStart);

        btn_BalStop = new QPushButton(groupBox_6);
        btn_BalStop->setObjectName(QString::fromUtf8("btn_BalStop"));

        horizontalLayout->addWidget(btn_BalStop);


        verticalLayout_5->addWidget(groupBox_6);


        horizontalLayout_6->addLayout(verticalLayout_5);

        btn_expend = new QPushButton(frmBalanceBox_WP);
        btn_expend->setObjectName(QString::fromUtf8("btn_expend"));
        QSizePolicy sizePolicy2(QSizePolicy::Minimum, QSizePolicy::MinimumExpanding);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(btn_expend->sizePolicy().hasHeightForWidth());
        btn_expend->setSizePolicy(sizePolicy2);
        btn_expend->setMaximumSize(QSize(20, 16777215));

        horizontalLayout_6->addWidget(btn_expend);

        cmdOutput = new QTextEdit(frmBalanceBox_WP);
        cmdOutput->setObjectName(QString::fromUtf8("cmdOutput"));
        QSizePolicy sizePolicy3(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(cmdOutput->sizePolicy().hasHeightForWidth());
        cmdOutput->setSizePolicy(sizePolicy3);
        cmdOutput->setMinimumSize(QSize(400, 0));
        QFont font;
        font.setFamily(QString::fromUtf8("\351\273\221\344\275\223"));
        font.setKerning(false);
        cmdOutput->setFont(font);
        cmdOutput->setReadOnly(true);

        horizontalLayout_6->addWidget(cmdOutput);


        retranslateUi(frmBalanceBox_WP);

        btn_BalStop->setDefault(false);


        QMetaObject::connectSlotsByName(frmBalanceBox_WP);
    } // setupUi

    void retranslateUi(QDialog *frmBalanceBox_WP)
    {
        groupBox_2->setTitle(QCoreApplication::translate("frmBalanceBox_WP", "\345\235\207\350\241\241\346\226\271\346\241\210\351\205\215\347\275\256\357\274\210\347\233\256\345\211\215\344\273\205\345\205\205\347\224\265\357\274\211", nullptr));
        label_12->setText(QCoreApplication::translate("frmBalanceBox_WP", "\345\213\276\351\200\211\351\200\211\351\241\271 \346\211\223\345\274\200\351\205\215\347\275\256\350\217\234\345\215\225", nullptr));
        chk_keepTop->setText(QCoreApplication::translate("frmBalanceBox_WP", "\347\275\256\351\241\266\347\252\227\345\217\243", nullptr));
        chk_balCfgOutside->setText(QCoreApplication::translate("frmBalanceBox_WP", "\345\220\257\347\224\250\346\250\241\347\273\204\345\244\226\345\235\207\350\241\241(\346\225\264\345\205\205\346\250\241\347\273\204)", nullptr));
        gp_balCfgOutside->setTitle(QCoreApplication::translate("frmBalanceBox_WP", "\346\250\241\347\273\204\345\244\226\345\235\207\350\241\241\351\205\215\347\275\256", nullptr));
        chk_balCfgInside->setText(QCoreApplication::translate("frmBalanceBox_WP", "\345\220\257\347\224\250\346\250\241\347\273\204\345\206\205\345\235\207\350\241\241(\351\200\232\351\201\223\347\273\204\345\220\210)", nullptr));
        gp_balCfgInside->setTitle(QCoreApplication::translate("frmBalanceBox_WP", "\346\250\241\347\273\204\345\206\205\345\235\207\350\241\241\351\205\215\347\275\256", nullptr));
        chk_balCfgLoop->setText(QCoreApplication::translate("frmBalanceBox_WP", "\345\276\252\347\216\257\346\211\247\350\241\214\345\235\207\350\241\241\346\214\207\344\273\244(\344\270\215\345\220\257\347\224\250\346\227\266\345\217\252\344\274\232\345\217\221\351\200\201\344\270\200\347\273\204\345\221\275\344\273\244\357\274\214\351\234\200\350\246\201\346\211\213\345\212\250\346\216\247\345\210\266\347\273\223\346\235\237)", nullptr));
        gp_balCfgLoop->setTitle(QCoreApplication::translate("frmBalanceBox_WP", "\345\276\252\347\216\257\346\235\241\344\273\266", nullptr));
        gp_loopTime->setTitle(QCoreApplication::translate("frmBalanceBox_WP", "\346\227\266\351\227\264\351\205\215\347\275\256", nullptr));
        label_2->setText(QCoreApplication::translate("frmBalanceBox_WP", "\346\214\207\344\273\244\346\211\247\350\241\214\346\254\241\346\225\260\357\274\232", nullptr));
        btn_setMaxCnt->setText(QCoreApplication::translate("frmBalanceBox_WP", "Max", nullptr));
        label->setText(QCoreApplication::translate("frmBalanceBox_WP", "\346\214\207\344\273\244\346\211\247\350\241\214\346\227\266\351\225\277\357\274\232", nullptr));
#if QT_CONFIG(tooltip)
        sp_gapTime->setToolTip(QCoreApplication::translate("frmBalanceBox_WP", "\347\262\276\345\272\2460.5", nullptr));
#endif // QT_CONFIG(tooltip)
        sp_gapTime->setSuffix(QCoreApplication::translate("frmBalanceBox_WP", "S", nullptr));
        lb_stopTime->setText(QCoreApplication::translate("frmBalanceBox_WP", "\345\211\251\344\275\231\346\227\266\351\225\277\357\274\23210S", nullptr));
        chk_loopVolt->setText(QCoreApplication::translate("frmBalanceBox_WP", "\347\224\265\345\216\213\344\277\235\346\212\244\346\235\241\344\273\266", nullptr));
        gp_loopVolt->setTitle(QCoreApplication::translate("frmBalanceBox_WP", "\347\224\265\345\216\213\351\205\215\347\275\256", nullptr));
        label_11->setText(QCoreApplication::translate("frmBalanceBox_WP", "\350\276\276\345\210\260\344\277\235\346\212\244\346\235\241\344\273\266\345\220\216\344\274\232\347\253\213\345\215\263\345\205\263\351\227\255\344\277\235\346\212\244\347\232\204\351\200\232\351\201\223\346\210\226\346\250\241\347\273\204,\344\270\213\344\270\200\346\254\241\346\211\247\350\241\214\346\214\207\344\273\244\346\211\215\344\274\232\345\274\200\345\220\257", nullptr));
        label_13->setText(QCoreApplication::translate("frmBalanceBox_WP", "\345\274\200\345\220\257\346\235\241\344\273\266\357\274\232\347\224\265\345\216\213<\344\277\235\346\212\244\347\224\265\345\216\213-\345\256\271\345\267\256    \345\205\263\351\227\255\346\235\241\344\273\266\357\274\232\347\224\265\345\216\213>\344\277\235\346\212\244\347\224\265\345\216\213+\345\256\271\345\267\256", nullptr));
        label_4->setText(QCoreApplication::translate("frmBalanceBox_WP", "\345\215\225\344\275\223\344\277\235\346\212\244\347\224\265\345\216\213\357\274\232", nullptr));
        sp_cellVolt->setSuffix(QCoreApplication::translate("frmBalanceBox_WP", "V", nullptr));
        label_6->setText(QCoreApplication::translate("frmBalanceBox_WP", "\345\256\271\345\267\256", nullptr));
        sp_cellVolt_diff->setSuffix(QCoreApplication::translate("frmBalanceBox_WP", "V", nullptr));
        lb_modVolt->setText(QCoreApplication::translate("frmBalanceBox_WP", "(\345\217\202\350\200\203\346\250\241\347\273\204\346\200\273\345\216\213)", nullptr));
        label_5->setText(QCoreApplication::translate("frmBalanceBox_WP", "\346\250\241\347\273\204\344\277\235\346\212\244\346\200\273\345\216\213\357\274\232", nullptr));
        sp_modVolt->setSuffix(QCoreApplication::translate("frmBalanceBox_WP", "V", nullptr));
        label_7->setText(QCoreApplication::translate("frmBalanceBox_WP", "\345\256\271\345\267\256", nullptr));
        sp_modVolt_diff->setSuffix(QCoreApplication::translate("frmBalanceBox_WP", "V", nullptr));
        lb_cellVolt->setText(QCoreApplication::translate("frmBalanceBox_WP", "(\345\217\202\350\200\203\345\215\225\344\275\223\345\271\263\345\235\207\347\224\265\345\216\213)", nullptr));
        chk_loopChange->setText(QCoreApplication::translate("frmBalanceBox_WP", "\345\235\207\350\241\241\345\274\200\345\220\257\347\232\204\351\200\211\346\213\251\345\217\230\345\214\226", nullptr));
        gp_loopInside->setTitle(QCoreApplication::translate("frmBalanceBox_WP", "\346\250\241\347\273\204\345\206\205\351\200\232\351\201\223\345\217\230\345\214\226\351\205\215\347\275\256", nullptr));
        chk_chInc->setText(QCoreApplication::translate("frmBalanceBox_WP", "\350\207\252\345\242\236", nullptr));
        label_8->setText(QCoreApplication::translate("frmBalanceBox_WP", "\345\267\262\351\200\211\346\213\251\347\232\204\351\200\232\351\201\223\345\217\267\344\274\232\350\277\233\350\241\214\345\276\252\347\216\257\350\207\252\345\242\236\357\274\214\350\207\252\345\242\236\346\225\260\344\270\272\357\274\232", nullptr));
        label_9->setText(QString());
        chk_chReverse->setText(QCoreApplication::translate("frmBalanceBox_WP", "\344\272\244\346\233\277", nullptr));
        label_3->setText(QCoreApplication::translate("frmBalanceBox_WP", "\345\267\262\351\200\211\346\213\251\347\232\204\351\200\232\351\201\223\345\217\267\344\274\232\345\234\250\344\270\213\344\270\200\346\254\241\345\217\226\346\266\210\357\274\214\346\262\241\346\234\211\345\274\200\345\220\257\347\232\204\345\260\206\345\234\250\344\270\213\344\270\200\346\254\241\351\200\211\346\213\251", nullptr));
        gp_loopOutside->setTitle(QCoreApplication::translate("frmBalanceBox_WP", "\346\250\241\347\273\204\345\244\226\346\225\264\345\205\205\346\250\241\347\273\204\351\205\215\347\275\256", nullptr));
        chk_modReverse->setText(QCoreApplication::translate("frmBalanceBox_WP", "\344\272\244\346\233\277", nullptr));
        label_10->setText(QCoreApplication::translate("frmBalanceBox_WP", "\345\267\262\351\200\211\346\213\251\347\232\204\351\200\232\351\201\223\345\217\267\344\274\232\345\234\250\344\270\213\344\270\200\346\254\241\345\217\226\346\266\210\357\274\214\346\262\241\346\234\211\345\274\200\345\220\257\347\232\204\345\260\206\345\234\250\344\270\213\344\270\200\346\254\241\351\200\211\346\213\251", nullptr));
        groupBox_6->setTitle(QCoreApplication::translate("frmBalanceBox_WP", "\345\235\207\350\241\241\346\214\207\344\273\244\346\211\247\350\241\214", nullptr));
        btn_BalStart->setText(QCoreApplication::translate("frmBalanceBox_WP", "\345\220\257\345\212\250\345\235\207\350\241\241", nullptr));
        btn_BalStop->setText(QCoreApplication::translate("frmBalanceBox_WP", "\345\201\234\346\255\242\345\235\207\350\241\241", nullptr));
        btn_expend->setText(QCoreApplication::translate("frmBalanceBox_WP", ">", nullptr));
        (void)frmBalanceBox_WP;
    } // retranslateUi

};

namespace Ui {
    class frmBalanceBox_WP: public Ui_frmBalanceBox_WP {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMBALANCEBOX_WP_H
