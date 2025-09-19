/********************************************************************************
** Form generated from reading UI file 'dataplot.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DATAPLOT_H
#define UI_DATAPLOT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_dataPlot
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_2;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *otherly;
    QLabel *label;
    QCheckBox *chkSelAll;
    QWidget *chkW;
    QWidget *widget;
    QHBoxLayout *horizontalLayout;
    QCheckBox *chkRoll;
    QCheckBox *chkFix;
    QCheckBox *chkCursor;
    QPushButton *clearAll;
    QSpacerItem *horizontalSpacer;
    QLabel *label_2;
    QFrame *line;
    QVBoxLayout *verticalLayout_3;
    QWidget *dataWidget;
    QSpacerItem *verticalSpacer_2;
    QSpacerItem *verticalSpacer;
    QFrame *line_2;

    void setupUi(QWidget *dataPlot)
    {
        if (dataPlot->objectName().isEmpty())
            dataPlot->setObjectName(QString::fromUtf8("dataPlot"));
        dataPlot->resize(753, 334);
        verticalLayout = new QVBoxLayout(dataPlot);
        verticalLayout->setSpacing(2);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(2, 2, 2, 2);
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(1);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        otherly = new QHBoxLayout();
        otherly->setObjectName(QString::fromUtf8("otherly"));
        label = new QLabel(dataPlot);
        label->setObjectName(QString::fromUtf8("label"));

        otherly->addWidget(label);

        chkSelAll = new QCheckBox(dataPlot);
        chkSelAll->setObjectName(QString::fromUtf8("chkSelAll"));
        chkSelAll->setChecked(true);

        otherly->addWidget(chkSelAll);

        chkW = new QWidget(dataPlot);
        chkW->setObjectName(QString::fromUtf8("chkW"));

        otherly->addWidget(chkW);


        verticalLayout_2->addLayout(otherly);

        widget = new QWidget(dataPlot);
        widget->setObjectName(QString::fromUtf8("widget"));

        verticalLayout_2->addWidget(widget);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        chkRoll = new QCheckBox(dataPlot);
        chkRoll->setObjectName(QString::fromUtf8("chkRoll"));
        QFont font;
        font.setBold(true);
        chkRoll->setFont(font);
        chkRoll->setChecked(true);

        horizontalLayout->addWidget(chkRoll);

        chkFix = new QCheckBox(dataPlot);
        chkFix->setObjectName(QString::fromUtf8("chkFix"));
        chkFix->setFont(font);
        chkFix->setChecked(true);

        horizontalLayout->addWidget(chkFix);

        chkCursor = new QCheckBox(dataPlot);
        chkCursor->setObjectName(QString::fromUtf8("chkCursor"));
        chkCursor->setFont(font);
        chkCursor->setChecked(true);

        horizontalLayout->addWidget(chkCursor);

        clearAll = new QPushButton(dataPlot);
        clearAll->setObjectName(QString::fromUtf8("clearAll"));

        horizontalLayout->addWidget(clearAll);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        label_2 = new QLabel(dataPlot);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout->addWidget(label_2);


        verticalLayout_2->addLayout(horizontalLayout);


        horizontalLayout_2->addLayout(verticalLayout_2);

        line = new QFrame(dataPlot);
        line->setObjectName(QString::fromUtf8("line"));
        line->setFrameShape(QFrame::VLine);
        line->setFrameShadow(QFrame::Sunken);

        horizontalLayout_2->addWidget(line);

        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setSpacing(2);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        dataWidget = new QWidget(dataPlot);
        dataWidget->setObjectName(QString::fromUtf8("dataWidget"));
        dataWidget->setMinimumSize(QSize(120, 0));
        dataWidget->setMaximumSize(QSize(120, 16777215));

        verticalLayout_3->addWidget(dataWidget);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_3->addItem(verticalSpacer_2);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_3->addItem(verticalSpacer);


        horizontalLayout_2->addLayout(verticalLayout_3);


        verticalLayout->addLayout(horizontalLayout_2);

        line_2 = new QFrame(dataPlot);
        line_2->setObjectName(QString::fromUtf8("line_2"));
        line_2->setFrameShape(QFrame::HLine);
        line_2->setFrameShadow(QFrame::Sunken);

        verticalLayout->addWidget(line_2);


        retranslateUi(dataPlot);

        QMetaObject::connectSlotsByName(dataPlot);
    } // setupUi

    void retranslateUi(QWidget *dataPlot)
    {
        dataPlot->setWindowTitle(QCoreApplication::translate("dataPlot", "Form", nullptr));
        label->setText(QCoreApplication::translate("dataPlot", "data none:", nullptr));
        chkSelAll->setText(QCoreApplication::translate("dataPlot", "\345\205\250\351\200\211", nullptr));
        chkRoll->setText(QCoreApplication::translate("dataPlot", "\346\273\232\345\212\250", nullptr));
        chkFix->setText(QCoreApplication::translate("dataPlot", "\351\224\201\345\256\232\347\272\265\350\275\264(\350\207\252\345\212\250\350\260\203\346\225\264)", nullptr));
        chkCursor->setText(QCoreApplication::translate("dataPlot", "\345\205\211\346\240\207", nullptr));
        clearAll->setText(QCoreApplication::translate("dataPlot", "\346\270\205\347\251\272\346\225\260\346\215\256", nullptr));
        label_2->setText(QCoreApplication::translate("dataPlot", "\350\257\264\346\230\216\357\274\232\346\273\232\350\275\256\346\250\252\345\220\221\347\274\251\346\224\276\357\274\214ctrl+\346\273\232\350\275\256\347\272\265\345\220\221\347\274\251\346\224\276\n"
"\345\217\226\346\266\210\345\213\276\351\200\211\342\200\234\346\273\232\345\212\250\342\200\235\343\200\201\342\200\234\351\224\201\345\256\232\347\272\265\350\275\264\342\200\235\347\224\273\351\235\242\345\217\257\344\273\245\346\213\226\345\212\250", nullptr));
    } // retranslateUi

};

namespace Ui {
    class dataPlot: public Ui_dataPlot {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DATAPLOT_H
