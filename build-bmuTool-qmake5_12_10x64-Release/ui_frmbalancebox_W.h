/********************************************************************************
** Form generated from reading UI file 'frmbalancebox_W.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMBALANCEBOX_W_H
#define UI_FRMBALANCEBOX_W_H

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
#include <chchkersingle.h>

QT_BEGIN_NAMESPACE

class Ui_frmBalanceBox_W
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
    QCheckBox *chk_balCfgManu;
    QGroupBox *gp_balCfgManu;
    QVBoxLayout *verticalLayout_3;
    CHchkerSingle *chchkerSingle;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_20;
    QComboBox *cb_dirA;
    QSpacerItem *horizontalSpacer_12;
    QLabel *label_21;
    QSpinBox *sp_currA;
    QSpacerItem *horizontalSpacer_13;
    QLabel *label_22;
    QSpinBox *sp_timeA;
    QSpacerItem *horizontalSpacer_7;
    QHBoxLayout *horizontalLayout_16;
    QLabel *label_32;
    QComboBox *cb_dirB;
    QSpacerItem *horizontalSpacer_20;
    QLabel *label_33;
    QSpinBox *sp_currB;
    QSpacerItem *horizontalSpacer_21;
    QLabel *label_34;
    QSpinBox *sp_timeB;
    QSpacerItem *horizontalSpacer_15;
    QHBoxLayout *horizontalLayout_14;
    QLabel *label_26;
    QComboBox *cb_dirC;
    QSpacerItem *horizontalSpacer_16;
    QLabel *label_27;
    QSpinBox *sp_currC;
    QSpacerItem *horizontalSpacer_17;
    QLabel *label_28;
    QSpinBox *sp_timeC;
    QSpacerItem *horizontalSpacer_22;
    QHBoxLayout *horizontalLayout_15;
    QLabel *label_29;
    QComboBox *cb_dirD;
    QSpacerItem *horizontalSpacer_18;
    QLabel *label_30;
    QSpinBox *sp_currD;
    QSpacerItem *horizontalSpacer_19;
    QLabel *label_31;
    QSpinBox *sp_timeD;
    QSpacerItem *horizontalSpacer_23;
    QCheckBox *chk_balCfgAuto;
    QGroupBox *gp_balCfgAuto;
    QVBoxLayout *verticalLayout_8;
    QHBoxLayout *horizontalLayout_11;
    QLabel *label_10;
    QSpinBox *sp_chgBmuId;
    QSpacerItem *horizontalSpacer_8;
    QLabel *label_15;
    QSpinBox *sp_chgCellId;
    QSpacerItem *horizontalSpacer_10;
    QLabel *label_18;
    QSpinBox *sp_chgCurr;
    QSpacerItem *horizontalSpacer_24;
    QHBoxLayout *horizontalLayout_12;
    QLabel *label_14;
    QSpinBox *sp_dsgBmuId;
    QSpacerItem *horizontalSpacer_9;
    QLabel *label_17;
    QSpinBox *sp_dsgCellId;
    QSpacerItem *horizontalSpacer_11;
    QLabel *label_19;
    QSpinBox *sp_dsgCurr;
    QSpacerItem *horizontalSpacer_25;
    QHBoxLayout *horizontalLayout_13;
    QLabel *label_23;
    QSpinBox *sp_AutoBalTime;
    QSpacerItem *horizontalSpacer_14;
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
    QHBoxLayout *horizontalLayout_9;
    QCheckBox *chk_chAl;
    QSpacerItem *horizontalSpacer_26;
    QLabel *label_4;
    QSpinBox *sp_chAl1;
    QSpacerItem *horizontalSpacer_27;
    QLabel *label_5;
    QSpinBox *sp_chAl2;
    QHBoxLayout *horizontalLayout_3;
    QCheckBox *chk_dsgchgReverse;
    QSpacerItem *horizontalSpacer_3;
    QGroupBox *groupBox_6;
    QHBoxLayout *horizontalLayout;
    QPushButton *btn_BalStart;
    QPushButton *btn_BalStop;
    QPushButton *btn_expend;
    QTextEdit *cmdOutput;

    void setupUi(QDialog *frmBalanceBox_W)
    {
        if (frmBalanceBox_W->objectName().isEmpty())
            frmBalanceBox_W->setObjectName(QString::fromUtf8("frmBalanceBox_W"));
        frmBalanceBox_W->setWindowModality(Qt::ApplicationModal);
        frmBalanceBox_W->resize(855, 652);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(frmBalanceBox_W->sizePolicy().hasHeightForWidth());
        frmBalanceBox_W->setSizePolicy(sizePolicy);
        frmBalanceBox_W->setMinimumSize(QSize(0, 0));
        horizontalLayout_6 = new QHBoxLayout(frmBalanceBox_W);
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setSpacing(2);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        verticalLayout_5->setContentsMargins(5, 3, 5, 3);
        groupBox_2 = new QGroupBox(frmBalanceBox_W);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        verticalLayout = new QVBoxLayout(groupBox_2);
        verticalLayout->setSpacing(2);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(2, 0, 2, 0);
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

        chk_balCfgManu = new QCheckBox(groupBox_2);
        chk_balCfgManu->setObjectName(QString::fromUtf8("chk_balCfgManu"));
        QFont font;
        font.setPointSize(9);
        font.setBold(false);
        chk_balCfgManu->setFont(font);

        verticalLayout->addWidget(chk_balCfgManu);

        gp_balCfgManu = new QGroupBox(groupBox_2);
        gp_balCfgManu->setObjectName(QString::fromUtf8("gp_balCfgManu"));
        QFont font1;
        font1.setFamily(QString::fromUtf8("Microsoft YaHei UI"));
        gp_balCfgManu->setFont(font1);
        verticalLayout_3 = new QVBoxLayout(gp_balCfgManu);
        verticalLayout_3->setSpacing(1);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_3->setContentsMargins(5, 3, 5, 3);
        chchkerSingle = new CHchkerSingle(gp_balCfgManu);
        chchkerSingle->setObjectName(QString::fromUtf8("chchkerSingle"));

        verticalLayout_3->addWidget(chchkerSingle);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setSpacing(2);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label_20 = new QLabel(gp_balCfgManu);
        label_20->setObjectName(QString::fromUtf8("label_20"));
        label_20->setMinimumSize(QSize(77, 0));
        QFont font2;
        font2.setFamily(QString::fromUtf8("Microsoft YaHei UI"));
        font2.setPointSize(9);
        label_20->setFont(font2);

        horizontalLayout_5->addWidget(label_20);

        cb_dirA = new QComboBox(gp_balCfgManu);
        cb_dirA->addItem(QString());
        cb_dirA->addItem(QString());
        cb_dirA->setObjectName(QString::fromUtf8("cb_dirA"));
        cb_dirA->setFont(font2);

        horizontalLayout_5->addWidget(cb_dirA);

        horizontalSpacer_12 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_12);

        label_21 = new QLabel(gp_balCfgManu);
        label_21->setObjectName(QString::fromUtf8("label_21"));
        label_21->setFont(font2);

        horizontalLayout_5->addWidget(label_21);

        sp_currA = new QSpinBox(gp_balCfgManu);
        sp_currA->setObjectName(QString::fromUtf8("sp_currA"));
        sp_currA->setMinimumSize(QSize(30, 0));
        sp_currA->setMaximumSize(QSize(30, 16777215));
        sp_currA->setFont(font2);
        sp_currA->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_currA->setMinimum(0);
        sp_currA->setMaximum(15);
        sp_currA->setValue(2);

        horizontalLayout_5->addWidget(sp_currA);

        horizontalSpacer_13 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_13);

        label_22 = new QLabel(gp_balCfgManu);
        label_22->setObjectName(QString::fromUtf8("label_22"));
        label_22->setFont(font2);

        horizontalLayout_5->addWidget(label_22);

        sp_timeA = new QSpinBox(gp_balCfgManu);
        sp_timeA->setObjectName(QString::fromUtf8("sp_timeA"));
        sp_timeA->setMinimumSize(QSize(30, 0));
        sp_timeA->setMaximumSize(QSize(40, 16777215));
        sp_timeA->setFont(font2);
        sp_timeA->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_timeA->setMinimum(1);
        sp_timeA->setMaximum(15);
        sp_timeA->setValue(4);

        horizontalLayout_5->addWidget(sp_timeA);

        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_7);


        verticalLayout_3->addLayout(horizontalLayout_5);

        horizontalLayout_16 = new QHBoxLayout();
        horizontalLayout_16->setSpacing(2);
        horizontalLayout_16->setObjectName(QString::fromUtf8("horizontalLayout_16"));
        label_32 = new QLabel(gp_balCfgManu);
        label_32->setObjectName(QString::fromUtf8("label_32"));
        label_32->setMinimumSize(QSize(77, 0));
        label_32->setFont(font2);

        horizontalLayout_16->addWidget(label_32);

        cb_dirB = new QComboBox(gp_balCfgManu);
        cb_dirB->addItem(QString());
        cb_dirB->addItem(QString());
        cb_dirB->setObjectName(QString::fromUtf8("cb_dirB"));
        cb_dirB->setFont(font2);

        horizontalLayout_16->addWidget(cb_dirB);

        horizontalSpacer_20 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_16->addItem(horizontalSpacer_20);

        label_33 = new QLabel(gp_balCfgManu);
        label_33->setObjectName(QString::fromUtf8("label_33"));
        label_33->setFont(font2);

        horizontalLayout_16->addWidget(label_33);

        sp_currB = new QSpinBox(gp_balCfgManu);
        sp_currB->setObjectName(QString::fromUtf8("sp_currB"));
        sp_currB->setMinimumSize(QSize(30, 0));
        sp_currB->setMaximumSize(QSize(30, 16777215));
        sp_currB->setFont(font2);
        sp_currB->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_currB->setMinimum(0);
        sp_currB->setMaximum(15);
        sp_currB->setValue(2);

        horizontalLayout_16->addWidget(sp_currB);

        horizontalSpacer_21 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_16->addItem(horizontalSpacer_21);

        label_34 = new QLabel(gp_balCfgManu);
        label_34->setObjectName(QString::fromUtf8("label_34"));
        label_34->setFont(font2);

        horizontalLayout_16->addWidget(label_34);

        sp_timeB = new QSpinBox(gp_balCfgManu);
        sp_timeB->setObjectName(QString::fromUtf8("sp_timeB"));
        sp_timeB->setMinimumSize(QSize(30, 0));
        sp_timeB->setMaximumSize(QSize(40, 16777215));
        sp_timeB->setFont(font2);
        sp_timeB->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_timeB->setMinimum(1);
        sp_timeB->setMaximum(15);
        sp_timeB->setValue(4);

        horizontalLayout_16->addWidget(sp_timeB);

        horizontalSpacer_15 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_16->addItem(horizontalSpacer_15);


        verticalLayout_3->addLayout(horizontalLayout_16);

        horizontalLayout_14 = new QHBoxLayout();
        horizontalLayout_14->setSpacing(2);
        horizontalLayout_14->setObjectName(QString::fromUtf8("horizontalLayout_14"));
        label_26 = new QLabel(gp_balCfgManu);
        label_26->setObjectName(QString::fromUtf8("label_26"));
        label_26->setMinimumSize(QSize(77, 0));
        label_26->setFont(font2);

        horizontalLayout_14->addWidget(label_26);

        cb_dirC = new QComboBox(gp_balCfgManu);
        cb_dirC->addItem(QString());
        cb_dirC->addItem(QString());
        cb_dirC->setObjectName(QString::fromUtf8("cb_dirC"));
        cb_dirC->setFont(font2);

        horizontalLayout_14->addWidget(cb_dirC);

        horizontalSpacer_16 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_14->addItem(horizontalSpacer_16);

        label_27 = new QLabel(gp_balCfgManu);
        label_27->setObjectName(QString::fromUtf8("label_27"));
        label_27->setFont(font2);

        horizontalLayout_14->addWidget(label_27);

        sp_currC = new QSpinBox(gp_balCfgManu);
        sp_currC->setObjectName(QString::fromUtf8("sp_currC"));
        sp_currC->setMinimumSize(QSize(30, 0));
        sp_currC->setMaximumSize(QSize(30, 16777215));
        sp_currC->setFont(font2);
        sp_currC->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_currC->setMinimum(0);
        sp_currC->setMaximum(15);
        sp_currC->setValue(2);

        horizontalLayout_14->addWidget(sp_currC);

        horizontalSpacer_17 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_14->addItem(horizontalSpacer_17);

        label_28 = new QLabel(gp_balCfgManu);
        label_28->setObjectName(QString::fromUtf8("label_28"));
        label_28->setFont(font2);

        horizontalLayout_14->addWidget(label_28);

        sp_timeC = new QSpinBox(gp_balCfgManu);
        sp_timeC->setObjectName(QString::fromUtf8("sp_timeC"));
        sp_timeC->setMinimumSize(QSize(30, 0));
        sp_timeC->setMaximumSize(QSize(40, 16777215));
        sp_timeC->setFont(font2);
        sp_timeC->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_timeC->setMinimum(1);
        sp_timeC->setMaximum(15);
        sp_timeC->setValue(4);

        horizontalLayout_14->addWidget(sp_timeC);

        horizontalSpacer_22 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_14->addItem(horizontalSpacer_22);


        verticalLayout_3->addLayout(horizontalLayout_14);

        horizontalLayout_15 = new QHBoxLayout();
        horizontalLayout_15->setSpacing(2);
        horizontalLayout_15->setObjectName(QString::fromUtf8("horizontalLayout_15"));
        label_29 = new QLabel(gp_balCfgManu);
        label_29->setObjectName(QString::fromUtf8("label_29"));
        label_29->setMinimumSize(QSize(77, 0));
        label_29->setFont(font2);

        horizontalLayout_15->addWidget(label_29);

        cb_dirD = new QComboBox(gp_balCfgManu);
        cb_dirD->addItem(QString());
        cb_dirD->addItem(QString());
        cb_dirD->setObjectName(QString::fromUtf8("cb_dirD"));
        cb_dirD->setFont(font2);

        horizontalLayout_15->addWidget(cb_dirD);

        horizontalSpacer_18 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_15->addItem(horizontalSpacer_18);

        label_30 = new QLabel(gp_balCfgManu);
        label_30->setObjectName(QString::fromUtf8("label_30"));
        label_30->setFont(font2);

        horizontalLayout_15->addWidget(label_30);

        sp_currD = new QSpinBox(gp_balCfgManu);
        sp_currD->setObjectName(QString::fromUtf8("sp_currD"));
        sp_currD->setMinimumSize(QSize(30, 0));
        sp_currD->setMaximumSize(QSize(30, 16777215));
        sp_currD->setFont(font2);
        sp_currD->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_currD->setMinimum(0);
        sp_currD->setMaximum(15);
        sp_currD->setValue(2);

        horizontalLayout_15->addWidget(sp_currD);

        horizontalSpacer_19 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_15->addItem(horizontalSpacer_19);

        label_31 = new QLabel(gp_balCfgManu);
        label_31->setObjectName(QString::fromUtf8("label_31"));
        label_31->setFont(font2);

        horizontalLayout_15->addWidget(label_31);

        sp_timeD = new QSpinBox(gp_balCfgManu);
        sp_timeD->setObjectName(QString::fromUtf8("sp_timeD"));
        sp_timeD->setMinimumSize(QSize(30, 0));
        sp_timeD->setMaximumSize(QSize(40, 16777215));
        sp_timeD->setFont(font2);
        sp_timeD->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_timeD->setMinimum(1);
        sp_timeD->setMaximum(15);
        sp_timeD->setValue(4);

        horizontalLayout_15->addWidget(sp_timeD);

        horizontalSpacer_23 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_15->addItem(horizontalSpacer_23);


        verticalLayout_3->addLayout(horizontalLayout_15);


        verticalLayout->addWidget(gp_balCfgManu);

        chk_balCfgAuto = new QCheckBox(groupBox_2);
        chk_balCfgAuto->setObjectName(QString::fromUtf8("chk_balCfgAuto"));
        chk_balCfgAuto->setFont(font);

        verticalLayout->addWidget(chk_balCfgAuto);

        gp_balCfgAuto = new QGroupBox(groupBox_2);
        gp_balCfgAuto->setObjectName(QString::fromUtf8("gp_balCfgAuto"));
        verticalLayout_8 = new QVBoxLayout(gp_balCfgAuto);
        verticalLayout_8->setSpacing(1);
        verticalLayout_8->setObjectName(QString::fromUtf8("verticalLayout_8"));
        verticalLayout_8->setContentsMargins(-1, 3, -1, 3);
        horizontalLayout_11 = new QHBoxLayout();
        horizontalLayout_11->setObjectName(QString::fromUtf8("horizontalLayout_11"));
        label_10 = new QLabel(gp_balCfgAuto);
        label_10->setObjectName(QString::fromUtf8("label_10"));
        label_10->setFont(font2);

        horizontalLayout_11->addWidget(label_10);

        sp_chgBmuId = new QSpinBox(gp_balCfgAuto);
        sp_chgBmuId->setObjectName(QString::fromUtf8("sp_chgBmuId"));
        sp_chgBmuId->setFont(font2);
        sp_chgBmuId->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_chgBmuId->setMaximum(32);

        horizontalLayout_11->addWidget(sp_chgBmuId);

        horizontalSpacer_8 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_11->addItem(horizontalSpacer_8);

        label_15 = new QLabel(gp_balCfgAuto);
        label_15->setObjectName(QString::fromUtf8("label_15"));
        label_15->setFont(font2);

        horizontalLayout_11->addWidget(label_15);

        sp_chgCellId = new QSpinBox(gp_balCfgAuto);
        sp_chgCellId->setObjectName(QString::fromUtf8("sp_chgCellId"));
        sp_chgCellId->setFont(font2);
        sp_chgCellId->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_chgCellId->setMinimum(1);

        horizontalLayout_11->addWidget(sp_chgCellId);

        horizontalSpacer_10 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_11->addItem(horizontalSpacer_10);

        label_18 = new QLabel(gp_balCfgAuto);
        label_18->setObjectName(QString::fromUtf8("label_18"));
        label_18->setFont(font2);

        horizontalLayout_11->addWidget(label_18);

        sp_chgCurr = new QSpinBox(gp_balCfgAuto);
        sp_chgCurr->setObjectName(QString::fromUtf8("sp_chgCurr"));
        sp_chgCurr->setFont(font2);
        sp_chgCurr->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_chgCurr->setMaximum(15);
        sp_chgCurr->setValue(1);

        horizontalLayout_11->addWidget(sp_chgCurr);

        horizontalSpacer_24 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_11->addItem(horizontalSpacer_24);


        verticalLayout_8->addLayout(horizontalLayout_11);

        horizontalLayout_12 = new QHBoxLayout();
        horizontalLayout_12->setObjectName(QString::fromUtf8("horizontalLayout_12"));
        label_14 = new QLabel(gp_balCfgAuto);
        label_14->setObjectName(QString::fromUtf8("label_14"));
        label_14->setFont(font2);

        horizontalLayout_12->addWidget(label_14);

        sp_dsgBmuId = new QSpinBox(gp_balCfgAuto);
        sp_dsgBmuId->setObjectName(QString::fromUtf8("sp_dsgBmuId"));
        sp_dsgBmuId->setFont(font2);
        sp_dsgBmuId->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_dsgBmuId->setMaximum(32);

        horizontalLayout_12->addWidget(sp_dsgBmuId);

        horizontalSpacer_9 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_12->addItem(horizontalSpacer_9);

        label_17 = new QLabel(gp_balCfgAuto);
        label_17->setObjectName(QString::fromUtf8("label_17"));
        label_17->setFont(font2);

        horizontalLayout_12->addWidget(label_17);

        sp_dsgCellId = new QSpinBox(gp_balCfgAuto);
        sp_dsgCellId->setObjectName(QString::fromUtf8("sp_dsgCellId"));
        sp_dsgCellId->setFont(font2);
        sp_dsgCellId->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_dsgCellId->setMinimum(1);
        sp_dsgCellId->setValue(2);

        horizontalLayout_12->addWidget(sp_dsgCellId);

        horizontalSpacer_11 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_12->addItem(horizontalSpacer_11);

        label_19 = new QLabel(gp_balCfgAuto);
        label_19->setObjectName(QString::fromUtf8("label_19"));
        label_19->setFont(font2);

        horizontalLayout_12->addWidget(label_19);

        sp_dsgCurr = new QSpinBox(gp_balCfgAuto);
        sp_dsgCurr->setObjectName(QString::fromUtf8("sp_dsgCurr"));
        sp_dsgCurr->setFont(font2);
        sp_dsgCurr->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_dsgCurr->setMaximum(15);
        sp_dsgCurr->setValue(1);

        horizontalLayout_12->addWidget(sp_dsgCurr);

        horizontalSpacer_25 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_12->addItem(horizontalSpacer_25);


        verticalLayout_8->addLayout(horizontalLayout_12);

        horizontalLayout_13 = new QHBoxLayout();
        horizontalLayout_13->setObjectName(QString::fromUtf8("horizontalLayout_13"));
        label_23 = new QLabel(gp_balCfgAuto);
        label_23->setObjectName(QString::fromUtf8("label_23"));
        label_23->setFont(font2);

        horizontalLayout_13->addWidget(label_23);

        sp_AutoBalTime = new QSpinBox(gp_balCfgAuto);
        sp_AutoBalTime->setObjectName(QString::fromUtf8("sp_AutoBalTime"));
        sp_AutoBalTime->setFont(font2);
        sp_AutoBalTime->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_AutoBalTime->setMinimum(1);
        sp_AutoBalTime->setMaximum(15);

        horizontalLayout_13->addWidget(sp_AutoBalTime);

        horizontalSpacer_14 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_13->addItem(horizontalSpacer_14);


        verticalLayout_8->addLayout(horizontalLayout_13);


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
        verticalLayout_2->setSpacing(1);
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
        verticalLayout_6->setSpacing(1);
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

        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        chk_chAl = new QCheckBox(gp_loopChange);
        chk_chAl->setObjectName(QString::fromUtf8("chk_chAl"));

        horizontalLayout_9->addWidget(chk_chAl);

        horizontalSpacer_26 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_9->addItem(horizontalSpacer_26);

        label_4 = new QLabel(gp_loopChange);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout_9->addWidget(label_4);

        sp_chAl1 = new QSpinBox(gp_loopChange);
        sp_chAl1->setObjectName(QString::fromUtf8("sp_chAl1"));
        sp_chAl1->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_chAl1->setMinimum(1);

        horizontalLayout_9->addWidget(sp_chAl1);

        horizontalSpacer_27 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_9->addItem(horizontalSpacer_27);

        label_5 = new QLabel(gp_loopChange);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        horizontalLayout_9->addWidget(label_5);

        sp_chAl2 = new QSpinBox(gp_loopChange);
        sp_chAl2->setObjectName(QString::fromUtf8("sp_chAl2"));
        sp_chAl2->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_chAl2->setMinimum(1);
        sp_chAl2->setValue(2);

        horizontalLayout_9->addWidget(sp_chAl2);


        verticalLayout_6->addLayout(horizontalLayout_9);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        chk_dsgchgReverse = new QCheckBox(gp_loopChange);
        chk_dsgchgReverse->setObjectName(QString::fromUtf8("chk_dsgchgReverse"));

        horizontalLayout_3->addWidget(chk_dsgchgReverse);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_3);


        verticalLayout_6->addLayout(horizontalLayout_3);


        verticalLayout_4->addWidget(gp_loopChange);


        verticalLayout->addWidget(gp_balCfgLoop);


        verticalLayout_5->addWidget(groupBox_2);

        groupBox_6 = new QGroupBox(frmBalanceBox_W);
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

        btn_expend = new QPushButton(frmBalanceBox_W);
        btn_expend->setObjectName(QString::fromUtf8("btn_expend"));
        QSizePolicy sizePolicy2(QSizePolicy::Minimum, QSizePolicy::MinimumExpanding);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(btn_expend->sizePolicy().hasHeightForWidth());
        btn_expend->setSizePolicy(sizePolicy2);
        btn_expend->setMaximumSize(QSize(20, 16777215));

        horizontalLayout_6->addWidget(btn_expend);

        cmdOutput = new QTextEdit(frmBalanceBox_W);
        cmdOutput->setObjectName(QString::fromUtf8("cmdOutput"));
        QSizePolicy sizePolicy3(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(cmdOutput->sizePolicy().hasHeightForWidth());
        cmdOutput->setSizePolicy(sizePolicy3);
        cmdOutput->setMinimumSize(QSize(400, 0));
        QFont font3;
        font3.setFamily(QString::fromUtf8("\351\273\221\344\275\223"));
        font3.setKerning(false);
        cmdOutput->setFont(font3);
        cmdOutput->setReadOnly(true);

        horizontalLayout_6->addWidget(cmdOutput);


        retranslateUi(frmBalanceBox_W);

        cb_dirA->setCurrentIndex(1);
        cb_dirB->setCurrentIndex(1);
        cb_dirC->setCurrentIndex(1);
        cb_dirD->setCurrentIndex(1);
        btn_BalStop->setDefault(false);


        QMetaObject::connectSlotsByName(frmBalanceBox_W);
    } // setupUi

    void retranslateUi(QDialog *frmBalanceBox_W)
    {
        groupBox_2->setTitle(QCoreApplication::translate("frmBalanceBox_W", "\345\235\207\350\241\241\346\226\271\346\241\210\351\205\215\347\275\256", nullptr));
        label_12->setText(QCoreApplication::translate("frmBalanceBox_W", "\345\213\276\351\200\211\351\200\211\351\241\271 \346\211\223\345\274\200\351\205\215\347\275\256\350\217\234\345\215\225", nullptr));
        chk_keepTop->setText(QCoreApplication::translate("frmBalanceBox_W", "\347\275\256\351\241\266\347\252\227\345\217\243", nullptr));
        chk_balCfgManu->setText(QCoreApplication::translate("frmBalanceBox_W", "\346\211\213\345\212\250\345\235\207\350\241\241", nullptr));
        gp_balCfgManu->setTitle(QCoreApplication::translate("frmBalanceBox_W", "\346\211\213\345\212\250\345\235\207\350\241\241\351\205\215\347\275\256", nullptr));
        label_20->setText(QCoreApplication::translate("frmBalanceBox_W", "A- \347\224\265\346\265\201\346\226\271\345\220\221\357\274\232", nullptr));
        cb_dirA->setItemText(0, QCoreApplication::translate("frmBalanceBox_W", "\346\224\276\347\224\265", nullptr));
        cb_dirA->setItemText(1, QCoreApplication::translate("frmBalanceBox_W", "\345\205\205\347\224\265", nullptr));

        label_21->setText(QCoreApplication::translate("frmBalanceBox_W", "\347\224\265\346\265\201\345\244\247\345\260\217\357\274\232", nullptr));
        sp_currA->setSuffix(QCoreApplication::translate("frmBalanceBox_W", "A", nullptr));
        label_22->setText(QCoreApplication::translate("frmBalanceBox_W", "\345\235\207\350\241\241\346\227\266\351\227\264\357\274\232", nullptr));
        sp_timeA->setSuffix(QCoreApplication::translate("frmBalanceBox_W", "\347\247\222", nullptr));
        label_32->setText(QCoreApplication::translate("frmBalanceBox_W", "B- \347\224\265\346\265\201\346\226\271\345\220\221\357\274\232", nullptr));
        cb_dirB->setItemText(0, QCoreApplication::translate("frmBalanceBox_W", "\346\224\276\347\224\265", nullptr));
        cb_dirB->setItemText(1, QCoreApplication::translate("frmBalanceBox_W", "\345\205\205\347\224\265", nullptr));

        label_33->setText(QCoreApplication::translate("frmBalanceBox_W", "\347\224\265\346\265\201\345\244\247\345\260\217\357\274\232", nullptr));
        sp_currB->setSuffix(QCoreApplication::translate("frmBalanceBox_W", "A", nullptr));
        label_34->setText(QCoreApplication::translate("frmBalanceBox_W", "\345\235\207\350\241\241\346\227\266\351\227\264\357\274\232", nullptr));
        sp_timeB->setSuffix(QCoreApplication::translate("frmBalanceBox_W", "\347\247\222", nullptr));
        label_26->setText(QCoreApplication::translate("frmBalanceBox_W", "C- \347\224\265\346\265\201\346\226\271\345\220\221\357\274\232", nullptr));
        cb_dirC->setItemText(0, QCoreApplication::translate("frmBalanceBox_W", "\346\224\276\347\224\265", nullptr));
        cb_dirC->setItemText(1, QCoreApplication::translate("frmBalanceBox_W", "\345\205\205\347\224\265", nullptr));

        label_27->setText(QCoreApplication::translate("frmBalanceBox_W", "\347\224\265\346\265\201\345\244\247\345\260\217\357\274\232", nullptr));
        sp_currC->setSuffix(QCoreApplication::translate("frmBalanceBox_W", "A", nullptr));
        label_28->setText(QCoreApplication::translate("frmBalanceBox_W", "\345\235\207\350\241\241\346\227\266\351\227\264\357\274\232", nullptr));
        sp_timeC->setSuffix(QCoreApplication::translate("frmBalanceBox_W", "\347\247\222", nullptr));
        label_29->setText(QCoreApplication::translate("frmBalanceBox_W", "D- \347\224\265\346\265\201\346\226\271\345\220\221\357\274\232", nullptr));
        cb_dirD->setItemText(0, QCoreApplication::translate("frmBalanceBox_W", "\346\224\276\347\224\265", nullptr));
        cb_dirD->setItemText(1, QCoreApplication::translate("frmBalanceBox_W", "\345\205\205\347\224\265", nullptr));

        label_30->setText(QCoreApplication::translate("frmBalanceBox_W", "\347\224\265\346\265\201\345\244\247\345\260\217\357\274\232", nullptr));
        sp_currD->setSuffix(QCoreApplication::translate("frmBalanceBox_W", "A", nullptr));
        label_31->setText(QCoreApplication::translate("frmBalanceBox_W", "\345\235\207\350\241\241\346\227\266\351\227\264\357\274\232", nullptr));
        sp_timeD->setSuffix(QCoreApplication::translate("frmBalanceBox_W", "\347\247\222", nullptr));
        chk_balCfgAuto->setText(QCoreApplication::translate("frmBalanceBox_W", "\350\207\252\345\212\250\345\235\207\350\241\241", nullptr));
        gp_balCfgAuto->setTitle(QCoreApplication::translate("frmBalanceBox_W", "\350\207\252\345\212\250\345\235\207\350\241\241\351\205\215\347\275\256", nullptr));
        label_10->setText(QCoreApplication::translate("frmBalanceBox_W", "\345\205\205\347\224\265BMUid\357\274\232", nullptr));
        label_15->setText(QCoreApplication::translate("frmBalanceBox_W", "\345\205\205\347\224\265CELL\357\274\232", nullptr));
        label_18->setText(QCoreApplication::translate("frmBalanceBox_W", "\345\205\205\347\224\265\347\224\265\346\265\201\357\274\232", nullptr));
        sp_chgCurr->setSuffix(QCoreApplication::translate("frmBalanceBox_W", "A", nullptr));
        sp_chgCurr->setPrefix(QString());
        label_14->setText(QCoreApplication::translate("frmBalanceBox_W", "\346\224\276\347\224\265BMUid\357\274\232", nullptr));
        label_17->setText(QCoreApplication::translate("frmBalanceBox_W", "\346\224\276\347\224\265CELL\357\274\232", nullptr));
        label_19->setText(QCoreApplication::translate("frmBalanceBox_W", "\346\224\276\347\224\265\347\224\265\346\265\201\357\274\232", nullptr));
        sp_dsgCurr->setSuffix(QCoreApplication::translate("frmBalanceBox_W", "A", nullptr));
        sp_dsgCurr->setPrefix(QString());
        label_23->setText(QCoreApplication::translate("frmBalanceBox_W", "\345\235\207\350\241\241\346\227\266\351\227\264\357\274\232", nullptr));
        sp_AutoBalTime->setSuffix(QCoreApplication::translate("frmBalanceBox_W", "\347\247\222", nullptr));
        chk_balCfgLoop->setText(QCoreApplication::translate("frmBalanceBox_W", "\345\276\252\347\216\257\346\211\247\350\241\214\345\235\207\350\241\241\346\214\207\344\273\244(\344\270\215\345\220\257\347\224\250\346\227\266\345\217\252\344\274\232\345\217\221\351\200\201\344\270\200\347\273\204\345\221\275\344\273\244\357\274\214\351\234\200\350\246\201\346\211\213\345\212\250\346\216\247\345\210\266\347\273\223\346\235\237)", nullptr));
        gp_balCfgLoop->setTitle(QCoreApplication::translate("frmBalanceBox_W", "\345\276\252\347\216\257\346\235\241\344\273\266", nullptr));
        chk_AutoLoop->setText(QCoreApplication::translate("frmBalanceBox_W", "\350\207\252\345\212\250\345\276\252\347\216\257", nullptr));
        label_3->setText(QCoreApplication::translate("frmBalanceBox_W", "\346\243\200\346\265\213\346\250\241\345\274\217STOP\345\260\261\345\217\221\351\200\201\345\221\275\344\273\244\357\274\214\346\234\200\345\260\217\351\227\264\351\232\2242\347\247\222,\351\234\200\346\211\213\345\212\250\345\201\234\346\255\242", nullptr));
        gp_loopTime->setTitle(QCoreApplication::translate("frmBalanceBox_W", "\351\235\236\350\207\252\345\212\250\345\276\252\347\216\257-\346\227\266\351\227\264\351\205\215\347\275\256", nullptr));
        label_2->setText(QCoreApplication::translate("frmBalanceBox_W", "\346\214\207\344\273\244\346\211\247\350\241\214\346\254\241\346\225\260\357\274\232", nullptr));
        btn_setMaxCnt->setText(QCoreApplication::translate("frmBalanceBox_W", "Max", nullptr));
        label->setText(QCoreApplication::translate("frmBalanceBox_W", "\346\214\207\344\273\244\344\270\213\345\217\221\351\227\264\351\232\224\357\274\232", nullptr));
#if QT_CONFIG(tooltip)
        sp_gapTime->setToolTip(QCoreApplication::translate("frmBalanceBox_W", "\347\262\276\345\272\2460.5", nullptr));
#endif // QT_CONFIG(tooltip)
        sp_gapTime->setSuffix(QCoreApplication::translate("frmBalanceBox_W", "S", nullptr));
        lb_stopTime->setText(QCoreApplication::translate("frmBalanceBox_W", "\345\211\251\344\275\231\346\227\266\351\225\277\357\274\23210S", nullptr));
        chk_loopChange->setText(QCoreApplication::translate("frmBalanceBox_W", "\345\235\207\350\241\241\345\274\200\345\220\257\347\232\204\351\200\211\346\213\251\345\217\230\345\214\226", nullptr));
        gp_loopChange->setTitle(QCoreApplication::translate("frmBalanceBox_W", "\346\250\241\347\273\204\345\206\205\351\200\232\351\201\223\345\217\230\345\214\226\351\205\215\347\275\256", nullptr));
        chk_chInc->setText(QCoreApplication::translate("frmBalanceBox_W", "\346\250\241\347\273\204\345\206\205\350\207\252\345\242\236", nullptr));
        label_8->setText(QCoreApplication::translate("frmBalanceBox_W", "\350\207\252\345\242\236\346\225\260\344\270\272\357\274\232", nullptr));
        label_9->setText(QString());
        chk_chAl->setText(QCoreApplication::translate("frmBalanceBox_W", "\351\200\232\351\201\223\344\272\244\346\233\277", nullptr));
        label_4->setText(QCoreApplication::translate("frmBalanceBox_W", "\347\254\254\344\270\200\347\273\204\351\200\232\351\201\223\345\206\205\345\272\217\345\217\267\357\274\232", nullptr));
        label_5->setText(QCoreApplication::translate("frmBalanceBox_W", "\347\254\254\344\272\214\347\273\204\351\200\232\351\201\223\345\206\205\345\272\217\345\217\267\357\274\232", nullptr));
        chk_dsgchgReverse->setText(QCoreApplication::translate("frmBalanceBox_W", "\345\205\205\346\224\276\347\224\265\345\217\215\350\275\254", nullptr));
        groupBox_6->setTitle(QCoreApplication::translate("frmBalanceBox_W", "\345\235\207\350\241\241\346\214\207\344\273\244\346\211\247\350\241\214", nullptr));
        btn_BalStart->setText(QCoreApplication::translate("frmBalanceBox_W", "\345\220\257\345\212\250\345\235\207\350\241\241", nullptr));
        btn_BalStop->setText(QCoreApplication::translate("frmBalanceBox_W", "\345\201\234\346\255\242\345\235\207\350\241\241", nullptr));
        btn_expend->setText(QCoreApplication::translate("frmBalanceBox_W", ">", nullptr));
        (void)frmBalanceBox_W;
    } // retranslateUi

};

namespace Ui {
    class frmBalanceBox_W: public Ui_frmBalanceBox_W {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMBALANCEBOX_W_H
