/********************************************************************************
** Form generated from reading UI file 'debugrw.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DEBUGRW_H
#define UI_DEBUGRW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_DebugRW
{
public:
    QVBoxLayout *verticalLayout;
    QGroupBox *gp_R;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *le_rAddr;
    QSpacerItem *horizontalSpacer;
    QLabel *label_2;
    QSpinBox *sp_rLen;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *pb_read;
    QGroupBox *gp_W;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_4;
    QLineEdit *le_wAddr;
    QSpacerItem *horizontalSpacer_5;
    QPushButton *pb_write;
    QCheckBox *chk_wBytes;
    QGroupBox *gp_wBytes;
    QVBoxLayout *verticalLayout_4;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_5;
    QSpinBox *sp_wLen;
    QSpacerItem *horizontalSpacer_3;
    QLabel *label_8;
    QLineEdit *te_write;
    QCheckBox *chk_wBits;
    QGroupBox *gp_wBits;
    QVBoxLayout *verticalLayout_5;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_6;
    QLineEdit *le_wMask;
    QSpacerItem *horizontalSpacer_7;
    QLabel *label_7;
    QLineEdit *le_wBits;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_3;
    QSpacerItem *horizontalSpacer_4;
    QPushButton *pb_clear;
    QTextEdit *log;

    void setupUi(QWidget *DebugRW)
    {
        if (DebugRW->objectName().isEmpty())
            DebugRW->setObjectName(QString::fromUtf8("DebugRW"));
        DebugRW->resize(385, 478);
        verticalLayout = new QVBoxLayout(DebugRW);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        gp_R = new QGroupBox(DebugRW);
        gp_R->setObjectName(QString::fromUtf8("gp_R"));
        verticalLayout_2 = new QVBoxLayout(gp_R);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label = new QLabel(gp_R);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout->addWidget(label);

        le_rAddr = new QLineEdit(gp_R);
        le_rAddr->setObjectName(QString::fromUtf8("le_rAddr"));
        le_rAddr->setMinimumSize(QSize(85, 0));
        le_rAddr->setMaximumSize(QSize(85, 16777215));

        horizontalLayout->addWidget(le_rAddr);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        label_2 = new QLabel(gp_R);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout->addWidget(label_2);

        sp_rLen = new QSpinBox(gp_R);
        sp_rLen->setObjectName(QString::fromUtf8("sp_rLen"));
        sp_rLen->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_rLen->setMinimum(1);
        sp_rLen->setMaximum(65535);

        horizontalLayout->addWidget(sp_rLen);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);

        pb_read = new QPushButton(gp_R);
        pb_read->setObjectName(QString::fromUtf8("pb_read"));

        horizontalLayout->addWidget(pb_read);


        verticalLayout_2->addLayout(horizontalLayout);


        verticalLayout->addWidget(gp_R);

        gp_W = new QGroupBox(DebugRW);
        gp_W->setObjectName(QString::fromUtf8("gp_W"));
        verticalLayout_3 = new QVBoxLayout(gp_W);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_4 = new QLabel(gp_W);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout_4->addWidget(label_4);

        le_wAddr = new QLineEdit(gp_W);
        le_wAddr->setObjectName(QString::fromUtf8("le_wAddr"));
        le_wAddr->setMinimumSize(QSize(85, 0));
        le_wAddr->setMaximumSize(QSize(85, 16777215));

        horizontalLayout_4->addWidget(le_wAddr);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_5);

        pb_write = new QPushButton(gp_W);
        pb_write->setObjectName(QString::fromUtf8("pb_write"));

        horizontalLayout_4->addWidget(pb_write);


        verticalLayout_3->addLayout(horizontalLayout_4);

        chk_wBytes = new QCheckBox(gp_W);
        chk_wBytes->setObjectName(QString::fromUtf8("chk_wBytes"));

        verticalLayout_3->addWidget(chk_wBytes);

        gp_wBytes = new QGroupBox(gp_W);
        gp_wBytes->setObjectName(QString::fromUtf8("gp_wBytes"));
        verticalLayout_4 = new QVBoxLayout(gp_wBytes);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label_5 = new QLabel(gp_wBytes);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        horizontalLayout_2->addWidget(label_5);

        sp_wLen = new QSpinBox(gp_wBytes);
        sp_wLen->setObjectName(QString::fromUtf8("sp_wLen"));
        sp_wLen->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sp_wLen->setMinimum(1);
        sp_wLen->setMaximum(65535);
        sp_wLen->setValue(4);

        horizontalLayout_2->addWidget(sp_wLen);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_3);


        verticalLayout_4->addLayout(horizontalLayout_2);

        label_8 = new QLabel(gp_wBytes);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        verticalLayout_4->addWidget(label_8);

        te_write = new QLineEdit(gp_wBytes);
        te_write->setObjectName(QString::fromUtf8("te_write"));

        verticalLayout_4->addWidget(te_write);


        verticalLayout_3->addWidget(gp_wBytes);

        chk_wBits = new QCheckBox(gp_W);
        chk_wBits->setObjectName(QString::fromUtf8("chk_wBits"));

        verticalLayout_3->addWidget(chk_wBits);

        gp_wBits = new QGroupBox(gp_W);
        gp_wBits->setObjectName(QString::fromUtf8("gp_wBits"));
        verticalLayout_5 = new QVBoxLayout(gp_wBits);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_6 = new QLabel(gp_wBits);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        horizontalLayout_3->addWidget(label_6);

        le_wMask = new QLineEdit(gp_wBits);
        le_wMask->setObjectName(QString::fromUtf8("le_wMask"));

        horizontalLayout_3->addWidget(le_wMask);

        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_7);

        label_7 = new QLabel(gp_wBits);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        horizontalLayout_3->addWidget(label_7);

        le_wBits = new QLineEdit(gp_wBits);
        le_wBits->setObjectName(QString::fromUtf8("le_wBits"));

        horizontalLayout_3->addWidget(le_wBits);


        verticalLayout_5->addLayout(horizontalLayout_3);


        verticalLayout_3->addWidget(gp_wBits);


        verticalLayout->addWidget(gp_W);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label_3 = new QLabel(DebugRW);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_5->addWidget(label_3);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_4);

        pb_clear = new QPushButton(DebugRW);
        pb_clear->setObjectName(QString::fromUtf8("pb_clear"));

        horizontalLayout_5->addWidget(pb_clear);


        verticalLayout->addLayout(horizontalLayout_5);

        log = new QTextEdit(DebugRW);
        log->setObjectName(QString::fromUtf8("log"));
        QFont font;
        font.setFamily(QString::fromUtf8("\351\273\221\344\275\223"));
        font.setKerning(false);
        log->setFont(font);
        log->setReadOnly(true);

        verticalLayout->addWidget(log);


        retranslateUi(DebugRW);

        QMetaObject::connectSlotsByName(DebugRW);
    } // setupUi

    void retranslateUi(QWidget *DebugRW)
    {
        DebugRW->setWindowTitle(QCoreApplication::translate("DebugRW", "Form", nullptr));
        gp_R->setTitle(QCoreApplication::translate("DebugRW", "\350\257\273\345\217\226", nullptr));
        label->setText(QCoreApplication::translate("DebugRW", "\350\265\267\345\247\213\345\234\260\345\235\200\357\274\232", nullptr));
        le_rAddr->setText(QCoreApplication::translate("DebugRW", "0x2000 0000", nullptr));
        label_2->setText(QCoreApplication::translate("DebugRW", "\346\225\260\346\215\256\351\225\277\345\272\246", nullptr));
        pb_read->setText(QCoreApplication::translate("DebugRW", "\350\257\273\345\217\226", nullptr));
        gp_W->setTitle(QCoreApplication::translate("DebugRW", "\345\206\231\345\205\245", nullptr));
        label_4->setText(QCoreApplication::translate("DebugRW", "\350\265\267\345\247\213\345\234\260\345\235\200\357\274\232", nullptr));
        le_wAddr->setText(QCoreApplication::translate("DebugRW", "0x2000 0000", nullptr));
        pb_write->setText(QCoreApplication::translate("DebugRW", "\345\206\231\345\205\245", nullptr));
        chk_wBytes->setText(QCoreApplication::translate("DebugRW", "\346\214\211\345\255\227\350\212\202\345\206\231\345\205\245", nullptr));
        gp_wBytes->setTitle(QCoreApplication::translate("DebugRW", "\346\214\211\345\255\227\350\212\202\345\206\231\345\205\245", nullptr));
        label_5->setText(QCoreApplication::translate("DebugRW", "\346\225\260\346\215\256\351\225\277\345\272\246", nullptr));
        label_8->setText(QCoreApplication::translate("DebugRW", "\345\206\231\345\205\245\346\225\260\346\215\256\357\274\232(\345\255\227\350\212\202\346\216\222\345\272\217\344\275\216\345\255\227\350\212\202\345\234\250\345\211\215\357\274\214\347\251\272\346\240\274\345\210\206\351\232\224)", nullptr));
        te_write->setText(QCoreApplication::translate("DebugRW", "01 02 03 04", nullptr));
        chk_wBits->setText(QCoreApplication::translate("DebugRW", "\346\214\211\344\275\215\345\206\231\345\205\245", nullptr));
        gp_wBits->setTitle(QCoreApplication::translate("DebugRW", "\346\214\211\344\275\215\345\206\231\345\205\245", nullptr));
        label_6->setText(QCoreApplication::translate("DebugRW", "\346\216\251\347\240\201\357\274\232", nullptr));
        le_wMask->setText(QCoreApplication::translate("DebugRW", "0xFF", nullptr));
        label_7->setText(QCoreApplication::translate("DebugRW", "\344\275\215\345\200\274\357\274\232", nullptr));
        le_wBits->setText(QCoreApplication::translate("DebugRW", "0xFF", nullptr));
        label_3->setText(QCoreApplication::translate("DebugRW", "\350\257\273\345\206\231\350\256\260\345\275\225\357\274\232", nullptr));
        pb_clear->setText(QCoreApplication::translate("DebugRW", "\346\270\205\347\251\272", nullptr));
        log->setHtml(QCoreApplication::translate("DebugRW", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"hr { height: 1px; border-width: 0; }\n"
"li.unchecked::marker { content: \"\\2610\"; }\n"
"li.checked::marker { content: \"\\2612\"; }\n"
"</style></head><body style=\" font-family:'\351\273\221\344\275\223'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p></body></html>", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DebugRW: public Ui_DebugRW {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DEBUGRW_H
