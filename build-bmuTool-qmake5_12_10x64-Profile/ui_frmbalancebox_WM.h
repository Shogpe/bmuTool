/********************************************************************************
** Form generated from reading UI file 'frmbalancebox_WM.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMBALANCEBOX_WM_H
#define UI_FRMBALANCEBOX_WM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmBalanceBox_WM
{
public:
    QVBoxLayout *verticalLayout_14;
    QGroupBox *groupBox;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout_8;
    QLabel *label_4;
    QComboBox *cbMode;
    QSpacerItem *horizontalSpacer;
    QCheckBox *chk_keepTop;
    QHBoxLayout *horizontalLayout_11;
    QPushButton *btnMode;
    QGroupBox *gb_DoScriptCmd;
    QHBoxLayout *horizontalLayout_19;
    QHBoxLayout *horizontalLayout_12;
    QLabel *label_27;
    QSpinBox *spb_CmdDoCount;
    QLabel *label_26;
    QLineEdit *le_DoCmdInterval;
    QCheckBox *cb_CHInc;
    QCheckBox *cb_CHDec;
    QCheckBox *cb_Parity_Enabled;
    QPushButton *pB_StartDoCmd;
    QGroupBox *gManual;
    QVBoxLayout *verticalLayout_4;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label;
    QSpinBox *CellID;
    QSplitter *splitter_2;
    QWidget *layoutWidget2;
    QVBoxLayout *verticalLayout;
    QLabel *label_20;
    QCheckBox *cb_Even_Odd_Manual;
    QCheckBox *cb_manual_AllSelect;
    QGroupBox *gb_Manual_Channel;
    QGridLayout *gridLayout_2;
    QCheckBox *cb16_17;
    QCheckBox *cb16_7;
    QCheckBox *cb16_19;
    QCheckBox *cb16_20;
    QCheckBox *cb16_21;
    QCheckBox *cb16_22;
    QCheckBox *cb16_23;
    QCheckBox *cb16_24;
    QCheckBox *cb16_25;
    QCheckBox *cb16_26;
    QCheckBox *cb16_27;
    QCheckBox *cb16_28;
    QCheckBox *cb16_29;
    QCheckBox *cb16_30;
    QCheckBox *cb16_31;
    QCheckBox *cb16_32;
    QHBoxLayout *horizontalLayout_6;
    QComboBox *cbDirection;
    QDoubleSpinBox *doubleI;
    QSpinBox *time;
    QVBoxLayout *verticalLayout_13;
    QHBoxLayout *horizontalLayout_7;
    QGroupBox *gb_man_waterA;
    QVBoxLayout *verticalLayout_8;
    QDoubleSpinBox *dsp_man_moduleA_Chl;
    QComboBox *cb_man_moduleA_dir;
    QDoubleSpinBox *dsp_man_moduleA_Cur;
    QSpinBox *cb_man_timeA_water;
    QGroupBox *gb_man_waterB;
    QVBoxLayout *verticalLayout_10;
    QDoubleSpinBox *dsp_man_moduleB_Chl;
    QComboBox *cb_man_moduleB_dir;
    QDoubleSpinBox *dsp_man_moduleB_Cur;
    QSpinBox *cb_man_timeB_water;
    QGroupBox *gb_man_waterC;
    QVBoxLayout *verticalLayout_11;
    QDoubleSpinBox *dsp_man_moduleC_Chl;
    QComboBox *cb_man_moduleC_dir;
    QDoubleSpinBox *dsp_man_moduleC_Cur;
    QSpinBox *cb_man_timeC_water;
    QGroupBox *gb_man_waterD;
    QVBoxLayout *verticalLayout_12;
    QDoubleSpinBox *dsp_man_moduleD_Chl;
    QComboBox *cb_man_moduleD_dir;
    QDoubleSpinBox *dsp_man_moduleD_Cur;
    QSpinBox *cb_man_timeD_water;
    QPushButton *btnManually;
    QGroupBox *gForce;
    QHBoxLayout *horizontalLayout_3;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout;
    QLabel *label_21;
    QSpinBox *sb_Force_IValue_WM;
    QLabel *label_6;
    QDoubleSpinBox *dsb_Force_TargetVolt_WM;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *btnForce;
    QGroupBox *gAuto;
    QVBoxLayout *verticalLayout_7;
    QHBoxLayout *Layout_Auto_M;
    QComboBox *cb_auto_dir_M;
    QLabel *label_22;
    QSpinBox *sb_Auto_IValue_M;
    QLabel *label_24;
    QDoubleSpinBox *dsb_Auto_TargetVolt_M;
    QLabel *label_25;
    QSpinBox *sb_auto_coldtime_M;
    QSplitter *splitter_Auto_ChlSeclect_M;
    QWidget *layoutWidget5;
    QVBoxLayout *verticalLayout_5;
    QLabel *label_23;
    QCheckBox *cb_Even_Odd_Auto;
    QCheckBox *cb_auto_AllSelect;
    QGroupBox *gb_Auto_ChannelSelect_M;
    QGridLayout *gridLayout_3;
    QCheckBox *cb16_44;
    QCheckBox *cb16_41;
    QCheckBox *cb16_33;
    QCheckBox *cb16_36;
    QCheckBox *cb16_40;
    QCheckBox *cb16_42;
    QCheckBox *cb16_39;
    QCheckBox *cb16_47;
    QCheckBox *cb16_34;
    QCheckBox *cb16_35;
    QCheckBox *cb16_43;
    QCheckBox *cb16_48;
    QCheckBox *cb16_38;
    QCheckBox *cb16_37;
    QCheckBox *cb16_46;
    QCheckBox *cb16_45;
    QGroupBox *auto_1;
    QHBoxLayout *horizontalLayout_13;
    QLabel *label_7;
    QDoubleSpinBox *chgUID_1;
    QDoubleSpinBox *chgCID_1;
    QDoubleSpinBox *setI_1_CHg;
    QLabel *label_9;
    QDoubleSpinBox *dischgUID_1;
    QDoubleSpinBox *dischgCID_1;
    QDoubleSpinBox *setI_1_DisCHg;
    QDoubleSpinBox *setTime_1;
    QGroupBox *auto_2;
    QHBoxLayout *horizontalLayout_14;
    QLabel *label_8;
    QDoubleSpinBox *chgUID_2;
    QDoubleSpinBox *chgCID_2;
    QLabel *label_10;
    QDoubleSpinBox *dischgUID_2;
    QDoubleSpinBox *dischgCID_2;
    QDoubleSpinBox *setI_2;
    QDoubleSpinBox *setTime_2;
    QGroupBox *auto_3;
    QHBoxLayout *horizontalLayout_16;
    QLabel *label_11;
    QDoubleSpinBox *chgUID_3;
    QDoubleSpinBox *chgCID_3;
    QLabel *label_12;
    QDoubleSpinBox *dischgUID_3;
    QDoubleSpinBox *dischgCID_3;
    QDoubleSpinBox *setI_3;
    QDoubleSpinBox *setTime_3;
    QGroupBox *auto_4;
    QHBoxLayout *horizontalLayout_17;
    QLabel *label_13;
    QDoubleSpinBox *chgUID_4;
    QDoubleSpinBox *chgCID_4;
    QLabel *label_14;
    QDoubleSpinBox *dischgUID_4;
    QDoubleSpinBox *dischgCID_4;
    QDoubleSpinBox *setI_4;
    QDoubleSpinBox *setTime_4;
    QGroupBox *auto_5;
    QHBoxLayout *horizontalLayout_18;
    QLabel *label_15;
    QDoubleSpinBox *chgUID_5;
    QDoubleSpinBox *chgCID_5;
    QLabel *label_16;
    QDoubleSpinBox *dischgUID_5;
    QDoubleSpinBox *dischgCID_5;
    QDoubleSpinBox *setI_5;
    QDoubleSpinBox *setTime_5;
    QPushButton *btnAuto;
    QGroupBox *gManual_Loop;
    QVBoxLayout *verticalLayout_9;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_17;
    QSpinBox *BmuID_Loop;
    QLabel *label_19;
    QSpinBox *Sb_LoopCount;
    QLabel *label_18;
    QLineEdit *le_loopInterval;
    QSplitter *splitter;
    QWidget *layoutWidget6;
    QVBoxLayout *verticalLayout_6;
    QLabel *label_2;
    QCheckBox *cb_loop_AllSelect;
    QGroupBox *groupBox_loopChl;
    QGridLayout *gridLayout;
    QCheckBox *cb16_10;
    QCheckBox *cb16_2;
    QCheckBox *cb16_4;
    QCheckBox *cb16_3;
    QCheckBox *cb16_14;
    QCheckBox *cb16_15;
    QCheckBox *cb16_9;
    QCheckBox *cb16_5;
    QCheckBox *cb16_11;
    QCheckBox *cb16_6;
    QCheckBox *cb16_12;
    QCheckBox *cb16_16;
    QCheckBox *cb16;
    QCheckBox *cb16_8;
    QCheckBox *cb16_18;
    QCheckBox *cb16_13;
    QHBoxLayout *horizontalLayout_15;
    QComboBox *cbDirection_loop;
    QDoubleSpinBox *cb_curLoop;
    QSpinBox *cbtime_loop;
    QHBoxLayout *horizontalLayout_10;
    QPushButton *btnManually_AlternateLoop;
    QPushButton *btnManually_loop;

    void setupUi(QDialog *frmBalanceBox_WM)
    {
        if (frmBalanceBox_WM->objectName().isEmpty())
            frmBalanceBox_WM->setObjectName(QString::fromUtf8("frmBalanceBox_WM"));
        frmBalanceBox_WM->setWindowModality(Qt::ApplicationModal);
        frmBalanceBox_WM->resize(584, 1066);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(frmBalanceBox_WM->sizePolicy().hasHeightForWidth());
        frmBalanceBox_WM->setSizePolicy(sizePolicy);
        verticalLayout_14 = new QVBoxLayout(frmBalanceBox_WM);
        verticalLayout_14->setSpacing(0);
        verticalLayout_14->setObjectName(QString::fromUtf8("verticalLayout_14"));
        verticalLayout_14->setContentsMargins(0, 0, 0, 0);
        groupBox = new QGroupBox(frmBalanceBox_WM);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        sizePolicy.setHeightForWidth(groupBox->sizePolicy().hasHeightForWidth());
        groupBox->setSizePolicy(sizePolicy);
        QFont font;
        font.setPointSize(1);
        groupBox->setFont(font);
        groupBox->setStyleSheet(QString::fromUtf8("#groupBox{border:none}"));
        groupBox->setFlat(false);
        groupBox->setCheckable(false);
        verticalLayout_3 = new QVBoxLayout(groupBox);
        verticalLayout_3->setSpacing(6);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_3->setContentsMargins(2, 2, 2, 7);
        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        label_4 = new QLabel(groupBox);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout_8->addWidget(label_4);

        cbMode = new QComboBox(groupBox);
        cbMode->setObjectName(QString::fromUtf8("cbMode"));

        horizontalLayout_8->addWidget(cbMode);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer);

        chk_keepTop = new QCheckBox(groupBox);
        chk_keepTop->setObjectName(QString::fromUtf8("chk_keepTop"));

        horizontalLayout_8->addWidget(chk_keepTop);


        verticalLayout_3->addLayout(horizontalLayout_8);

        horizontalLayout_11 = new QHBoxLayout();
        horizontalLayout_11->setSpacing(0);
        horizontalLayout_11->setObjectName(QString::fromUtf8("horizontalLayout_11"));
        horizontalLayout_11->setContentsMargins(0, 0, 0, 0);
        btnMode = new QPushButton(groupBox);
        btnMode->setObjectName(QString::fromUtf8("btnMode"));

        horizontalLayout_11->addWidget(btnMode);


        verticalLayout_3->addLayout(horizontalLayout_11);

        gb_DoScriptCmd = new QGroupBox(groupBox);
        gb_DoScriptCmd->setObjectName(QString::fromUtf8("gb_DoScriptCmd"));
        horizontalLayout_19 = new QHBoxLayout(gb_DoScriptCmd);
        horizontalLayout_19->setSpacing(0);
        horizontalLayout_19->setObjectName(QString::fromUtf8("horizontalLayout_19"));
        horizontalLayout_19->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_12 = new QHBoxLayout();
        horizontalLayout_12->setSpacing(6);
        horizontalLayout_12->setObjectName(QString::fromUtf8("horizontalLayout_12"));
        label_27 = new QLabel(gb_DoScriptCmd);
        label_27->setObjectName(QString::fromUtf8("label_27"));

        horizontalLayout_12->addWidget(label_27);

        spb_CmdDoCount = new QSpinBox(gb_DoScriptCmd);
        spb_CmdDoCount->setObjectName(QString::fromUtf8("spb_CmdDoCount"));
        QSizePolicy sizePolicy1(QSizePolicy::Minimum, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(spb_CmdDoCount->sizePolicy().hasHeightForWidth());
        spb_CmdDoCount->setSizePolicy(sizePolicy1);
        spb_CmdDoCount->setMaximum(1000);
        spb_CmdDoCount->setValue(13);

        horizontalLayout_12->addWidget(spb_CmdDoCount);

        label_26 = new QLabel(gb_DoScriptCmd);
        label_26->setObjectName(QString::fromUtf8("label_26"));

        horizontalLayout_12->addWidget(label_26);

        le_DoCmdInterval = new QLineEdit(gb_DoScriptCmd);
        le_DoCmdInterval->setObjectName(QString::fromUtf8("le_DoCmdInterval"));
        le_DoCmdInterval->setMaximumSize(QSize(100, 16777215));
        le_DoCmdInterval->setReadOnly(false);

        horizontalLayout_12->addWidget(le_DoCmdInterval);

        cb_CHInc = new QCheckBox(gb_DoScriptCmd);
        cb_CHInc->setObjectName(QString::fromUtf8("cb_CHInc"));
        QSizePolicy sizePolicy2(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(cb_CHInc->sizePolicy().hasHeightForWidth());
        cb_CHInc->setSizePolicy(sizePolicy2);

        horizontalLayout_12->addWidget(cb_CHInc);

        cb_CHDec = new QCheckBox(gb_DoScriptCmd);
        cb_CHDec->setObjectName(QString::fromUtf8("cb_CHDec"));
        sizePolicy2.setHeightForWidth(cb_CHDec->sizePolicy().hasHeightForWidth());
        cb_CHDec->setSizePolicy(sizePolicy2);

        horizontalLayout_12->addWidget(cb_CHDec);

        cb_Parity_Enabled = new QCheckBox(gb_DoScriptCmd);
        cb_Parity_Enabled->setObjectName(QString::fromUtf8("cb_Parity_Enabled"));
        sizePolicy2.setHeightForWidth(cb_Parity_Enabled->sizePolicy().hasHeightForWidth());
        cb_Parity_Enabled->setSizePolicy(sizePolicy2);

        horizontalLayout_12->addWidget(cb_Parity_Enabled);

        pB_StartDoCmd = new QPushButton(gb_DoScriptCmd);
        pB_StartDoCmd->setObjectName(QString::fromUtf8("pB_StartDoCmd"));

        horizontalLayout_12->addWidget(pB_StartDoCmd);


        horizontalLayout_19->addLayout(horizontalLayout_12);


        verticalLayout_3->addWidget(gb_DoScriptCmd);

        gManual = new QGroupBox(groupBox);
        gManual->setObjectName(QString::fromUtf8("gManual"));
        sizePolicy.setHeightForWidth(gManual->sizePolicy().hasHeightForWidth());
        gManual->setSizePolicy(sizePolicy);
        verticalLayout_4 = new QVBoxLayout(gManual);
        verticalLayout_4->setSpacing(0);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        verticalLayout_4->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label = new QLabel(gManual);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout_5->addWidget(label);

        CellID = new QSpinBox(gManual);
        CellID->setObjectName(QString::fromUtf8("CellID"));
        sizePolicy1.setHeightForWidth(CellID->sizePolicy().hasHeightForWidth());
        CellID->setSizePolicy(sizePolicy1);
        CellID->setValue(1);

        horizontalLayout_5->addWidget(CellID);


        verticalLayout_4->addLayout(horizontalLayout_5);

        splitter_2 = new QSplitter(gManual);
        splitter_2->setObjectName(QString::fromUtf8("splitter_2"));
        splitter_2->setOrientation(Qt::Horizontal);
        layoutWidget2 = new QWidget(splitter_2);
        layoutWidget2->setObjectName(QString::fromUtf8("layoutWidget2"));
        verticalLayout = new QVBoxLayout(layoutWidget2);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 6, 0, 6);
        label_20 = new QLabel(layoutWidget2);
        label_20->setObjectName(QString::fromUtf8("label_20"));

        verticalLayout->addWidget(label_20);

        cb_Even_Odd_Manual = new QCheckBox(layoutWidget2);
        cb_Even_Odd_Manual->setObjectName(QString::fromUtf8("cb_Even_Odd_Manual"));

        verticalLayout->addWidget(cb_Even_Odd_Manual);

        cb_manual_AllSelect = new QCheckBox(layoutWidget2);
        cb_manual_AllSelect->setObjectName(QString::fromUtf8("cb_manual_AllSelect"));

        verticalLayout->addWidget(cb_manual_AllSelect);

        splitter_2->addWidget(layoutWidget2);
        gb_Manual_Channel = new QGroupBox(splitter_2);
        gb_Manual_Channel->setObjectName(QString::fromUtf8("gb_Manual_Channel"));
        gridLayout_2 = new QGridLayout(gb_Manual_Channel);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        cb16_17 = new QCheckBox(gb_Manual_Channel);
        cb16_17->setObjectName(QString::fromUtf8("cb16_17"));

        gridLayout_2->addWidget(cb16_17, 1, 0, 1, 1);

        cb16_7 = new QCheckBox(gb_Manual_Channel);
        cb16_7->setObjectName(QString::fromUtf8("cb16_7"));

        gridLayout_2->addWidget(cb16_7, 0, 5, 1, 1);

        cb16_19 = new QCheckBox(gb_Manual_Channel);
        cb16_19->setObjectName(QString::fromUtf8("cb16_19"));

        gridLayout_2->addWidget(cb16_19, 0, 4, 1, 1);

        cb16_20 = new QCheckBox(gb_Manual_Channel);
        cb16_20->setObjectName(QString::fromUtf8("cb16_20"));

        gridLayout_2->addWidget(cb16_20, 0, 0, 1, 1);

        cb16_21 = new QCheckBox(gb_Manual_Channel);
        cb16_21->setObjectName(QString::fromUtf8("cb16_21"));

        gridLayout_2->addWidget(cb16_21, 1, 5, 1, 1);

        cb16_22 = new QCheckBox(gb_Manual_Channel);
        cb16_22->setObjectName(QString::fromUtf8("cb16_22"));

        gridLayout_2->addWidget(cb16_22, 1, 6, 1, 1);

        cb16_23 = new QCheckBox(gb_Manual_Channel);
        cb16_23->setObjectName(QString::fromUtf8("cb16_23"));

        gridLayout_2->addWidget(cb16_23, 1, 2, 1, 1);

        cb16_24 = new QCheckBox(gb_Manual_Channel);
        cb16_24->setObjectName(QString::fromUtf8("cb16_24"));

        gridLayout_2->addWidget(cb16_24, 0, 3, 1, 1);

        cb16_25 = new QCheckBox(gb_Manual_Channel);
        cb16_25->setObjectName(QString::fromUtf8("cb16_25"));

        gridLayout_2->addWidget(cb16_25, 1, 1, 1, 1);

        cb16_26 = new QCheckBox(gb_Manual_Channel);
        cb16_26->setObjectName(QString::fromUtf8("cb16_26"));

        gridLayout_2->addWidget(cb16_26, 0, 6, 1, 1);

        cb16_27 = new QCheckBox(gb_Manual_Channel);
        cb16_27->setObjectName(QString::fromUtf8("cb16_27"));

        gridLayout_2->addWidget(cb16_27, 1, 3, 1, 1);

        cb16_28 = new QCheckBox(gb_Manual_Channel);
        cb16_28->setObjectName(QString::fromUtf8("cb16_28"));

        gridLayout_2->addWidget(cb16_28, 1, 7, 1, 1);

        cb16_29 = new QCheckBox(gb_Manual_Channel);
        cb16_29->setObjectName(QString::fromUtf8("cb16_29"));

        gridLayout_2->addWidget(cb16_29, 0, 1, 1, 1);

        cb16_30 = new QCheckBox(gb_Manual_Channel);
        cb16_30->setObjectName(QString::fromUtf8("cb16_30"));

        gridLayout_2->addWidget(cb16_30, 0, 7, 1, 1);

        cb16_31 = new QCheckBox(gb_Manual_Channel);
        cb16_31->setObjectName(QString::fromUtf8("cb16_31"));

        gridLayout_2->addWidget(cb16_31, 0, 2, 1, 1);

        cb16_32 = new QCheckBox(gb_Manual_Channel);
        cb16_32->setObjectName(QString::fromUtf8("cb16_32"));

        gridLayout_2->addWidget(cb16_32, 1, 4, 1, 1);

        splitter_2->addWidget(gb_Manual_Channel);

        verticalLayout_4->addWidget(splitter_2);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        cbDirection = new QComboBox(gManual);
        cbDirection->addItem(QString());
        cbDirection->addItem(QString());
        cbDirection->setObjectName(QString::fromUtf8("cbDirection"));

        horizontalLayout_6->addWidget(cbDirection);

        doubleI = new QDoubleSpinBox(gManual);
        doubleI->setObjectName(QString::fromUtf8("doubleI"));
        sizePolicy1.setHeightForWidth(doubleI->sizePolicy().hasHeightForWidth());
        doubleI->setSizePolicy(sizePolicy1);
        doubleI->setDecimals(0);
        doubleI->setValue(2.000000000000000);

        horizontalLayout_6->addWidget(doubleI);

        time = new QSpinBox(gManual);
        time->setObjectName(QString::fromUtf8("time"));
        sizePolicy1.setHeightForWidth(time->sizePolicy().hasHeightForWidth());
        time->setSizePolicy(sizePolicy1);
        time->setValue(2);

        horizontalLayout_6->addWidget(time);


        verticalLayout_4->addLayout(horizontalLayout_6);

        verticalLayout_13 = new QVBoxLayout();
        verticalLayout_13->setObjectName(QString::fromUtf8("verticalLayout_13"));
        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        horizontalLayout_7->setContentsMargins(-1, 6, -1, -1);
        gb_man_waterA = new QGroupBox(gManual);
        gb_man_waterA->setObjectName(QString::fromUtf8("gb_man_waterA"));
        verticalLayout_8 = new QVBoxLayout(gb_man_waterA);
        verticalLayout_8->setObjectName(QString::fromUtf8("verticalLayout_8"));
        dsp_man_moduleA_Chl = new QDoubleSpinBox(gb_man_waterA);
        dsp_man_moduleA_Chl->setObjectName(QString::fromUtf8("dsp_man_moduleA_Chl"));
        sizePolicy1.setHeightForWidth(dsp_man_moduleA_Chl->sizePolicy().hasHeightForWidth());
        dsp_man_moduleA_Chl->setSizePolicy(sizePolicy1);
        dsp_man_moduleA_Chl->setDecimals(0);
        dsp_man_moduleA_Chl->setMinimum(1.000000000000000);
        dsp_man_moduleA_Chl->setMaximum(13.000000000000000);
        dsp_man_moduleA_Chl->setValue(1.000000000000000);

        verticalLayout_8->addWidget(dsp_man_moduleA_Chl);

        cb_man_moduleA_dir = new QComboBox(gb_man_waterA);
        cb_man_moduleA_dir->addItem(QString());
        cb_man_moduleA_dir->addItem(QString());
        cb_man_moduleA_dir->setObjectName(QString::fromUtf8("cb_man_moduleA_dir"));

        verticalLayout_8->addWidget(cb_man_moduleA_dir);

        dsp_man_moduleA_Cur = new QDoubleSpinBox(gb_man_waterA);
        dsp_man_moduleA_Cur->setObjectName(QString::fromUtf8("dsp_man_moduleA_Cur"));
        sizePolicy1.setHeightForWidth(dsp_man_moduleA_Cur->sizePolicy().hasHeightForWidth());
        dsp_man_moduleA_Cur->setSizePolicy(sizePolicy1);
        dsp_man_moduleA_Cur->setDecimals(0);
        dsp_man_moduleA_Cur->setMaximum(6.000000000000000);
        dsp_man_moduleA_Cur->setValue(1.000000000000000);

        verticalLayout_8->addWidget(dsp_man_moduleA_Cur);

        cb_man_timeA_water = new QSpinBox(gb_man_waterA);
        cb_man_timeA_water->setObjectName(QString::fromUtf8("cb_man_timeA_water"));
        sizePolicy1.setHeightForWidth(cb_man_timeA_water->sizePolicy().hasHeightForWidth());
        cb_man_timeA_water->setSizePolicy(sizePolicy1);
        cb_man_timeA_water->setValue(5);

        verticalLayout_8->addWidget(cb_man_timeA_water);


        horizontalLayout_7->addWidget(gb_man_waterA);

        gb_man_waterB = new QGroupBox(gManual);
        gb_man_waterB->setObjectName(QString::fromUtf8("gb_man_waterB"));
        verticalLayout_10 = new QVBoxLayout(gb_man_waterB);
        verticalLayout_10->setObjectName(QString::fromUtf8("verticalLayout_10"));
        dsp_man_moduleB_Chl = new QDoubleSpinBox(gb_man_waterB);
        dsp_man_moduleB_Chl->setObjectName(QString::fromUtf8("dsp_man_moduleB_Chl"));
        sizePolicy1.setHeightForWidth(dsp_man_moduleB_Chl->sizePolicy().hasHeightForWidth());
        dsp_man_moduleB_Chl->setSizePolicy(sizePolicy1);
        dsp_man_moduleB_Chl->setDecimals(0);
        dsp_man_moduleB_Chl->setMinimum(1.000000000000000);
        dsp_man_moduleB_Chl->setMaximum(13.000000000000000);
        dsp_man_moduleB_Chl->setValue(1.000000000000000);

        verticalLayout_10->addWidget(dsp_man_moduleB_Chl);

        cb_man_moduleB_dir = new QComboBox(gb_man_waterB);
        cb_man_moduleB_dir->addItem(QString());
        cb_man_moduleB_dir->addItem(QString());
        cb_man_moduleB_dir->setObjectName(QString::fromUtf8("cb_man_moduleB_dir"));

        verticalLayout_10->addWidget(cb_man_moduleB_dir);

        dsp_man_moduleB_Cur = new QDoubleSpinBox(gb_man_waterB);
        dsp_man_moduleB_Cur->setObjectName(QString::fromUtf8("dsp_man_moduleB_Cur"));
        sizePolicy1.setHeightForWidth(dsp_man_moduleB_Cur->sizePolicy().hasHeightForWidth());
        dsp_man_moduleB_Cur->setSizePolicy(sizePolicy1);
        dsp_man_moduleB_Cur->setDecimals(0);
        dsp_man_moduleB_Cur->setMaximum(6.000000000000000);
        dsp_man_moduleB_Cur->setValue(1.000000000000000);

        verticalLayout_10->addWidget(dsp_man_moduleB_Cur);

        cb_man_timeB_water = new QSpinBox(gb_man_waterB);
        cb_man_timeB_water->setObjectName(QString::fromUtf8("cb_man_timeB_water"));
        sizePolicy1.setHeightForWidth(cb_man_timeB_water->sizePolicy().hasHeightForWidth());
        cb_man_timeB_water->setSizePolicy(sizePolicy1);
        cb_man_timeB_water->setValue(5);

        verticalLayout_10->addWidget(cb_man_timeB_water);


        horizontalLayout_7->addWidget(gb_man_waterB);

        gb_man_waterC = new QGroupBox(gManual);
        gb_man_waterC->setObjectName(QString::fromUtf8("gb_man_waterC"));
        verticalLayout_11 = new QVBoxLayout(gb_man_waterC);
        verticalLayout_11->setObjectName(QString::fromUtf8("verticalLayout_11"));
        dsp_man_moduleC_Chl = new QDoubleSpinBox(gb_man_waterC);
        dsp_man_moduleC_Chl->setObjectName(QString::fromUtf8("dsp_man_moduleC_Chl"));
        sizePolicy1.setHeightForWidth(dsp_man_moduleC_Chl->sizePolicy().hasHeightForWidth());
        dsp_man_moduleC_Chl->setSizePolicy(sizePolicy1);
        dsp_man_moduleC_Chl->setDecimals(0);
        dsp_man_moduleC_Chl->setMinimum(1.000000000000000);
        dsp_man_moduleC_Chl->setMaximum(13.000000000000000);
        dsp_man_moduleC_Chl->setValue(1.000000000000000);

        verticalLayout_11->addWidget(dsp_man_moduleC_Chl);

        cb_man_moduleC_dir = new QComboBox(gb_man_waterC);
        cb_man_moduleC_dir->addItem(QString());
        cb_man_moduleC_dir->addItem(QString());
        cb_man_moduleC_dir->setObjectName(QString::fromUtf8("cb_man_moduleC_dir"));

        verticalLayout_11->addWidget(cb_man_moduleC_dir);

        dsp_man_moduleC_Cur = new QDoubleSpinBox(gb_man_waterC);
        dsp_man_moduleC_Cur->setObjectName(QString::fromUtf8("dsp_man_moduleC_Cur"));
        sizePolicy1.setHeightForWidth(dsp_man_moduleC_Cur->sizePolicy().hasHeightForWidth());
        dsp_man_moduleC_Cur->setSizePolicy(sizePolicy1);
        dsp_man_moduleC_Cur->setDecimals(0);
        dsp_man_moduleC_Cur->setMaximum(6.000000000000000);
        dsp_man_moduleC_Cur->setValue(1.000000000000000);

        verticalLayout_11->addWidget(dsp_man_moduleC_Cur);

        cb_man_timeC_water = new QSpinBox(gb_man_waterC);
        cb_man_timeC_water->setObjectName(QString::fromUtf8("cb_man_timeC_water"));
        sizePolicy1.setHeightForWidth(cb_man_timeC_water->sizePolicy().hasHeightForWidth());
        cb_man_timeC_water->setSizePolicy(sizePolicy1);
        cb_man_timeC_water->setValue(5);

        verticalLayout_11->addWidget(cb_man_timeC_water);


        horizontalLayout_7->addWidget(gb_man_waterC);

        gb_man_waterD = new QGroupBox(gManual);
        gb_man_waterD->setObjectName(QString::fromUtf8("gb_man_waterD"));
        verticalLayout_12 = new QVBoxLayout(gb_man_waterD);
        verticalLayout_12->setObjectName(QString::fromUtf8("verticalLayout_12"));
        dsp_man_moduleD_Chl = new QDoubleSpinBox(gb_man_waterD);
        dsp_man_moduleD_Chl->setObjectName(QString::fromUtf8("dsp_man_moduleD_Chl"));
        sizePolicy1.setHeightForWidth(dsp_man_moduleD_Chl->sizePolicy().hasHeightForWidth());
        dsp_man_moduleD_Chl->setSizePolicy(sizePolicy1);
        dsp_man_moduleD_Chl->setDecimals(0);
        dsp_man_moduleD_Chl->setMinimum(1.000000000000000);
        dsp_man_moduleD_Chl->setMaximum(13.000000000000000);
        dsp_man_moduleD_Chl->setValue(1.000000000000000);

        verticalLayout_12->addWidget(dsp_man_moduleD_Chl);

        cb_man_moduleD_dir = new QComboBox(gb_man_waterD);
        cb_man_moduleD_dir->addItem(QString());
        cb_man_moduleD_dir->addItem(QString());
        cb_man_moduleD_dir->setObjectName(QString::fromUtf8("cb_man_moduleD_dir"));

        verticalLayout_12->addWidget(cb_man_moduleD_dir);

        dsp_man_moduleD_Cur = new QDoubleSpinBox(gb_man_waterD);
        dsp_man_moduleD_Cur->setObjectName(QString::fromUtf8("dsp_man_moduleD_Cur"));
        sizePolicy1.setHeightForWidth(dsp_man_moduleD_Cur->sizePolicy().hasHeightForWidth());
        dsp_man_moduleD_Cur->setSizePolicy(sizePolicy1);
        dsp_man_moduleD_Cur->setDecimals(0);
        dsp_man_moduleD_Cur->setMaximum(6.000000000000000);
        dsp_man_moduleD_Cur->setValue(1.000000000000000);

        verticalLayout_12->addWidget(dsp_man_moduleD_Cur);

        cb_man_timeD_water = new QSpinBox(gb_man_waterD);
        cb_man_timeD_water->setObjectName(QString::fromUtf8("cb_man_timeD_water"));
        sizePolicy1.setHeightForWidth(cb_man_timeD_water->sizePolicy().hasHeightForWidth());
        cb_man_timeD_water->setSizePolicy(sizePolicy1);
        cb_man_timeD_water->setValue(5);

        verticalLayout_12->addWidget(cb_man_timeD_water);


        horizontalLayout_7->addWidget(gb_man_waterD);


        verticalLayout_13->addLayout(horizontalLayout_7);

        btnManually = new QPushButton(gManual);
        btnManually->setObjectName(QString::fromUtf8("btnManually"));

        verticalLayout_13->addWidget(btnManually);


        verticalLayout_4->addLayout(verticalLayout_13);


        verticalLayout_3->addWidget(gManual);

        gForce = new QGroupBox(groupBox);
        gForce->setObjectName(QString::fromUtf8("gForce"));
        sizePolicy.setHeightForWidth(gForce->sizePolicy().hasHeightForWidth());
        gForce->setSizePolicy(sizePolicy);
        horizontalLayout_3 = new QHBoxLayout(gForce);
        horizontalLayout_3->setSpacing(10);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(0, 2, 0, 0);
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setSpacing(0);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, -1, 0, -1);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(10);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label_21 = new QLabel(gForce);
        label_21->setObjectName(QString::fromUtf8("label_21"));

        horizontalLayout->addWidget(label_21);

        sb_Force_IValue_WM = new QSpinBox(gForce);
        sb_Force_IValue_WM->setObjectName(QString::fromUtf8("sb_Force_IValue_WM"));
        sizePolicy1.setHeightForWidth(sb_Force_IValue_WM->sizePolicy().hasHeightForWidth());
        sb_Force_IValue_WM->setSizePolicy(sizePolicy1);
        sb_Force_IValue_WM->setValue(1);

        horizontalLayout->addWidget(sb_Force_IValue_WM);

        label_6 = new QLabel(gForce);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        horizontalLayout->addWidget(label_6);

        dsb_Force_TargetVolt_WM = new QDoubleSpinBox(gForce);
        dsb_Force_TargetVolt_WM->setObjectName(QString::fromUtf8("dsb_Force_TargetVolt_WM"));
        sizePolicy1.setHeightForWidth(dsb_Force_TargetVolt_WM->sizePolicy().hasHeightForWidth());
        dsb_Force_TargetVolt_WM->setSizePolicy(sizePolicy1);
        dsb_Force_TargetVolt_WM->setDecimals(4);
        dsb_Force_TargetVolt_WM->setMaximum(7.000000000000000);
        dsb_Force_TargetVolt_WM->setSingleStep(0.100000000000000);
        dsb_Force_TargetVolt_WM->setValue(3.300000000000000);

        horizontalLayout->addWidget(dsb_Force_TargetVolt_WM);


        verticalLayout_2->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        btnForce = new QPushButton(gForce);
        btnForce->setObjectName(QString::fromUtf8("btnForce"));

        horizontalLayout_2->addWidget(btnForce);


        verticalLayout_2->addLayout(horizontalLayout_2);


        horizontalLayout_3->addLayout(verticalLayout_2);


        verticalLayout_3->addWidget(gForce);

        gAuto = new QGroupBox(groupBox);
        gAuto->setObjectName(QString::fromUtf8("gAuto"));
        sizePolicy.setHeightForWidth(gAuto->sizePolicy().hasHeightForWidth());
        gAuto->setSizePolicy(sizePolicy);
        verticalLayout_7 = new QVBoxLayout(gAuto);
        verticalLayout_7->setObjectName(QString::fromUtf8("verticalLayout_7"));
        verticalLayout_7->setContentsMargins(0, 2, 0, 0);
        Layout_Auto_M = new QHBoxLayout();
        Layout_Auto_M->setObjectName(QString::fromUtf8("Layout_Auto_M"));
        Layout_Auto_M->setContentsMargins(-1, 6, -1, -1);
        cb_auto_dir_M = new QComboBox(gAuto);
        cb_auto_dir_M->addItem(QString());
        cb_auto_dir_M->addItem(QString());
        cb_auto_dir_M->setObjectName(QString::fromUtf8("cb_auto_dir_M"));

        Layout_Auto_M->addWidget(cb_auto_dir_M);

        label_22 = new QLabel(gAuto);
        label_22->setObjectName(QString::fromUtf8("label_22"));

        Layout_Auto_M->addWidget(label_22);

        sb_Auto_IValue_M = new QSpinBox(gAuto);
        sb_Auto_IValue_M->setObjectName(QString::fromUtf8("sb_Auto_IValue_M"));
        sizePolicy1.setHeightForWidth(sb_Auto_IValue_M->sizePolicy().hasHeightForWidth());
        sb_Auto_IValue_M->setSizePolicy(sizePolicy1);
        sb_Auto_IValue_M->setValue(2);

        Layout_Auto_M->addWidget(sb_Auto_IValue_M);

        label_24 = new QLabel(gAuto);
        label_24->setObjectName(QString::fromUtf8("label_24"));

        Layout_Auto_M->addWidget(label_24);

        dsb_Auto_TargetVolt_M = new QDoubleSpinBox(gAuto);
        dsb_Auto_TargetVolt_M->setObjectName(QString::fromUtf8("dsb_Auto_TargetVolt_M"));
        sizePolicy1.setHeightForWidth(dsb_Auto_TargetVolt_M->sizePolicy().hasHeightForWidth());
        dsb_Auto_TargetVolt_M->setSizePolicy(sizePolicy1);
        dsb_Auto_TargetVolt_M->setDecimals(4);
        dsb_Auto_TargetVolt_M->setMaximum(7.000000000000000);
        dsb_Auto_TargetVolt_M->setSingleStep(0.100000000000000);
        dsb_Auto_TargetVolt_M->setValue(3.300000000000000);

        Layout_Auto_M->addWidget(dsb_Auto_TargetVolt_M);

        label_25 = new QLabel(gAuto);
        label_25->setObjectName(QString::fromUtf8("label_25"));

        Layout_Auto_M->addWidget(label_25);

        sb_auto_coldtime_M = new QSpinBox(gAuto);
        sb_auto_coldtime_M->setObjectName(QString::fromUtf8("sb_auto_coldtime_M"));
        sizePolicy1.setHeightForWidth(sb_auto_coldtime_M->sizePolicy().hasHeightForWidth());
        sb_auto_coldtime_M->setSizePolicy(sizePolicy1);
        sb_auto_coldtime_M->setValue(2);

        Layout_Auto_M->addWidget(sb_auto_coldtime_M);


        verticalLayout_7->addLayout(Layout_Auto_M);

        splitter_Auto_ChlSeclect_M = new QSplitter(gAuto);
        splitter_Auto_ChlSeclect_M->setObjectName(QString::fromUtf8("splitter_Auto_ChlSeclect_M"));
        splitter_Auto_ChlSeclect_M->setOrientation(Qt::Horizontal);
        layoutWidget5 = new QWidget(splitter_Auto_ChlSeclect_M);
        layoutWidget5->setObjectName(QString::fromUtf8("layoutWidget5"));
        verticalLayout_5 = new QVBoxLayout(layoutWidget5);
        verticalLayout_5->setSpacing(2);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        verticalLayout_5->setContentsMargins(0, 6, 0, 6);
        label_23 = new QLabel(layoutWidget5);
        label_23->setObjectName(QString::fromUtf8("label_23"));

        verticalLayout_5->addWidget(label_23);

        cb_Even_Odd_Auto = new QCheckBox(layoutWidget5);
        cb_Even_Odd_Auto->setObjectName(QString::fromUtf8("cb_Even_Odd_Auto"));

        verticalLayout_5->addWidget(cb_Even_Odd_Auto);

        cb_auto_AllSelect = new QCheckBox(layoutWidget5);
        cb_auto_AllSelect->setObjectName(QString::fromUtf8("cb_auto_AllSelect"));

        verticalLayout_5->addWidget(cb_auto_AllSelect);

        splitter_Auto_ChlSeclect_M->addWidget(layoutWidget5);
        gb_Auto_ChannelSelect_M = new QGroupBox(splitter_Auto_ChlSeclect_M);
        gb_Auto_ChannelSelect_M->setObjectName(QString::fromUtf8("gb_Auto_ChannelSelect_M"));
        gridLayout_3 = new QGridLayout(gb_Auto_ChannelSelect_M);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        cb16_44 = new QCheckBox(gb_Auto_ChannelSelect_M);
        cb16_44->setObjectName(QString::fromUtf8("cb16_44"));

        gridLayout_3->addWidget(cb16_44, 1, 7, 1, 1);

        cb16_41 = new QCheckBox(gb_Auto_ChannelSelect_M);
        cb16_41->setObjectName(QString::fromUtf8("cb16_41"));

        gridLayout_3->addWidget(cb16_41, 1, 1, 1, 1);

        cb16_33 = new QCheckBox(gb_Auto_ChannelSelect_M);
        cb16_33->setObjectName(QString::fromUtf8("cb16_33"));

        gridLayout_3->addWidget(cb16_33, 1, 0, 1, 1);

        cb16_36 = new QCheckBox(gb_Auto_ChannelSelect_M);
        cb16_36->setObjectName(QString::fromUtf8("cb16_36"));

        gridLayout_3->addWidget(cb16_36, 0, 0, 1, 1);

        cb16_40 = new QCheckBox(gb_Auto_ChannelSelect_M);
        cb16_40->setObjectName(QString::fromUtf8("cb16_40"));

        gridLayout_3->addWidget(cb16_40, 0, 3, 1, 1);

        cb16_42 = new QCheckBox(gb_Auto_ChannelSelect_M);
        cb16_42->setObjectName(QString::fromUtf8("cb16_42"));

        gridLayout_3->addWidget(cb16_42, 0, 6, 1, 1);

        cb16_39 = new QCheckBox(gb_Auto_ChannelSelect_M);
        cb16_39->setObjectName(QString::fromUtf8("cb16_39"));

        gridLayout_3->addWidget(cb16_39, 1, 2, 1, 1);

        cb16_47 = new QCheckBox(gb_Auto_ChannelSelect_M);
        cb16_47->setObjectName(QString::fromUtf8("cb16_47"));

        gridLayout_3->addWidget(cb16_47, 0, 2, 1, 1);

        cb16_34 = new QCheckBox(gb_Auto_ChannelSelect_M);
        cb16_34->setObjectName(QString::fromUtf8("cb16_34"));

        gridLayout_3->addWidget(cb16_34, 0, 5, 1, 1);

        cb16_35 = new QCheckBox(gb_Auto_ChannelSelect_M);
        cb16_35->setObjectName(QString::fromUtf8("cb16_35"));

        gridLayout_3->addWidget(cb16_35, 0, 4, 1, 1);

        cb16_43 = new QCheckBox(gb_Auto_ChannelSelect_M);
        cb16_43->setObjectName(QString::fromUtf8("cb16_43"));

        gridLayout_3->addWidget(cb16_43, 1, 3, 1, 1);

        cb16_48 = new QCheckBox(gb_Auto_ChannelSelect_M);
        cb16_48->setObjectName(QString::fromUtf8("cb16_48"));

        gridLayout_3->addWidget(cb16_48, 1, 4, 1, 1);

        cb16_38 = new QCheckBox(gb_Auto_ChannelSelect_M);
        cb16_38->setObjectName(QString::fromUtf8("cb16_38"));

        gridLayout_3->addWidget(cb16_38, 1, 6, 1, 1);

        cb16_37 = new QCheckBox(gb_Auto_ChannelSelect_M);
        cb16_37->setObjectName(QString::fromUtf8("cb16_37"));

        gridLayout_3->addWidget(cb16_37, 1, 5, 1, 1);

        cb16_46 = new QCheckBox(gb_Auto_ChannelSelect_M);
        cb16_46->setObjectName(QString::fromUtf8("cb16_46"));

        gridLayout_3->addWidget(cb16_46, 0, 7, 1, 1);

        cb16_45 = new QCheckBox(gb_Auto_ChannelSelect_M);
        cb16_45->setObjectName(QString::fromUtf8("cb16_45"));

        gridLayout_3->addWidget(cb16_45, 0, 1, 1, 1);

        splitter_Auto_ChlSeclect_M->addWidget(gb_Auto_ChannelSelect_M);

        verticalLayout_7->addWidget(splitter_Auto_ChlSeclect_M);

        auto_1 = new QGroupBox(gAuto);
        auto_1->setObjectName(QString::fromUtf8("auto_1"));
        auto_1->setCheckable(true);
        auto_1->setChecked(true);
        horizontalLayout_13 = new QHBoxLayout(auto_1);
        horizontalLayout_13->setObjectName(QString::fromUtf8("horizontalLayout_13"));
        horizontalLayout_13->setContentsMargins(0, 5, 0, 0);
        label_7 = new QLabel(auto_1);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        horizontalLayout_13->addWidget(label_7);

        chgUID_1 = new QDoubleSpinBox(auto_1);
        chgUID_1->setObjectName(QString::fromUtf8("chgUID_1"));
        sizePolicy1.setHeightForWidth(chgUID_1->sizePolicy().hasHeightForWidth());
        chgUID_1->setSizePolicy(sizePolicy1);
        chgUID_1->setButtonSymbols(QAbstractSpinBox::NoButtons);
        chgUID_1->setDecimals(0);
        chgUID_1->setMinimum(1.000000000000000);
        chgUID_1->setMaximum(31.000000000000000);
        chgUID_1->setValue(1.000000000000000);

        horizontalLayout_13->addWidget(chgUID_1);

        chgCID_1 = new QDoubleSpinBox(auto_1);
        chgCID_1->setObjectName(QString::fromUtf8("chgCID_1"));
        sizePolicy1.setHeightForWidth(chgCID_1->sizePolicy().hasHeightForWidth());
        chgCID_1->setSizePolicy(sizePolicy1);
        chgCID_1->setButtonSymbols(QAbstractSpinBox::NoButtons);
        chgCID_1->setDecimals(0);
        chgCID_1->setMinimum(1.000000000000000);
        chgCID_1->setMaximum(52.000000000000000);
        chgCID_1->setValue(1.000000000000000);

        horizontalLayout_13->addWidget(chgCID_1);

        setI_1_CHg = new QDoubleSpinBox(auto_1);
        setI_1_CHg->setObjectName(QString::fromUtf8("setI_1_CHg"));
        sizePolicy1.setHeightForWidth(setI_1_CHg->sizePolicy().hasHeightForWidth());
        setI_1_CHg->setSizePolicy(sizePolicy1);
        setI_1_CHg->setButtonSymbols(QAbstractSpinBox::NoButtons);
        setI_1_CHg->setDecimals(0);
        setI_1_CHg->setMaximum(3.000000000000000);
        setI_1_CHg->setValue(2.000000000000000);

        horizontalLayout_13->addWidget(setI_1_CHg);

        label_9 = new QLabel(auto_1);
        label_9->setObjectName(QString::fromUtf8("label_9"));

        horizontalLayout_13->addWidget(label_9);

        dischgUID_1 = new QDoubleSpinBox(auto_1);
        dischgUID_1->setObjectName(QString::fromUtf8("dischgUID_1"));
        sizePolicy1.setHeightForWidth(dischgUID_1->sizePolicy().hasHeightForWidth());
        dischgUID_1->setSizePolicy(sizePolicy1);
        dischgUID_1->setButtonSymbols(QAbstractSpinBox::NoButtons);
        dischgUID_1->setDecimals(0);
        dischgUID_1->setMinimum(1.000000000000000);
        dischgUID_1->setMaximum(31.000000000000000);
        dischgUID_1->setValue(2.000000000000000);

        horizontalLayout_13->addWidget(dischgUID_1);

        dischgCID_1 = new QDoubleSpinBox(auto_1);
        dischgCID_1->setObjectName(QString::fromUtf8("dischgCID_1"));
        sizePolicy1.setHeightForWidth(dischgCID_1->sizePolicy().hasHeightForWidth());
        dischgCID_1->setSizePolicy(sizePolicy1);
        dischgCID_1->setButtonSymbols(QAbstractSpinBox::NoButtons);
        dischgCID_1->setDecimals(0);
        dischgCID_1->setMinimum(1.000000000000000);
        dischgCID_1->setMaximum(52.000000000000000);
        dischgCID_1->setValue(1.000000000000000);

        horizontalLayout_13->addWidget(dischgCID_1);

        setI_1_DisCHg = new QDoubleSpinBox(auto_1);
        setI_1_DisCHg->setObjectName(QString::fromUtf8("setI_1_DisCHg"));
        sizePolicy1.setHeightForWidth(setI_1_DisCHg->sizePolicy().hasHeightForWidth());
        setI_1_DisCHg->setSizePolicy(sizePolicy1);
        setI_1_DisCHg->setButtonSymbols(QAbstractSpinBox::NoButtons);
        setI_1_DisCHg->setDecimals(0);
        setI_1_DisCHg->setMaximum(3.000000000000000);
        setI_1_DisCHg->setValue(2.000000000000000);

        horizontalLayout_13->addWidget(setI_1_DisCHg);

        setTime_1 = new QDoubleSpinBox(auto_1);
        setTime_1->setObjectName(QString::fromUtf8("setTime_1"));
        sizePolicy1.setHeightForWidth(setTime_1->sizePolicy().hasHeightForWidth());
        setTime_1->setSizePolicy(sizePolicy1);
        setTime_1->setButtonSymbols(QAbstractSpinBox::NoButtons);
        setTime_1->setDecimals(0);
        setTime_1->setMaximum(255.000000000000000);
        setTime_1->setValue(10.000000000000000);

        horizontalLayout_13->addWidget(setTime_1);


        verticalLayout_7->addWidget(auto_1);

        auto_2 = new QGroupBox(gAuto);
        auto_2->setObjectName(QString::fromUtf8("auto_2"));
        auto_2->setEnabled(true);
        auto_2->setCheckable(true);
        auto_2->setChecked(false);
        horizontalLayout_14 = new QHBoxLayout(auto_2);
        horizontalLayout_14->setObjectName(QString::fromUtf8("horizontalLayout_14"));
        horizontalLayout_14->setContentsMargins(0, 5, 0, 0);
        label_8 = new QLabel(auto_2);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        horizontalLayout_14->addWidget(label_8);

        chgUID_2 = new QDoubleSpinBox(auto_2);
        chgUID_2->setObjectName(QString::fromUtf8("chgUID_2"));
        sizePolicy1.setHeightForWidth(chgUID_2->sizePolicy().hasHeightForWidth());
        chgUID_2->setSizePolicy(sizePolicy1);
        chgUID_2->setButtonSymbols(QAbstractSpinBox::NoButtons);
        chgUID_2->setDecimals(0);
        chgUID_2->setValue(0.000000000000000);

        horizontalLayout_14->addWidget(chgUID_2);

        chgCID_2 = new QDoubleSpinBox(auto_2);
        chgCID_2->setObjectName(QString::fromUtf8("chgCID_2"));
        sizePolicy1.setHeightForWidth(chgCID_2->sizePolicy().hasHeightForWidth());
        chgCID_2->setSizePolicy(sizePolicy1);
        chgCID_2->setButtonSymbols(QAbstractSpinBox::NoButtons);
        chgCID_2->setDecimals(0);
        chgCID_2->setMinimum(1.000000000000000);

        horizontalLayout_14->addWidget(chgCID_2);

        label_10 = new QLabel(auto_2);
        label_10->setObjectName(QString::fromUtf8("label_10"));

        horizontalLayout_14->addWidget(label_10);

        dischgUID_2 = new QDoubleSpinBox(auto_2);
        dischgUID_2->setObjectName(QString::fromUtf8("dischgUID_2"));
        sizePolicy1.setHeightForWidth(dischgUID_2->sizePolicy().hasHeightForWidth());
        dischgUID_2->setSizePolicy(sizePolicy1);
        dischgUID_2->setButtonSymbols(QAbstractSpinBox::NoButtons);
        dischgUID_2->setDecimals(0);

        horizontalLayout_14->addWidget(dischgUID_2);

        dischgCID_2 = new QDoubleSpinBox(auto_2);
        dischgCID_2->setObjectName(QString::fromUtf8("dischgCID_2"));
        sizePolicy1.setHeightForWidth(dischgCID_2->sizePolicy().hasHeightForWidth());
        dischgCID_2->setSizePolicy(sizePolicy1);
        dischgCID_2->setButtonSymbols(QAbstractSpinBox::NoButtons);
        dischgCID_2->setDecimals(0);
        dischgCID_2->setMinimum(1.000000000000000);

        horizontalLayout_14->addWidget(dischgCID_2);

        setI_2 = new QDoubleSpinBox(auto_2);
        setI_2->setObjectName(QString::fromUtf8("setI_2"));
        sizePolicy1.setHeightForWidth(setI_2->sizePolicy().hasHeightForWidth());
        setI_2->setSizePolicy(sizePolicy1);
        setI_2->setButtonSymbols(QAbstractSpinBox::NoButtons);
        setI_2->setDecimals(0);
        setI_2->setMaximum(100.000000000000000);
        setI_2->setValue(2.000000000000000);

        horizontalLayout_14->addWidget(setI_2);

        setTime_2 = new QDoubleSpinBox(auto_2);
        setTime_2->setObjectName(QString::fromUtf8("setTime_2"));
        sizePolicy1.setHeightForWidth(setTime_2->sizePolicy().hasHeightForWidth());
        setTime_2->setSizePolicy(sizePolicy1);
        setTime_2->setButtonSymbols(QAbstractSpinBox::NoButtons);
        setTime_2->setDecimals(0);
        setTime_2->setMaximum(100000.000000000000000);
        setTime_2->setValue(10.000000000000000);

        horizontalLayout_14->addWidget(setTime_2);


        verticalLayout_7->addWidget(auto_2);

        auto_3 = new QGroupBox(gAuto);
        auto_3->setObjectName(QString::fromUtf8("auto_3"));
        auto_3->setEnabled(true);
        auto_3->setCheckable(true);
        auto_3->setChecked(false);
        horizontalLayout_16 = new QHBoxLayout(auto_3);
        horizontalLayout_16->setObjectName(QString::fromUtf8("horizontalLayout_16"));
        horizontalLayout_16->setContentsMargins(0, 5, 0, 0);
        label_11 = new QLabel(auto_3);
        label_11->setObjectName(QString::fromUtf8("label_11"));

        horizontalLayout_16->addWidget(label_11);

        chgUID_3 = new QDoubleSpinBox(auto_3);
        chgUID_3->setObjectName(QString::fromUtf8("chgUID_3"));
        sizePolicy1.setHeightForWidth(chgUID_3->sizePolicy().hasHeightForWidth());
        chgUID_3->setSizePolicy(sizePolicy1);
        chgUID_3->setButtonSymbols(QAbstractSpinBox::NoButtons);
        chgUID_3->setDecimals(0);
        chgUID_3->setValue(0.000000000000000);

        horizontalLayout_16->addWidget(chgUID_3);

        chgCID_3 = new QDoubleSpinBox(auto_3);
        chgCID_3->setObjectName(QString::fromUtf8("chgCID_3"));
        sizePolicy1.setHeightForWidth(chgCID_3->sizePolicy().hasHeightForWidth());
        chgCID_3->setSizePolicy(sizePolicy1);
        chgCID_3->setButtonSymbols(QAbstractSpinBox::NoButtons);
        chgCID_3->setDecimals(0);
        chgCID_3->setMinimum(1.000000000000000);

        horizontalLayout_16->addWidget(chgCID_3);

        label_12 = new QLabel(auto_3);
        label_12->setObjectName(QString::fromUtf8("label_12"));

        horizontalLayout_16->addWidget(label_12);

        dischgUID_3 = new QDoubleSpinBox(auto_3);
        dischgUID_3->setObjectName(QString::fromUtf8("dischgUID_3"));
        sizePolicy1.setHeightForWidth(dischgUID_3->sizePolicy().hasHeightForWidth());
        dischgUID_3->setSizePolicy(sizePolicy1);
        dischgUID_3->setButtonSymbols(QAbstractSpinBox::NoButtons);
        dischgUID_3->setDecimals(0);

        horizontalLayout_16->addWidget(dischgUID_3);

        dischgCID_3 = new QDoubleSpinBox(auto_3);
        dischgCID_3->setObjectName(QString::fromUtf8("dischgCID_3"));
        sizePolicy1.setHeightForWidth(dischgCID_3->sizePolicy().hasHeightForWidth());
        dischgCID_3->setSizePolicy(sizePolicy1);
        dischgCID_3->setButtonSymbols(QAbstractSpinBox::NoButtons);
        dischgCID_3->setDecimals(0);
        dischgCID_3->setMinimum(1.000000000000000);

        horizontalLayout_16->addWidget(dischgCID_3);

        setI_3 = new QDoubleSpinBox(auto_3);
        setI_3->setObjectName(QString::fromUtf8("setI_3"));
        sizePolicy1.setHeightForWidth(setI_3->sizePolicy().hasHeightForWidth());
        setI_3->setSizePolicy(sizePolicy1);
        setI_3->setButtonSymbols(QAbstractSpinBox::NoButtons);
        setI_3->setDecimals(0);
        setI_3->setMaximum(100.000000000000000);
        setI_3->setValue(2.000000000000000);

        horizontalLayout_16->addWidget(setI_3);

        setTime_3 = new QDoubleSpinBox(auto_3);
        setTime_3->setObjectName(QString::fromUtf8("setTime_3"));
        sizePolicy1.setHeightForWidth(setTime_3->sizePolicy().hasHeightForWidth());
        setTime_3->setSizePolicy(sizePolicy1);
        setTime_3->setButtonSymbols(QAbstractSpinBox::NoButtons);
        setTime_3->setDecimals(0);
        setTime_3->setMaximum(100000.000000000000000);
        setTime_3->setValue(10.000000000000000);

        horizontalLayout_16->addWidget(setTime_3);


        verticalLayout_7->addWidget(auto_3);

        auto_4 = new QGroupBox(gAuto);
        auto_4->setObjectName(QString::fromUtf8("auto_4"));
        auto_4->setCheckable(true);
        auto_4->setChecked(false);
        horizontalLayout_17 = new QHBoxLayout(auto_4);
        horizontalLayout_17->setObjectName(QString::fromUtf8("horizontalLayout_17"));
        horizontalLayout_17->setContentsMargins(0, 5, 0, 0);
        label_13 = new QLabel(auto_4);
        label_13->setObjectName(QString::fromUtf8("label_13"));

        horizontalLayout_17->addWidget(label_13);

        chgUID_4 = new QDoubleSpinBox(auto_4);
        chgUID_4->setObjectName(QString::fromUtf8("chgUID_4"));
        sizePolicy1.setHeightForWidth(chgUID_4->sizePolicy().hasHeightForWidth());
        chgUID_4->setSizePolicy(sizePolicy1);
        chgUID_4->setButtonSymbols(QAbstractSpinBox::NoButtons);
        chgUID_4->setDecimals(0);
        chgUID_4->setValue(0.000000000000000);

        horizontalLayout_17->addWidget(chgUID_4);

        chgCID_4 = new QDoubleSpinBox(auto_4);
        chgCID_4->setObjectName(QString::fromUtf8("chgCID_4"));
        sizePolicy1.setHeightForWidth(chgCID_4->sizePolicy().hasHeightForWidth());
        chgCID_4->setSizePolicy(sizePolicy1);
        chgCID_4->setButtonSymbols(QAbstractSpinBox::NoButtons);
        chgCID_4->setDecimals(0);
        chgCID_4->setMinimum(1.000000000000000);

        horizontalLayout_17->addWidget(chgCID_4);

        label_14 = new QLabel(auto_4);
        label_14->setObjectName(QString::fromUtf8("label_14"));

        horizontalLayout_17->addWidget(label_14);

        dischgUID_4 = new QDoubleSpinBox(auto_4);
        dischgUID_4->setObjectName(QString::fromUtf8("dischgUID_4"));
        sizePolicy1.setHeightForWidth(dischgUID_4->sizePolicy().hasHeightForWidth());
        dischgUID_4->setSizePolicy(sizePolicy1);
        dischgUID_4->setButtonSymbols(QAbstractSpinBox::NoButtons);
        dischgUID_4->setDecimals(0);

        horizontalLayout_17->addWidget(dischgUID_4);

        dischgCID_4 = new QDoubleSpinBox(auto_4);
        dischgCID_4->setObjectName(QString::fromUtf8("dischgCID_4"));
        sizePolicy1.setHeightForWidth(dischgCID_4->sizePolicy().hasHeightForWidth());
        dischgCID_4->setSizePolicy(sizePolicy1);
        dischgCID_4->setButtonSymbols(QAbstractSpinBox::NoButtons);
        dischgCID_4->setDecimals(0);
        dischgCID_4->setMinimum(1.000000000000000);

        horizontalLayout_17->addWidget(dischgCID_4);

        setI_4 = new QDoubleSpinBox(auto_4);
        setI_4->setObjectName(QString::fromUtf8("setI_4"));
        sizePolicy1.setHeightForWidth(setI_4->sizePolicy().hasHeightForWidth());
        setI_4->setSizePolicy(sizePolicy1);
        setI_4->setButtonSymbols(QAbstractSpinBox::NoButtons);
        setI_4->setDecimals(0);
        setI_4->setMaximum(100.000000000000000);
        setI_4->setValue(2.000000000000000);

        horizontalLayout_17->addWidget(setI_4);

        setTime_4 = new QDoubleSpinBox(auto_4);
        setTime_4->setObjectName(QString::fromUtf8("setTime_4"));
        sizePolicy1.setHeightForWidth(setTime_4->sizePolicy().hasHeightForWidth());
        setTime_4->setSizePolicy(sizePolicy1);
        setTime_4->setButtonSymbols(QAbstractSpinBox::NoButtons);
        setTime_4->setDecimals(0);
        setTime_4->setMaximum(100000.000000000000000);
        setTime_4->setValue(10.000000000000000);

        horizontalLayout_17->addWidget(setTime_4);


        verticalLayout_7->addWidget(auto_4);

        auto_5 = new QGroupBox(gAuto);
        auto_5->setObjectName(QString::fromUtf8("auto_5"));
        auto_5->setCheckable(true);
        auto_5->setChecked(false);
        horizontalLayout_18 = new QHBoxLayout(auto_5);
        horizontalLayout_18->setObjectName(QString::fromUtf8("horizontalLayout_18"));
        horizontalLayout_18->setContentsMargins(0, 5, 0, 0);
        label_15 = new QLabel(auto_5);
        label_15->setObjectName(QString::fromUtf8("label_15"));

        horizontalLayout_18->addWidget(label_15);

        chgUID_5 = new QDoubleSpinBox(auto_5);
        chgUID_5->setObjectName(QString::fromUtf8("chgUID_5"));
        sizePolicy1.setHeightForWidth(chgUID_5->sizePolicy().hasHeightForWidth());
        chgUID_5->setSizePolicy(sizePolicy1);
        chgUID_5->setButtonSymbols(QAbstractSpinBox::NoButtons);
        chgUID_5->setDecimals(0);
        chgUID_5->setValue(0.000000000000000);

        horizontalLayout_18->addWidget(chgUID_5);

        chgCID_5 = new QDoubleSpinBox(auto_5);
        chgCID_5->setObjectName(QString::fromUtf8("chgCID_5"));
        sizePolicy1.setHeightForWidth(chgCID_5->sizePolicy().hasHeightForWidth());
        chgCID_5->setSizePolicy(sizePolicy1);
        chgCID_5->setButtonSymbols(QAbstractSpinBox::NoButtons);
        chgCID_5->setDecimals(0);
        chgCID_5->setMinimum(1.000000000000000);

        horizontalLayout_18->addWidget(chgCID_5);

        label_16 = new QLabel(auto_5);
        label_16->setObjectName(QString::fromUtf8("label_16"));

        horizontalLayout_18->addWidget(label_16);

        dischgUID_5 = new QDoubleSpinBox(auto_5);
        dischgUID_5->setObjectName(QString::fromUtf8("dischgUID_5"));
        sizePolicy1.setHeightForWidth(dischgUID_5->sizePolicy().hasHeightForWidth());
        dischgUID_5->setSizePolicy(sizePolicy1);
        dischgUID_5->setButtonSymbols(QAbstractSpinBox::NoButtons);
        dischgUID_5->setDecimals(0);

        horizontalLayout_18->addWidget(dischgUID_5);

        dischgCID_5 = new QDoubleSpinBox(auto_5);
        dischgCID_5->setObjectName(QString::fromUtf8("dischgCID_5"));
        sizePolicy1.setHeightForWidth(dischgCID_5->sizePolicy().hasHeightForWidth());
        dischgCID_5->setSizePolicy(sizePolicy1);
        dischgCID_5->setButtonSymbols(QAbstractSpinBox::NoButtons);
        dischgCID_5->setDecimals(0);
        dischgCID_5->setMinimum(1.000000000000000);

        horizontalLayout_18->addWidget(dischgCID_5);

        setI_5 = new QDoubleSpinBox(auto_5);
        setI_5->setObjectName(QString::fromUtf8("setI_5"));
        sizePolicy1.setHeightForWidth(setI_5->sizePolicy().hasHeightForWidth());
        setI_5->setSizePolicy(sizePolicy1);
        setI_5->setButtonSymbols(QAbstractSpinBox::NoButtons);
        setI_5->setDecimals(0);
        setI_5->setMaximum(100.000000000000000);
        setI_5->setValue(2.000000000000000);

        horizontalLayout_18->addWidget(setI_5);

        setTime_5 = new QDoubleSpinBox(auto_5);
        setTime_5->setObjectName(QString::fromUtf8("setTime_5"));
        sizePolicy1.setHeightForWidth(setTime_5->sizePolicy().hasHeightForWidth());
        setTime_5->setSizePolicy(sizePolicy1);
        setTime_5->setButtonSymbols(QAbstractSpinBox::NoButtons);
        setTime_5->setDecimals(0);
        setTime_5->setMaximum(100000.000000000000000);
        setTime_5->setValue(10.000000000000000);

        horizontalLayout_18->addWidget(setTime_5);


        verticalLayout_7->addWidget(auto_5);

        btnAuto = new QPushButton(gAuto);
        btnAuto->setObjectName(QString::fromUtf8("btnAuto"));

        verticalLayout_7->addWidget(btnAuto);


        verticalLayout_3->addWidget(gAuto);

        gManual_Loop = new QGroupBox(groupBox);
        gManual_Loop->setObjectName(QString::fromUtf8("gManual_Loop"));
        sizePolicy.setHeightForWidth(gManual_Loop->sizePolicy().hasHeightForWidth());
        gManual_Loop->setSizePolicy(sizePolicy);
        verticalLayout_9 = new QVBoxLayout(gManual_Loop);
        verticalLayout_9->setSpacing(0);
        verticalLayout_9->setObjectName(QString::fromUtf8("verticalLayout_9"));
        verticalLayout_9->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_17 = new QLabel(gManual_Loop);
        label_17->setObjectName(QString::fromUtf8("label_17"));

        horizontalLayout_4->addWidget(label_17);

        BmuID_Loop = new QSpinBox(gManual_Loop);
        BmuID_Loop->setObjectName(QString::fromUtf8("BmuID_Loop"));
        sizePolicy1.setHeightForWidth(BmuID_Loop->sizePolicy().hasHeightForWidth());
        BmuID_Loop->setSizePolicy(sizePolicy1);
        BmuID_Loop->setValue(1);

        horizontalLayout_4->addWidget(BmuID_Loop);

        label_19 = new QLabel(gManual_Loop);
        label_19->setObjectName(QString::fromUtf8("label_19"));

        horizontalLayout_4->addWidget(label_19);

        Sb_LoopCount = new QSpinBox(gManual_Loop);
        Sb_LoopCount->setObjectName(QString::fromUtf8("Sb_LoopCount"));
        sizePolicy1.setHeightForWidth(Sb_LoopCount->sizePolicy().hasHeightForWidth());
        Sb_LoopCount->setSizePolicy(sizePolicy1);
        Sb_LoopCount->setValue(1);

        horizontalLayout_4->addWidget(Sb_LoopCount);

        label_18 = new QLabel(gManual_Loop);
        label_18->setObjectName(QString::fromUtf8("label_18"));

        horizontalLayout_4->addWidget(label_18);

        le_loopInterval = new QLineEdit(gManual_Loop);
        le_loopInterval->setObjectName(QString::fromUtf8("le_loopInterval"));

        horizontalLayout_4->addWidget(le_loopInterval);


        verticalLayout_9->addLayout(horizontalLayout_4);

        splitter = new QSplitter(gManual_Loop);
        splitter->setObjectName(QString::fromUtf8("splitter"));
        splitter->setOrientation(Qt::Horizontal);
        layoutWidget6 = new QWidget(splitter);
        layoutWidget6->setObjectName(QString::fromUtf8("layoutWidget6"));
        verticalLayout_6 = new QVBoxLayout(layoutWidget6);
        verticalLayout_6->setObjectName(QString::fromUtf8("verticalLayout_6"));
        verticalLayout_6->setContentsMargins(0, 6, 0, 6);
        label_2 = new QLabel(layoutWidget6);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        verticalLayout_6->addWidget(label_2);

        cb_loop_AllSelect = new QCheckBox(layoutWidget6);
        cb_loop_AllSelect->setObjectName(QString::fromUtf8("cb_loop_AllSelect"));

        verticalLayout_6->addWidget(cb_loop_AllSelect);

        splitter->addWidget(layoutWidget6);
        groupBox_loopChl = new QGroupBox(splitter);
        groupBox_loopChl->setObjectName(QString::fromUtf8("groupBox_loopChl"));
        gridLayout = new QGridLayout(groupBox_loopChl);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        cb16_10 = new QCheckBox(groupBox_loopChl);
        cb16_10->setObjectName(QString::fromUtf8("cb16_10"));

        gridLayout->addWidget(cb16_10, 1, 0, 1, 1);

        cb16_2 = new QCheckBox(groupBox_loopChl);
        cb16_2->setObjectName(QString::fromUtf8("cb16_2"));

        gridLayout->addWidget(cb16_2, 0, 5, 1, 1);

        cb16_4 = new QCheckBox(groupBox_loopChl);
        cb16_4->setObjectName(QString::fromUtf8("cb16_4"));

        gridLayout->addWidget(cb16_4, 0, 4, 1, 1);

        cb16_3 = new QCheckBox(groupBox_loopChl);
        cb16_3->setObjectName(QString::fromUtf8("cb16_3"));

        gridLayout->addWidget(cb16_3, 0, 0, 1, 1);

        cb16_14 = new QCheckBox(groupBox_loopChl);
        cb16_14->setObjectName(QString::fromUtf8("cb16_14"));

        gridLayout->addWidget(cb16_14, 1, 5, 1, 1);

        cb16_15 = new QCheckBox(groupBox_loopChl);
        cb16_15->setObjectName(QString::fromUtf8("cb16_15"));

        gridLayout->addWidget(cb16_15, 1, 6, 1, 1);

        cb16_9 = new QCheckBox(groupBox_loopChl);
        cb16_9->setObjectName(QString::fromUtf8("cb16_9"));

        gridLayout->addWidget(cb16_9, 1, 2, 1, 1);

        cb16_5 = new QCheckBox(groupBox_loopChl);
        cb16_5->setObjectName(QString::fromUtf8("cb16_5"));

        gridLayout->addWidget(cb16_5, 0, 3, 1, 1);

        cb16_11 = new QCheckBox(groupBox_loopChl);
        cb16_11->setObjectName(QString::fromUtf8("cb16_11"));

        gridLayout->addWidget(cb16_11, 1, 1, 1, 1);

        cb16_6 = new QCheckBox(groupBox_loopChl);
        cb16_6->setObjectName(QString::fromUtf8("cb16_6"));

        gridLayout->addWidget(cb16_6, 0, 6, 1, 1);

        cb16_12 = new QCheckBox(groupBox_loopChl);
        cb16_12->setObjectName(QString::fromUtf8("cb16_12"));

        gridLayout->addWidget(cb16_12, 1, 3, 1, 1);

        cb16_16 = new QCheckBox(groupBox_loopChl);
        cb16_16->setObjectName(QString::fromUtf8("cb16_16"));

        gridLayout->addWidget(cb16_16, 1, 7, 1, 1);

        cb16 = new QCheckBox(groupBox_loopChl);
        cb16->setObjectName(QString::fromUtf8("cb16"));

        gridLayout->addWidget(cb16, 0, 1, 1, 1);

        cb16_8 = new QCheckBox(groupBox_loopChl);
        cb16_8->setObjectName(QString::fromUtf8("cb16_8"));

        gridLayout->addWidget(cb16_8, 0, 7, 1, 1);

        cb16_18 = new QCheckBox(groupBox_loopChl);
        cb16_18->setObjectName(QString::fromUtf8("cb16_18"));

        gridLayout->addWidget(cb16_18, 0, 2, 1, 1);

        cb16_13 = new QCheckBox(groupBox_loopChl);
        cb16_13->setObjectName(QString::fromUtf8("cb16_13"));

        gridLayout->addWidget(cb16_13, 1, 4, 1, 1);

        splitter->addWidget(groupBox_loopChl);

        verticalLayout_9->addWidget(splitter);

        horizontalLayout_15 = new QHBoxLayout();
        horizontalLayout_15->setObjectName(QString::fromUtf8("horizontalLayout_15"));
        cbDirection_loop = new QComboBox(gManual_Loop);
        cbDirection_loop->addItem(QString());
        cbDirection_loop->addItem(QString());
        cbDirection_loop->setObjectName(QString::fromUtf8("cbDirection_loop"));

        horizontalLayout_15->addWidget(cbDirection_loop);

        cb_curLoop = new QDoubleSpinBox(gManual_Loop);
        cb_curLoop->setObjectName(QString::fromUtf8("cb_curLoop"));
        sizePolicy1.setHeightForWidth(cb_curLoop->sizePolicy().hasHeightForWidth());
        cb_curLoop->setSizePolicy(sizePolicy1);
        cb_curLoop->setDecimals(0);
        cb_curLoop->setValue(2.000000000000000);

        horizontalLayout_15->addWidget(cb_curLoop);

        cbtime_loop = new QSpinBox(gManual_Loop);
        cbtime_loop->setObjectName(QString::fromUtf8("cbtime_loop"));
        sizePolicy1.setHeightForWidth(cbtime_loop->sizePolicy().hasHeightForWidth());
        cbtime_loop->setSizePolicy(sizePolicy1);
        cbtime_loop->setValue(2);

        horizontalLayout_15->addWidget(cbtime_loop);


        verticalLayout_9->addLayout(horizontalLayout_15);

        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setObjectName(QString::fromUtf8("horizontalLayout_10"));
        btnManually_AlternateLoop = new QPushButton(gManual_Loop);
        btnManually_AlternateLoop->setObjectName(QString::fromUtf8("btnManually_AlternateLoop"));

        horizontalLayout_10->addWidget(btnManually_AlternateLoop);

        btnManually_loop = new QPushButton(gManual_Loop);
        btnManually_loop->setObjectName(QString::fromUtf8("btnManually_loop"));

        horizontalLayout_10->addWidget(btnManually_loop);


        verticalLayout_9->addLayout(horizontalLayout_10);


        verticalLayout_3->addWidget(gManual_Loop);


        verticalLayout_14->addWidget(groupBox);


        retranslateUi(frmBalanceBox_WM);

        cbMode->setCurrentIndex(-1);
        btnMode->setDefault(false);
        cbDirection->setCurrentIndex(0);
        cb_man_moduleA_dir->setCurrentIndex(0);
        cb_man_moduleB_dir->setCurrentIndex(0);
        cb_man_moduleC_dir->setCurrentIndex(0);
        cb_man_moduleD_dir->setCurrentIndex(0);
        cb_auto_dir_M->setCurrentIndex(0);
        cbDirection_loop->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(frmBalanceBox_WM);
    } // setupUi

    void retranslateUi(QDialog *frmBalanceBox_WM)
    {
        groupBox->setTitle(QString());
        label_4->setText(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\346\250\241\345\274\217\351\200\211\346\213\251", nullptr));
        chk_keepTop->setText(QCoreApplication::translate("frmBalanceBox_WM", "\347\275\256\351\241\266\347\252\227\345\217\243", nullptr));
        btnMode->setText(QCoreApplication::translate("frmBalanceBox_WM", "\345\201\234\346\255\242\345\235\207\350\241\241", nullptr));
        gb_DoScriptCmd->setTitle(QCoreApplication::translate("frmBalanceBox_WM", "\346\214\207\344\273\244\346\211\247\350\241\214\345\217\202\346\225\260", nullptr));
        label_27->setText(QCoreApplication::translate("frmBalanceBox_WM", "\346\211\247\350\241\214\346\254\241\346\225\260\357\274\232", nullptr));
#if QT_CONFIG(tooltip)
        spb_CmdDoCount->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>\350\241\250\347\244\272\351\227\264\351\232\224\345\244\232\345\260\221\346\227\266\351\227\264\350\247\246\345\217\221\344\270\200\346\254\241\342\200\234\346\211\213\345\212\250\345\235\207\350\241\241\342\200\235\346\210\226\342\200\234\345\274\272\345\210\266\345\235\207\350\241\241\342\200\235\346\210\226&quot;\350\207\252\345\212\250\345\235\207\350\241\241&quot;\347\232\204\346\254\241\346\225\260</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        label_26->setText(QCoreApplication::translate("frmBalanceBox_WM", "\346\211\247\350\241\214\351\227\264\351\232\224(s)", nullptr));
#if QT_CONFIG(tooltip)
        le_DoCmdInterval->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>\350\241\250\347\244\272\351\227\264\351\232\224\345\244\232\345\260\221\346\227\266\351\227\264\350\247\246\345\217\221\344\270\200\346\254\241\342\200\234\346\211\213\345\212\250\345\235\207\350\241\241\342\200\235\346\210\226\342\200\234\345\274\272\345\210\266\345\235\207\350\241\241\342\200\235\346\210\226&quot;\350\207\252\345\212\250\345\235\207\350\241\241&quot;\350\256\241\347\256\227\345\205\254\345\274\217\357\274\232T = (t(max)/2 + t(max)%2 + 1) * 2.8s</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        le_DoCmdInterval->setText(QCoreApplication::translate("frmBalanceBox_WM", "11.2", nullptr));
#if QT_CONFIG(tooltip)
        cb_CHInc->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>\350\241\250\347\244\272\346\211\247\350\241\214\344\270\200\346\254\241\345\220\216\357\274\214\346\230\257\345\220\246\351\234\200\350\246\201\345\260\206\345\233\233\344\270\252\346\250\241\345\235\227\347\232\204\351\200\232\351\201\223\351\203\275\350\207\252\345\242\2361\357\274\214\345\242\236\345\212\240\345\210\260\346\234\200\345\244\247\345\200\274\345\220\216\357\274\214\344\277\235\346\214\201\344\270\215\345\217\230</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        cb_CHInc->setText(QCoreApplication::translate("frmBalanceBox_WM", "\351\200\232\351\201\223\350\207\252\345\242\236", nullptr));
#if QT_CONFIG(tooltip)
        cb_CHDec->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>\350\241\250\347\244\272\346\211\247\350\241\214\344\270\200\346\254\241\345\220\216\357\274\214\346\230\257\345\220\246\351\234\200\350\246\201\345\260\206\345\233\233\344\270\252\346\250\241\345\235\227\347\232\204\351\200\232\351\201\223\351\203\275\350\207\252\345\207\2171\357\274\214\345\207\217\345\260\217\345\210\260\346\234\200\345\260\217\345\200\274\345\220\216\357\274\214\344\277\235\346\214\201\344\270\215\345\217\230</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        cb_CHDec->setText(QCoreApplication::translate("frmBalanceBox_WM", "\351\200\232\351\201\223\350\207\252\345\207\217", nullptr));
#if QT_CONFIG(tooltip)
        cb_Parity_Enabled->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>\350\241\250\347\244\272\346\211\247\350\241\214\344\270\200\346\254\241\345\220\216\357\274\214\346\230\257\345\220\246\351\234\200\350\246\201\345\260\206\345\233\233\344\270\252\346\250\241\345\235\227\347\232\204\351\200\232\351\201\223\351\203\275\350\207\252\345\207\2171\357\274\214\345\207\217\345\260\217\345\210\260\346\234\200\345\260\217\345\200\274\345\220\216\357\274\214\344\277\235\346\214\201\344\270\215\345\217\230</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        cb_Parity_Enabled->setText(QCoreApplication::translate("frmBalanceBox_WM", "\345\245\207\345\201\266\344\272\244\346\233\277\344\275\277\350\203\275", nullptr));
#if QT_CONFIG(tooltip)
        pB_StartDoCmd->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>\347\202\271\345\207\273\346\214\211\351\222\256i\345\220\216\357\274\214\347\253\213\345\215\263\346\211\247\350\241\214\344\270\200\346\254\241\345\235\207\350\241\241\345\221\275\344\273\244\357\274\214\345\234\250\351\227\264\351\232\224M\346\227\266\351\227\264\345\220\216\347\273\247\347\273\255\350\247\246\345\217\221\342\200\234\346\211\213\345\212\250\345\235\207\350\241\241\342\200\235\346\210\226\342\200\234\345\274\272\345\210\266\345\235\207\350\241\241\342\200\235\346\210\226&quot;\350\207\252\345\212\250\345\235\207\350\241\241&quot;</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        pB_StartDoCmd->setText(QCoreApplication::translate("frmBalanceBox_WM", "\346\211\247\350\241\214\350\204\232\346\234\254", nullptr));
        gManual->setTitle(QCoreApplication::translate("frmBalanceBox_WM", "\346\211\213\345\212\250\345\235\207\350\241\241\345\217\202\346\225\260", nullptr));
        label->setText(QCoreApplication::translate("frmBalanceBox_WM", "Cell ID(\344\273\2161\345\274\200\345\247\213)", nullptr));
        label_20->setText(QCoreApplication::translate("frmBalanceBox_WM", "Channel:", nullptr));
        cb_Even_Odd_Manual->setText(QCoreApplication::translate("frmBalanceBox_WM", "\345\245\207\345\201\266\344\272\244\346\233\277", nullptr));
        cb_manual_AllSelect->setText(QCoreApplication::translate("frmBalanceBox_WM", "\345\205\250\351\200\211", nullptr));
        gb_Manual_Channel->setTitle(QString());
        cb16_17->setText(QCoreApplication::translate("frmBalanceBox_WM", "8", nullptr));
        cb16_7->setText(QCoreApplication::translate("frmBalanceBox_WM", "11", nullptr));
        cb16_19->setText(QCoreApplication::translate("frmBalanceBox_WM", "12", nullptr));
        cb16_20->setText(QCoreApplication::translate("frmBalanceBox_WM", "16", nullptr));
        cb16_21->setText(QCoreApplication::translate("frmBalanceBox_WM", "3", nullptr));
        cb16_22->setText(QCoreApplication::translate("frmBalanceBox_WM", "2", nullptr));
        cb16_23->setText(QCoreApplication::translate("frmBalanceBox_WM", "6", nullptr));
        cb16_24->setText(QCoreApplication::translate("frmBalanceBox_WM", "13", nullptr));
        cb16_25->setText(QCoreApplication::translate("frmBalanceBox_WM", "7", nullptr));
        cb16_26->setText(QCoreApplication::translate("frmBalanceBox_WM", "10", nullptr));
        cb16_27->setText(QCoreApplication::translate("frmBalanceBox_WM", "5", nullptr));
        cb16_28->setText(QCoreApplication::translate("frmBalanceBox_WM", "1", nullptr));
        cb16_29->setText(QCoreApplication::translate("frmBalanceBox_WM", "15", nullptr));
        cb16_30->setText(QCoreApplication::translate("frmBalanceBox_WM", "9", nullptr));
        cb16_31->setText(QCoreApplication::translate("frmBalanceBox_WM", "14", nullptr));
        cb16_32->setText(QCoreApplication::translate("frmBalanceBox_WM", "4", nullptr));
        cbDirection->setItemText(0, QCoreApplication::translate("frmBalanceBox_WM", "\346\224\276\347\224\265", nullptr));
        cbDirection->setItemText(1, QCoreApplication::translate("frmBalanceBox_WM", "\345\205\205\347\224\265", nullptr));

#if QT_CONFIG(tooltip)
        doubleI->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\347\224\265\346\265\201", nullptr));
#endif // QT_CONFIG(tooltip)
        doubleI->setPrefix(QString());
        doubleI->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " A", nullptr));
#if QT_CONFIG(tooltip)
        time->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\346\214\201\347\273\255\346\227\266\351\227\264", nullptr));
#endif // QT_CONFIG(tooltip)
        time->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " S", nullptr));
        gb_man_waterA->setTitle(QCoreApplication::translate("frmBalanceBox_WM", "\346\250\241\345\235\227A", nullptr));
#if QT_CONFIG(tooltip)
        dsp_man_moduleA_Chl->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\347\224\265\346\265\201", nullptr));
#endif // QT_CONFIG(tooltip)
        dsp_man_moduleA_Chl->setPrefix(QCoreApplication::translate("frmBalanceBox_WM", "\351\200\232\351\201\223\357\274\232", nullptr));
        dsp_man_moduleA_Chl->setSuffix(QString());
        cb_man_moduleA_dir->setItemText(0, QCoreApplication::translate("frmBalanceBox_WM", "\346\224\276\347\224\265", nullptr));
        cb_man_moduleA_dir->setItemText(1, QCoreApplication::translate("frmBalanceBox_WM", "\345\205\205\347\224\265", nullptr));

#if QT_CONFIG(tooltip)
        dsp_man_moduleA_Cur->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\347\224\265\346\265\201", nullptr));
#endif // QT_CONFIG(tooltip)
        dsp_man_moduleA_Cur->setPrefix(QString());
        dsp_man_moduleA_Cur->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " A", nullptr));
#if QT_CONFIG(tooltip)
        cb_man_timeA_water->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\346\214\201\347\273\255\346\227\266\351\227\264", nullptr));
#endif // QT_CONFIG(tooltip)
        cb_man_timeA_water->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " S", nullptr));
        gb_man_waterB->setTitle(QCoreApplication::translate("frmBalanceBox_WM", "\346\250\241\345\235\227B", nullptr));
#if QT_CONFIG(tooltip)
        dsp_man_moduleB_Chl->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\347\224\265\346\265\201", nullptr));
#endif // QT_CONFIG(tooltip)
        dsp_man_moduleB_Chl->setPrefix(QCoreApplication::translate("frmBalanceBox_WM", "\351\200\232\351\201\223\357\274\232", nullptr));
        dsp_man_moduleB_Chl->setSuffix(QString());
        cb_man_moduleB_dir->setItemText(0, QCoreApplication::translate("frmBalanceBox_WM", "\346\224\276\347\224\265", nullptr));
        cb_man_moduleB_dir->setItemText(1, QCoreApplication::translate("frmBalanceBox_WM", "\345\205\205\347\224\265", nullptr));

#if QT_CONFIG(tooltip)
        dsp_man_moduleB_Cur->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\347\224\265\346\265\201", nullptr));
#endif // QT_CONFIG(tooltip)
        dsp_man_moduleB_Cur->setPrefix(QString());
        dsp_man_moduleB_Cur->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " A", nullptr));
#if QT_CONFIG(tooltip)
        cb_man_timeB_water->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\346\214\201\347\273\255\346\227\266\351\227\264", nullptr));
#endif // QT_CONFIG(tooltip)
        cb_man_timeB_water->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " S", nullptr));
        gb_man_waterC->setTitle(QCoreApplication::translate("frmBalanceBox_WM", "\346\250\241\345\235\227C", nullptr));
#if QT_CONFIG(tooltip)
        dsp_man_moduleC_Chl->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\347\224\265\346\265\201", nullptr));
#endif // QT_CONFIG(tooltip)
        dsp_man_moduleC_Chl->setPrefix(QCoreApplication::translate("frmBalanceBox_WM", "\351\200\232\351\201\223\357\274\232", nullptr));
        dsp_man_moduleC_Chl->setSuffix(QString());
        cb_man_moduleC_dir->setItemText(0, QCoreApplication::translate("frmBalanceBox_WM", "\346\224\276\347\224\265", nullptr));
        cb_man_moduleC_dir->setItemText(1, QCoreApplication::translate("frmBalanceBox_WM", "\345\205\205\347\224\265", nullptr));

#if QT_CONFIG(tooltip)
        dsp_man_moduleC_Cur->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\347\224\265\346\265\201", nullptr));
#endif // QT_CONFIG(tooltip)
        dsp_man_moduleC_Cur->setPrefix(QString());
        dsp_man_moduleC_Cur->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " A", nullptr));
#if QT_CONFIG(tooltip)
        cb_man_timeC_water->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\346\214\201\347\273\255\346\227\266\351\227\264", nullptr));
#endif // QT_CONFIG(tooltip)
        cb_man_timeC_water->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " S", nullptr));
        gb_man_waterD->setTitle(QCoreApplication::translate("frmBalanceBox_WM", "\346\250\241\345\235\227D", nullptr));
#if QT_CONFIG(tooltip)
        dsp_man_moduleD_Chl->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\347\224\265\346\265\201", nullptr));
#endif // QT_CONFIG(tooltip)
        dsp_man_moduleD_Chl->setPrefix(QCoreApplication::translate("frmBalanceBox_WM", "\351\200\232\351\201\223\357\274\232", nullptr));
        dsp_man_moduleD_Chl->setSuffix(QString());
        cb_man_moduleD_dir->setItemText(0, QCoreApplication::translate("frmBalanceBox_WM", "\346\224\276\347\224\265", nullptr));
        cb_man_moduleD_dir->setItemText(1, QCoreApplication::translate("frmBalanceBox_WM", "\345\205\205\347\224\265", nullptr));

#if QT_CONFIG(tooltip)
        dsp_man_moduleD_Cur->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\347\224\265\346\265\201", nullptr));
#endif // QT_CONFIG(tooltip)
        dsp_man_moduleD_Cur->setPrefix(QString());
        dsp_man_moduleD_Cur->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " A", nullptr));
#if QT_CONFIG(tooltip)
        cb_man_timeD_water->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\346\214\201\347\273\255\346\227\266\351\227\264", nullptr));
#endif // QT_CONFIG(tooltip)
        cb_man_timeD_water->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " S", nullptr));
        btnManually->setText(QCoreApplication::translate("frmBalanceBox_WM", "\346\211\213\345\212\250\345\235\207\350\241\241", nullptr));
        gForce->setTitle(QCoreApplication::translate("frmBalanceBox_WM", "\345\274\272\345\210\266\345\235\207\350\241\241\345\217\202\346\225\260", nullptr));
        label_21->setText(QCoreApplication::translate("frmBalanceBox_WM", "    \347\224\265\346\265\201", nullptr));
        sb_Force_IValue_WM->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", "A", nullptr));
        label_6->setText(QCoreApplication::translate("frmBalanceBox_WM", "\347\233\256\346\240\207\347\224\265\345\216\213", nullptr));
        dsb_Force_TargetVolt_WM->setPrefix(QString());
        dsb_Force_TargetVolt_WM->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " V", nullptr));
        btnForce->setText(QCoreApplication::translate("frmBalanceBox_WM", "\345\274\272\345\210\266\345\235\207\350\241\241", nullptr));
        gAuto->setTitle(QCoreApplication::translate("frmBalanceBox_WM", "\350\207\252\345\212\250\345\235\207\350\241\241\345\217\202\346\225\260", nullptr));
        cb_auto_dir_M->setItemText(0, QCoreApplication::translate("frmBalanceBox_WM", "\346\224\276\347\224\265", nullptr));
        cb_auto_dir_M->setItemText(1, QCoreApplication::translate("frmBalanceBox_WM", "\345\205\205\347\224\265", nullptr));

        label_22->setText(QCoreApplication::translate("frmBalanceBox_WM", "    \347\224\265\346\265\201", nullptr));
#if QT_CONFIG(tooltip)
        sb_Auto_IValue_M->setToolTip(QString());
#endif // QT_CONFIG(tooltip)
        sb_Auto_IValue_M->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", "A", nullptr));
        label_24->setText(QCoreApplication::translate("frmBalanceBox_WM", "\347\233\256\346\240\207\347\224\265\345\216\213", nullptr));
        dsb_Auto_TargetVolt_M->setPrefix(QString());
        dsb_Auto_TargetVolt_M->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " V", nullptr));
        label_25->setText(QCoreApplication::translate("frmBalanceBox_WM", "\345\206\267\345\215\264\346\227\266\351\227\264", nullptr));
#if QT_CONFIG(tooltip)
        sb_auto_coldtime_M->setToolTip(QString());
#endif // QT_CONFIG(tooltip)
        sb_auto_coldtime_M->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " S", nullptr));
        label_23->setText(QCoreApplication::translate("frmBalanceBox_WM", "Channel:", nullptr));
        cb_Even_Odd_Auto->setText(QCoreApplication::translate("frmBalanceBox_WM", "\345\245\207\345\201\266\344\272\244\346\233\277", nullptr));
        cb_auto_AllSelect->setText(QCoreApplication::translate("frmBalanceBox_WM", "\345\205\250\351\200\211", nullptr));
        gb_Auto_ChannelSelect_M->setTitle(QString());
        cb16_44->setText(QCoreApplication::translate("frmBalanceBox_WM", "1", nullptr));
        cb16_41->setText(QCoreApplication::translate("frmBalanceBox_WM", "7", nullptr));
        cb16_33->setText(QCoreApplication::translate("frmBalanceBox_WM", "8", nullptr));
        cb16_36->setText(QCoreApplication::translate("frmBalanceBox_WM", "16", nullptr));
        cb16_40->setText(QCoreApplication::translate("frmBalanceBox_WM", "13", nullptr));
        cb16_42->setText(QCoreApplication::translate("frmBalanceBox_WM", "10", nullptr));
        cb16_39->setText(QCoreApplication::translate("frmBalanceBox_WM", "6", nullptr));
        cb16_47->setText(QCoreApplication::translate("frmBalanceBox_WM", "14", nullptr));
        cb16_34->setText(QCoreApplication::translate("frmBalanceBox_WM", "11", nullptr));
        cb16_35->setText(QCoreApplication::translate("frmBalanceBox_WM", "12", nullptr));
        cb16_43->setText(QCoreApplication::translate("frmBalanceBox_WM", "5", nullptr));
        cb16_48->setText(QCoreApplication::translate("frmBalanceBox_WM", "4", nullptr));
        cb16_38->setText(QCoreApplication::translate("frmBalanceBox_WM", "2", nullptr));
        cb16_37->setText(QCoreApplication::translate("frmBalanceBox_WM", "3", nullptr));
        cb16_46->setText(QCoreApplication::translate("frmBalanceBox_WM", "9", nullptr));
        cb16_45->setText(QCoreApplication::translate("frmBalanceBox_WM", "15", nullptr));
        label_7->setText(QCoreApplication::translate("frmBalanceBox_WM", "\345\205\205\347\224\265", nullptr));
#if QT_CONFIG(tooltip)
        chgUID_1->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>BMU  ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        chgUID_1->setPrefix(QCoreApplication::translate("frmBalanceBox_WM", "ID\357\274\232", nullptr));
#if QT_CONFIG(tooltip)
        chgCID_1->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>Cell ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        chgCID_1->setPrefix(QCoreApplication::translate("frmBalanceBox_WM", "CH\357\274\232", nullptr));
#if QT_CONFIG(tooltip)
        setI_1_CHg->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>\345\205\205\347\224\265\347\224\265\346\265\201\350\256\276\347\275\256</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        setI_1_CHg->setPrefix(QString());
        setI_1_CHg->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " A", nullptr));
        label_9->setText(QCoreApplication::translate("frmBalanceBox_WM", "\346\224\276\347\224\265", nullptr));
#if QT_CONFIG(tooltip)
        dischgUID_1->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>BMU ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        dischgUID_1->setPrefix(QCoreApplication::translate("frmBalanceBox_WM", "ID\357\274\232", nullptr));
#if QT_CONFIG(tooltip)
        dischgCID_1->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>Cell ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        dischgCID_1->setPrefix(QCoreApplication::translate("frmBalanceBox_WM", "CH\357\274\232", nullptr));
#if QT_CONFIG(tooltip)
        setI_1_DisCHg->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>\346\224\276\347\224\265\347\224\265\346\265\201\350\256\276\347\275\256</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        setI_1_DisCHg->setPrefix(QString());
        setI_1_DisCHg->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " A", nullptr));
#if QT_CONFIG(tooltip)
        setTime_1->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\346\214\201\347\273\255\346\227\266\351\227\264", nullptr));
#endif // QT_CONFIG(tooltip)
        setTime_1->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " S", nullptr));
        label_8->setText(QCoreApplication::translate("frmBalanceBox_WM", "\345\205\205\347\224\265", nullptr));
#if QT_CONFIG(tooltip)
        chgUID_2->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>BMU  ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(tooltip)
        chgCID_2->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>Cell ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        label_10->setText(QCoreApplication::translate("frmBalanceBox_WM", "\346\224\276\347\224\265", nullptr));
#if QT_CONFIG(tooltip)
        dischgUID_2->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>BMU ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(tooltip)
        dischgCID_2->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>Cell ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(tooltip)
        setI_2->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>\345\235\207\350\241\241\347\224\265\346\265\201\350\256\276\347\275\256</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        setI_2->setPrefix(QString());
        setI_2->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " A", nullptr));
#if QT_CONFIG(tooltip)
        setTime_2->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\346\214\201\347\273\255\346\227\266\351\227\264", nullptr));
#endif // QT_CONFIG(tooltip)
        setTime_2->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " S", nullptr));
        label_11->setText(QCoreApplication::translate("frmBalanceBox_WM", "\345\205\205\347\224\265", nullptr));
#if QT_CONFIG(tooltip)
        chgUID_3->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>BMU  ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(tooltip)
        chgCID_3->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>Cell ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        label_12->setText(QCoreApplication::translate("frmBalanceBox_WM", "\346\224\276\347\224\265", nullptr));
#if QT_CONFIG(tooltip)
        dischgUID_3->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>BMU ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(tooltip)
        dischgCID_3->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>Cell ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(tooltip)
        setI_3->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>\345\235\207\350\241\241\347\224\265\346\265\201\350\256\276\347\275\256</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        setI_3->setPrefix(QString());
        setI_3->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " A", nullptr));
#if QT_CONFIG(tooltip)
        setTime_3->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\346\214\201\347\273\255\346\227\266\351\227\264", nullptr));
#endif // QT_CONFIG(tooltip)
        setTime_3->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " S", nullptr));
        label_13->setText(QCoreApplication::translate("frmBalanceBox_WM", "\345\205\205\347\224\265", nullptr));
#if QT_CONFIG(tooltip)
        chgUID_4->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>BMU  ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(tooltip)
        chgCID_4->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>Cell ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        label_14->setText(QCoreApplication::translate("frmBalanceBox_WM", "\346\224\276\347\224\265", nullptr));
#if QT_CONFIG(tooltip)
        dischgUID_4->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>BMU ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(tooltip)
        dischgCID_4->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>Cell ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(tooltip)
        setI_4->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>\345\235\207\350\241\241\347\224\265\346\265\201\350\256\276\347\275\256</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        setI_4->setPrefix(QString());
        setI_4->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " A", nullptr));
#if QT_CONFIG(tooltip)
        setTime_4->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\346\214\201\347\273\255\346\227\266\351\227\264", nullptr));
#endif // QT_CONFIG(tooltip)
        setTime_4->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " S", nullptr));
        label_15->setText(QCoreApplication::translate("frmBalanceBox_WM", "\345\205\205\347\224\265", nullptr));
#if QT_CONFIG(tooltip)
        chgUID_5->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>BMU  ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(tooltip)
        chgCID_5->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>Cell ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        label_16->setText(QCoreApplication::translate("frmBalanceBox_WM", "\346\224\276\347\224\265", nullptr));
#if QT_CONFIG(tooltip)
        dischgUID_5->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>BMU ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(tooltip)
        dischgCID_5->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>Cell ID(\344\273\2161\345\274\200\345\247\213)</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(tooltip)
        setI_5->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "<html><head/><body><p>\345\235\207\350\241\241\347\224\265\346\265\201\350\256\276\347\275\256</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        setI_5->setPrefix(QString());
        setI_5->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " A", nullptr));
#if QT_CONFIG(tooltip)
        setTime_5->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\346\214\201\347\273\255\346\227\266\351\227\264", nullptr));
#endif // QT_CONFIG(tooltip)
        setTime_5->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " S", nullptr));
        btnAuto->setText(QCoreApplication::translate("frmBalanceBox_WM", "\350\207\252\345\212\250\345\235\207\350\241\241", nullptr));
        gManual_Loop->setTitle(QCoreApplication::translate("frmBalanceBox_WM", "\350\275\256\350\257\242\345\235\207\350\241\241\345\217\202\346\225\260", nullptr));
        label_17->setText(QCoreApplication::translate("frmBalanceBox_WM", "BMU ID(\344\273\2161\345\274\200\345\247\213)", nullptr));
        label_19->setText(QCoreApplication::translate("frmBalanceBox_WM", "\350\275\256\350\257\242\346\254\241\346\225\260\357\274\232", nullptr));
        label_18->setText(QCoreApplication::translate("frmBalanceBox_WM", "\350\275\256\350\257\242\351\227\264\351\232\224(ms)", nullptr));
        le_loopInterval->setText(QCoreApplication::translate("frmBalanceBox_WM", "100", nullptr));
        label_2->setText(QCoreApplication::translate("frmBalanceBox_WM", "Channel:", nullptr));
        cb_loop_AllSelect->setText(QCoreApplication::translate("frmBalanceBox_WM", "\345\205\250\351\200\211", nullptr));
        groupBox_loopChl->setTitle(QString());
        cb16_10->setText(QCoreApplication::translate("frmBalanceBox_WM", "8", nullptr));
        cb16_2->setText(QCoreApplication::translate("frmBalanceBox_WM", "11", nullptr));
        cb16_4->setText(QCoreApplication::translate("frmBalanceBox_WM", "12", nullptr));
        cb16_3->setText(QCoreApplication::translate("frmBalanceBox_WM", "16", nullptr));
        cb16_14->setText(QCoreApplication::translate("frmBalanceBox_WM", "3", nullptr));
        cb16_15->setText(QCoreApplication::translate("frmBalanceBox_WM", "2", nullptr));
        cb16_9->setText(QCoreApplication::translate("frmBalanceBox_WM", "6", nullptr));
        cb16_5->setText(QCoreApplication::translate("frmBalanceBox_WM", "13", nullptr));
        cb16_11->setText(QCoreApplication::translate("frmBalanceBox_WM", "7", nullptr));
        cb16_6->setText(QCoreApplication::translate("frmBalanceBox_WM", "10", nullptr));
        cb16_12->setText(QCoreApplication::translate("frmBalanceBox_WM", "5", nullptr));
        cb16_16->setText(QCoreApplication::translate("frmBalanceBox_WM", "1", nullptr));
        cb16->setText(QCoreApplication::translate("frmBalanceBox_WM", "15", nullptr));
        cb16_8->setText(QCoreApplication::translate("frmBalanceBox_WM", "9", nullptr));
        cb16_18->setText(QCoreApplication::translate("frmBalanceBox_WM", "14", nullptr));
        cb16_13->setText(QCoreApplication::translate("frmBalanceBox_WM", "4", nullptr));
        cbDirection_loop->setItemText(0, QCoreApplication::translate("frmBalanceBox_WM", "\346\224\276\347\224\265", nullptr));
        cbDirection_loop->setItemText(1, QCoreApplication::translate("frmBalanceBox_WM", "\345\205\205\347\224\265", nullptr));

#if QT_CONFIG(tooltip)
        cb_curLoop->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\347\224\265\346\265\201", nullptr));
#endif // QT_CONFIG(tooltip)
        cb_curLoop->setPrefix(QString());
        cb_curLoop->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " A", nullptr));
#if QT_CONFIG(tooltip)
        cbtime_loop->setToolTip(QCoreApplication::translate("frmBalanceBox_WM", "\345\235\207\350\241\241\346\214\201\347\273\255\346\227\266\351\227\264", nullptr));
#endif // QT_CONFIG(tooltip)
        cbtime_loop->setSuffix(QCoreApplication::translate("frmBalanceBox_WM", " S", nullptr));
        btnManually_AlternateLoop->setText(QCoreApplication::translate("frmBalanceBox_WM", "\344\272\244\346\233\277\345\235\207\350\241\241", nullptr));
        btnManually_loop->setText(QCoreApplication::translate("frmBalanceBox_WM", "\350\275\256\350\257\242\345\235\207\350\241\241", nullptr));
        (void)frmBalanceBox_WM;
    } // retranslateUi

};

namespace Ui {
    class frmBalanceBox_WM: public Ui_frmBalanceBox_WM {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMBALANCEBOX_WM_H
