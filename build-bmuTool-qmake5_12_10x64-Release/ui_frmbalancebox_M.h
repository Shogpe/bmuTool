/********************************************************************************
** Form generated from reading UI file 'frmbalancebox_M.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMBALANCEBOX_M_H
#define UI_FRMBALANCEBOX_M_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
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
#include <chchker16.h>

QT_BEGIN_NAMESPACE

class Ui_frmBalanceBox_M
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
    QGroupBox *gp_ch;
    QVBoxLayout *verticalLayout_8;
    CHchker16 *chchker16;
    QCheckBox *chk_balCfgManu;
    QGroupBox *gp_balCfgManu;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_20;
    QComboBox *cb_dirManu;
    QSpacerItem *horizontalSpacer_12;
    QLabel *label_21;
    QSpinBox *sp_currManu;
    QSpacerItem *horizontalSpacer_13;
    QLabel *label_22;
    QSpinBox *sp_timeManu;
    QSpacerItem *horizontalSpacer_8;
    QCheckBox *chk_balCfgAuto;
    QGroupBox *gp_balCfgAuto;
    QVBoxLayout *verticalLayout_7;
    QHBoxLayout *horizontalLayout_9;
    QLabel *label_24;
    QComboBox *cb_dirAuto;
    QSpacerItem *horizontalSpacer_15;
    QLabel *label_25;
    QSpinBox *sp_currAuto;
    QSpacerItem *horizontalSpacer_16;
    QLabel *label_26;
    QSpinBox *sp_timeAuto;
    QSpacerItem *horizontalSpacer_9;
    QHBoxLayout *horizontalLayout_11;
    QLabel *label_4;
    QDoubleSpinBox *sp_voltAuto;
    QSpacerItem *horizontalSpacer_7;
    QFrame *line;
    QCheckBox *chk_balCfgLoop;
    QGroupBox *gp_balCfgLoop;
    QVBoxLayout *verticalLayout_4;
    QHBoxLayout *horizontalLayout_4;
    QCheckBox *chk_AutoLoop;
    QSpacerItem *horizontalSpacer_6;
    QLabel *label_3;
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
    QCheckBox *chk_loopChange;
    QGroupBox *gp_loopChange;
    QVBoxLayout *verticalLayout_6;
    QHBoxLayout *horizontalLayout_2;
    QCheckBox *chk_chInc;
    QSpacerItem *horizontalSpacer_4;
    QLabel *label_8;
    QSpinBox *sp_chInc;
    QLabel *label_9;
    QHBoxLayout *horizontalLayout_3;
    QCheckBox *chk_chReverse;
    QSpacerItem *horizontalSpacer_3;
    QGroupBox *groupBox_6;
    QHBoxLayout *horizontalLayout;
    QPushButton *btn_BalStart;
    QPushButton *btn_BalStop;
    QPushButton *btn_expend;
    QTextEdit *cmdOutput;

    void setupUi(QDialog *frmBalanceBox_M)
    {
        if (frmBalanceBox_M->objectName().isEmpty())
            frmBalanceBox_M->setObjectName(QString::fromUtf8("frmBalanceBox_M"));
        frmBalanceBox_M->setWindowModality(Qt::ApplicationModal);
        frmBalanceBox_M->resize(843, 574);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(frmBalanceBox_M->sizePolicy().hasHeightForWidth());
        frmBalanceBox_M->setSizePolicy(sizePolicy);
        frmBalanceBox_M->setMinimumSize(QSize(0, 0));
        horizontalLayout_6 = new QHBoxLayout(frmBalanceBox_M);
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setSpacing(2);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        groupBox_2 = new QGroupBox(frmBalanceBox_M);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        verticalLayout = new QVBoxLayout(groupBox_2);
        verticalLayout->setSpacing(2);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(5, 3, 5, 3);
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

        gp_ch = new QGroupBox(groupBox_2);
        gp_ch->setObjectName(QString::fromUtf8("gp_ch"));
        verticalLayout_8 = new QVBoxLayout(gp_ch);
        verticalLayout_8->setObjectName(QString::fromUtf8("verticalLayout_8"));
        verticalLayout_8->setContentsMargins(-1, 3, -1, 3);
        chchker16 = new CHchker16(gp_ch);
        chchker16->setObjectName(QString::fromUtf8("chchker16"));

        verticalLayout_8->addWidget(chchker16);


        verticalLayout->addWidget(gp_ch);

        chk_balCfgManu = new QCheckBox(groupBox_2);
        chk_balCfgManu->setObjectName(QString::fromUtf8("chk_balCfgManu"));
        QFont font;
        font.setPointSize(9);
        font.setBold(false);
        chk_balCfgManu->setFont(font);

        verticalLayout->addWidget(chk_balCfgManu);

        gp_balCfgManu = new QGroupBox(groupBox_2);
        gp_balCfgManu->setObjectName(QString::fromUtf8("gp_balCfgManu"));
        verticalLayout_3 = new QVBoxLayout(gp_balCfgManu);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_3->setContentsMargins(-1, 3, -1, 3);
        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setSpacing(2);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label_20 = new QLabel(gp_balCfgManu);
        label_20->setObjectName(QString::fromUtf8("label_20"));
        label_20->setMinimumSize(QSize(77, 0));
        QFont font1;
        font1.setPointSize(9);
        label_20->setFont(font1);

        horizontalLayout_5->addWidget(label_20);

        cb_dirManu = new QComboBox(gp_balCfgManu);
        cb_dirManu->addItem(QString());
        cb_dirManu->addItem(QString());
        cb_dirManu->setObjectName(QString::fromUtf8("cb_dirManu"));
        cb_dirManu->setFont(font1);

        horizontalLayout_5->addWidget(cb_dirManu);

        horizontalSpacer_12 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_12);

        label_21 = new QLabel(gp_balCfgManu);
        label_21->setObjectName(QString::fromUtf8("label_21"));
        label_21->setFont(font1);

        horizontalLayout_5->addWidget(label_21);

        sp_currManu = new QSpinBox(gp_balCfgManu);
        sp_currManu->setObjectName(QString::fromUtf8("sp_currManu"));
        sp_currManu->setEnabled(false);
        sp_currManu->setMinimumSize(QSize(30, 0));
        sp_currManu->setMaximumSize(QSize(30, 16777215));
        sp_currManu->setFont(font1);
        sp_currManu->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_currManu->setMinimum(0);
        sp_currManu->setMaximum(255);
        sp_currManu->setValue(2);

        horizontalLayout_5->addWidget(sp_currManu);

        horizontalSpacer_13 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_13);

        label_22 = new QLabel(gp_balCfgManu);
        label_22->setObjectName(QString::fromUtf8("label_22"));
        label_22->setFont(font1);

        horizontalLayout_5->addWidget(label_22);

        sp_timeManu = new QSpinBox(gp_balCfgManu);
        sp_timeManu->setObjectName(QString::fromUtf8("sp_timeManu"));
        sp_timeManu->setMinimumSize(QSize(40, 0));
        sp_timeManu->setMaximumSize(QSize(30, 16777215));
        sp_timeManu->setFont(font1);
        sp_timeManu->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_timeManu->setMinimum(1);
        sp_timeManu->setMaximum(255);
        sp_timeManu->setValue(255);

        horizontalLayout_5->addWidget(sp_timeManu);

        horizontalSpacer_8 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_8);


        verticalLayout_3->addLayout(horizontalLayout_5);


        verticalLayout->addWidget(gp_balCfgManu);

        chk_balCfgAuto = new QCheckBox(groupBox_2);
        chk_balCfgAuto->setObjectName(QString::fromUtf8("chk_balCfgAuto"));
        chk_balCfgAuto->setFont(font);

        verticalLayout->addWidget(chk_balCfgAuto);

        gp_balCfgAuto = new QGroupBox(groupBox_2);
        gp_balCfgAuto->setObjectName(QString::fromUtf8("gp_balCfgAuto"));
        verticalLayout_7 = new QVBoxLayout(gp_balCfgAuto);
        verticalLayout_7->setObjectName(QString::fromUtf8("verticalLayout_7"));
        verticalLayout_7->setContentsMargins(-1, 3, -1, 3);
        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setSpacing(2);
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        label_24 = new QLabel(gp_balCfgAuto);
        label_24->setObjectName(QString::fromUtf8("label_24"));
        label_24->setMinimumSize(QSize(77, 0));
        label_24->setFont(font1);

        horizontalLayout_9->addWidget(label_24);

        cb_dirAuto = new QComboBox(gp_balCfgAuto);
        cb_dirAuto->addItem(QString());
        cb_dirAuto->addItem(QString());
        cb_dirAuto->setObjectName(QString::fromUtf8("cb_dirAuto"));
        cb_dirAuto->setFont(font1);

        horizontalLayout_9->addWidget(cb_dirAuto);

        horizontalSpacer_15 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_9->addItem(horizontalSpacer_15);

        label_25 = new QLabel(gp_balCfgAuto);
        label_25->setObjectName(QString::fromUtf8("label_25"));
        label_25->setFont(font1);

        horizontalLayout_9->addWidget(label_25);

        sp_currAuto = new QSpinBox(gp_balCfgAuto);
        sp_currAuto->setObjectName(QString::fromUtf8("sp_currAuto"));
        sp_currAuto->setEnabled(false);
        sp_currAuto->setMinimumSize(QSize(30, 0));
        sp_currAuto->setMaximumSize(QSize(30, 16777215));
        sp_currAuto->setFont(font1);
        sp_currAuto->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_currAuto->setMinimum(0);
        sp_currAuto->setMaximum(255);
        sp_currAuto->setValue(2);

        horizontalLayout_9->addWidget(sp_currAuto);

        horizontalSpacer_16 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_9->addItem(horizontalSpacer_16);

        label_26 = new QLabel(gp_balCfgAuto);
        label_26->setObjectName(QString::fromUtf8("label_26"));
        label_26->setFont(font1);

        horizontalLayout_9->addWidget(label_26);

        sp_timeAuto = new QSpinBox(gp_balCfgAuto);
        sp_timeAuto->setObjectName(QString::fromUtf8("sp_timeAuto"));
        sp_timeAuto->setMinimumSize(QSize(40, 0));
        sp_timeAuto->setMaximumSize(QSize(30, 16777215));
        sp_timeAuto->setFont(font1);
        sp_timeAuto->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_timeAuto->setMinimum(0);
        sp_timeAuto->setMaximum(255);
        sp_timeAuto->setValue(0);

        horizontalLayout_9->addWidget(sp_timeAuto);

        horizontalSpacer_9 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_9->addItem(horizontalSpacer_9);


        verticalLayout_7->addLayout(horizontalLayout_9);

        horizontalLayout_11 = new QHBoxLayout();
        horizontalLayout_11->setObjectName(QString::fromUtf8("horizontalLayout_11"));
        label_4 = new QLabel(gp_balCfgAuto);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setFont(font1);

        horizontalLayout_11->addWidget(label_4);

        sp_voltAuto = new QDoubleSpinBox(gp_balCfgAuto);
        sp_voltAuto->setObjectName(QString::fromUtf8("sp_voltAuto"));
        sp_voltAuto->setFont(font1);
        sp_voltAuto->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_voltAuto->setDecimals(3);
        sp_voltAuto->setMaximum(4.500000000000000);
        sp_voltAuto->setSingleStep(0.050000000000000);
        sp_voltAuto->setValue(3.600000000000000);

        horizontalLayout_11->addWidget(sp_voltAuto);

        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_11->addItem(horizontalSpacer_7);


        verticalLayout_7->addLayout(horizontalLayout_11);


        verticalLayout->addWidget(gp_balCfgAuto);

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
        verticalLayout_4->setSpacing(2);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        verticalLayout_4->setContentsMargins(5, 3, 5, 3);
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        chk_AutoLoop = new QCheckBox(gp_balCfgLoop);
        chk_AutoLoop->setObjectName(QString::fromUtf8("chk_AutoLoop"));

        horizontalLayout_4->addWidget(chk_AutoLoop);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_6);

        label_3 = new QLabel(gp_balCfgLoop);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_4->addWidget(label_3);


        verticalLayout_4->addLayout(horizontalLayout_4);

        gp_loopTime = new QGroupBox(gp_balCfgLoop);
        gp_loopTime->setObjectName(QString::fromUtf8("gp_loopTime"));
        verticalLayout_2 = new QVBoxLayout(gp_loopTime);
        verticalLayout_2->setSpacing(5);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(5, 2, 5, 3);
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

        chk_loopChange = new QCheckBox(gp_balCfgLoop);
        chk_loopChange->setObjectName(QString::fromUtf8("chk_loopChange"));

        verticalLayout_4->addWidget(chk_loopChange);

        gp_loopChange = new QGroupBox(gp_balCfgLoop);
        gp_loopChange->setObjectName(QString::fromUtf8("gp_loopChange"));
        verticalLayout_6 = new QVBoxLayout(gp_loopChange);
        verticalLayout_6->setSpacing(5);
        verticalLayout_6->setObjectName(QString::fromUtf8("verticalLayout_6"));
        verticalLayout_6->setContentsMargins(5, 3, 5, 3);
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        chk_chInc = new QCheckBox(gp_loopChange);
        chk_chInc->setObjectName(QString::fromUtf8("chk_chInc"));

        horizontalLayout_2->addWidget(chk_chInc);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_4);

        label_8 = new QLabel(gp_loopChange);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        horizontalLayout_2->addWidget(label_8);

        sp_chInc = new QSpinBox(gp_loopChange);
        sp_chInc->setObjectName(QString::fromUtf8("sp_chInc"));
        sp_chInc->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_chInc->setSingleStep(1);
        sp_chInc->setValue(1);

        horizontalLayout_2->addWidget(sp_chInc);

        label_9 = new QLabel(gp_loopChange);
        label_9->setObjectName(QString::fromUtf8("label_9"));

        horizontalLayout_2->addWidget(label_9);


        verticalLayout_6->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        chk_chReverse = new QCheckBox(gp_loopChange);
        chk_chReverse->setObjectName(QString::fromUtf8("chk_chReverse"));

        horizontalLayout_3->addWidget(chk_chReverse);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_3);


        verticalLayout_6->addLayout(horizontalLayout_3);


        verticalLayout_4->addWidget(gp_loopChange);


        verticalLayout->addWidget(gp_balCfgLoop);


        verticalLayout_5->addWidget(groupBox_2);

        groupBox_6 = new QGroupBox(frmBalanceBox_M);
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

        btn_expend = new QPushButton(frmBalanceBox_M);
        btn_expend->setObjectName(QString::fromUtf8("btn_expend"));
        QSizePolicy sizePolicy2(QSizePolicy::Minimum, QSizePolicy::MinimumExpanding);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(btn_expend->sizePolicy().hasHeightForWidth());
        btn_expend->setSizePolicy(sizePolicy2);
        btn_expend->setMaximumSize(QSize(20, 16777215));

        horizontalLayout_6->addWidget(btn_expend);

        cmdOutput = new QTextEdit(frmBalanceBox_M);
        cmdOutput->setObjectName(QString::fromUtf8("cmdOutput"));
        QSizePolicy sizePolicy3(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(cmdOutput->sizePolicy().hasHeightForWidth());
        cmdOutput->setSizePolicy(sizePolicy3);
        cmdOutput->setMinimumSize(QSize(400, 0));
        QFont font2;
        font2.setFamily(QString::fromUtf8("\351\273\221\344\275\223"));
        font2.setKerning(false);
        cmdOutput->setFont(font2);
        cmdOutput->setReadOnly(true);

        horizontalLayout_6->addWidget(cmdOutput);


        retranslateUi(frmBalanceBox_M);

        cb_dirManu->setCurrentIndex(1);
        cb_dirAuto->setCurrentIndex(1);
        btn_BalStop->setDefault(false);


        QMetaObject::connectSlotsByName(frmBalanceBox_M);
    } // setupUi

    void retranslateUi(QDialog *frmBalanceBox_M)
    {
        groupBox_2->setTitle(QCoreApplication::translate("frmBalanceBox_M", "\345\235\207\350\241\241\346\226\271\346\241\210\351\205\215\347\275\256", nullptr));
        label_12->setText(QCoreApplication::translate("frmBalanceBox_M", "\345\213\276\351\200\211\351\200\211\351\241\271 \346\211\223\345\274\200\351\205\215\347\275\256\350\217\234\345\215\225", nullptr));
        chk_keepTop->setText(QCoreApplication::translate("frmBalanceBox_M", "\347\275\256\351\241\266\347\252\227\345\217\243", nullptr));
        gp_ch->setTitle(QCoreApplication::translate("frmBalanceBox_M", "\351\200\232\351\201\223\351\200\211\346\213\251", nullptr));
        chk_balCfgManu->setText(QCoreApplication::translate("frmBalanceBox_M", "\346\211\213\345\212\250\345\235\207\350\241\241", nullptr));
        gp_balCfgManu->setTitle(QCoreApplication::translate("frmBalanceBox_M", "\346\211\213\345\212\250\345\235\207\350\241\241\351\205\215\347\275\256", nullptr));
        label_20->setText(QCoreApplication::translate("frmBalanceBox_M", "\347\224\265\346\265\201\346\226\271\345\220\221\357\274\232", nullptr));
        cb_dirManu->setItemText(0, QCoreApplication::translate("frmBalanceBox_M", "\346\224\276\347\224\265", nullptr));
        cb_dirManu->setItemText(1, QCoreApplication::translate("frmBalanceBox_M", "\345\205\205\347\224\265", nullptr));

        label_21->setText(QCoreApplication::translate("frmBalanceBox_M", "\347\224\265\346\265\201\345\244\247\345\260\217\357\274\232", nullptr));
        sp_currManu->setSuffix(QCoreApplication::translate("frmBalanceBox_M", "A", nullptr));
        label_22->setText(QCoreApplication::translate("frmBalanceBox_M", "\345\235\207\350\241\241\346\227\266\351\227\264\357\274\232", nullptr));
        sp_timeManu->setSuffix(QCoreApplication::translate("frmBalanceBox_M", "\347\247\222", nullptr));
        chk_balCfgAuto->setText(QCoreApplication::translate("frmBalanceBox_M", "\350\207\252\345\212\250\345\235\207\350\241\241", nullptr));
        gp_balCfgAuto->setTitle(QCoreApplication::translate("frmBalanceBox_M", "\350\207\252\345\212\250\345\235\207\350\241\241\351\205\215\347\275\256", nullptr));
        label_24->setText(QCoreApplication::translate("frmBalanceBox_M", "\347\224\265\346\265\201\346\226\271\345\220\221\357\274\232", nullptr));
        cb_dirAuto->setItemText(0, QCoreApplication::translate("frmBalanceBox_M", "\346\224\276\347\224\265", nullptr));
        cb_dirAuto->setItemText(1, QCoreApplication::translate("frmBalanceBox_M", "\345\205\205\347\224\265", nullptr));

        label_25->setText(QCoreApplication::translate("frmBalanceBox_M", "\347\224\265\346\265\201\345\244\247\345\260\217\357\274\232", nullptr));
        sp_currAuto->setSuffix(QCoreApplication::translate("frmBalanceBox_M", "A", nullptr));
        label_26->setText(QCoreApplication::translate("frmBalanceBox_M", "\345\206\267\345\215\264\346\227\266\351\227\264\357\274\232", nullptr));
        sp_timeAuto->setSuffix(QCoreApplication::translate("frmBalanceBox_M", "\347\247\222", nullptr));
        label_4->setText(QCoreApplication::translate("frmBalanceBox_M", "\347\233\256\346\240\207\347\224\265\345\216\213\357\274\232", nullptr));
        sp_voltAuto->setPrefix(QString());
        sp_voltAuto->setSuffix(QCoreApplication::translate("frmBalanceBox_M", "V", nullptr));
        chk_balCfgLoop->setText(QCoreApplication::translate("frmBalanceBox_M", "\345\276\252\347\216\257\346\211\247\350\241\214\345\235\207\350\241\241\346\214\207\344\273\244(\344\270\215\345\220\257\347\224\250\346\227\266\345\217\252\344\274\232\345\217\221\351\200\201\344\270\200\347\273\204\345\221\275\344\273\244\357\274\214\351\234\200\350\246\201\346\211\213\345\212\250\346\216\247\345\210\266\347\273\223\346\235\237)", nullptr));
        gp_balCfgLoop->setTitle(QCoreApplication::translate("frmBalanceBox_M", "\345\276\252\347\216\257\346\235\241\344\273\266", nullptr));
        chk_AutoLoop->setText(QCoreApplication::translate("frmBalanceBox_M", "\350\207\252\345\212\250\345\276\252\347\216\257", nullptr));
        label_3->setText(QCoreApplication::translate("frmBalanceBox_M", "\346\243\200\346\265\213\346\250\241\345\274\217STOP\345\260\261\345\217\221\351\200\201\345\221\275\344\273\244\357\274\214\346\234\200\345\260\217\351\227\264\351\232\2242\347\247\222,\351\234\200\346\211\213\345\212\250\345\201\234\346\255\242", nullptr));
        gp_loopTime->setTitle(QCoreApplication::translate("frmBalanceBox_M", "\351\235\236\350\207\252\345\212\250\345\276\252\347\216\257-\346\227\266\351\227\264\351\205\215\347\275\256", nullptr));
        label_2->setText(QCoreApplication::translate("frmBalanceBox_M", "\346\214\207\344\273\244\346\211\247\350\241\214\346\254\241\346\225\260\357\274\232", nullptr));
        btn_setMaxCnt->setText(QCoreApplication::translate("frmBalanceBox_M", "Max", nullptr));
        label->setText(QCoreApplication::translate("frmBalanceBox_M", "\346\214\207\344\273\244\344\270\213\345\217\221\351\227\264\351\232\224\357\274\232", nullptr));
#if QT_CONFIG(tooltip)
        sp_gapTime->setToolTip(QCoreApplication::translate("frmBalanceBox_M", "\347\262\276\345\272\2460.5", nullptr));
#endif // QT_CONFIG(tooltip)
        sp_gapTime->setSuffix(QCoreApplication::translate("frmBalanceBox_M", "S", nullptr));
        lb_stopTime->setText(QCoreApplication::translate("frmBalanceBox_M", "\345\211\251\344\275\231\346\227\266\351\225\277\357\274\23210S", nullptr));
        chk_loopChange->setText(QCoreApplication::translate("frmBalanceBox_M", "\345\235\207\350\241\241\345\274\200\345\220\257\347\232\204\351\200\211\346\213\251\345\217\230\345\214\226", nullptr));
        gp_loopChange->setTitle(QCoreApplication::translate("frmBalanceBox_M", "\346\250\241\347\273\204\345\206\205\351\200\232\351\201\223\345\217\230\345\214\226\351\205\215\347\275\256", nullptr));
        chk_chInc->setText(QCoreApplication::translate("frmBalanceBox_M", "\345\210\206\347\273\204\345\206\205\350\207\252\345\242\236", nullptr));
        label_8->setText(QCoreApplication::translate("frmBalanceBox_M", "\350\207\252\345\242\236\346\225\260\344\270\272\357\274\232", nullptr));
        label_9->setText(QString());
        chk_chReverse->setText(QCoreApplication::translate("frmBalanceBox_M", "\344\272\244\346\233\277", nullptr));
        groupBox_6->setTitle(QCoreApplication::translate("frmBalanceBox_M", "\345\235\207\350\241\241\346\214\207\344\273\244\346\211\247\350\241\214", nullptr));
        btn_BalStart->setText(QCoreApplication::translate("frmBalanceBox_M", "\345\220\257\345\212\250\345\235\207\350\241\241", nullptr));
        btn_BalStop->setText(QCoreApplication::translate("frmBalanceBox_M", "\345\201\234\346\255\242\345\235\207\350\241\241", nullptr));
        btn_expend->setText(QCoreApplication::translate("frmBalanceBox_M", ">", nullptr));
        (void)frmBalanceBox_M;
    } // retranslateUi

};

namespace Ui {
    class frmBalanceBox_M: public Ui_frmBalanceBox_M {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMBALANCEBOX_M_H
