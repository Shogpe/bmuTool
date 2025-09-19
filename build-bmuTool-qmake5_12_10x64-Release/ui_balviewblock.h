/********************************************************************************
** Form generated from reading UI file 'balviewblock.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_BALVIEWBLOCK_H
#define UI_BALVIEWBLOCK_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_BalViewBlock
{
public:
    QHBoxLayout *horizontalLayout;
    QLabel *lb_id;
    QLabel *label;
    QLabel *lb_volt;
    QLabel *label_2;
    QLabel *lb_stat;

    void setupUi(QWidget *BalViewBlock)
    {
        if (BalViewBlock->objectName().isEmpty())
            BalViewBlock->setObjectName(QString::fromUtf8("BalViewBlock"));
        BalViewBlock->resize(67, 16);
        QSizePolicy sizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(BalViewBlock->sizePolicy().hasHeightForWidth());
        BalViewBlock->setSizePolicy(sizePolicy);
        horizontalLayout = new QHBoxLayout(BalViewBlock);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        lb_id = new QLabel(BalViewBlock);
        lb_id->setObjectName(QString::fromUtf8("lb_id"));
        lb_id->setMinimumSize(QSize(10, 0));
        QFont font;
        font.setPointSize(8);
        lb_id->setFont(font);
        lb_id->setAlignment(Qt::AlignCenter);

        horizontalLayout->addWidget(lb_id);

        label = new QLabel(BalViewBlock);
        label->setObjectName(QString::fromUtf8("label"));
        label->setStyleSheet(QString::fromUtf8("color: rgb(149, 149, 149);"));
        label->setAlignment(Qt::AlignCenter);

        horizontalLayout->addWidget(label);

        lb_volt = new QLabel(BalViewBlock);
        lb_volt->setObjectName(QString::fromUtf8("lb_volt"));
        lb_volt->setMinimumSize(QSize(10, 0));
        QFont font1;
        font1.setPointSize(10);
        font1.setBold(false);
        lb_volt->setFont(font1);
        lb_volt->setAlignment(Qt::AlignCenter);

        horizontalLayout->addWidget(lb_volt);

        label_2 = new QLabel(BalViewBlock);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setStyleSheet(QString::fromUtf8("color: rgb(149, 149, 149);"));
        label_2->setAlignment(Qt::AlignCenter);

        horizontalLayout->addWidget(label_2);

        lb_stat = new QLabel(BalViewBlock);
        lb_stat->setObjectName(QString::fromUtf8("lb_stat"));
        lb_stat->setMinimumSize(QSize(10, 0));
        lb_stat->setAlignment(Qt::AlignCenter);

        horizontalLayout->addWidget(lb_stat);

        horizontalLayout->setStretch(0, 1);
        horizontalLayout->setStretch(2, 6);
        horizontalLayout->setStretch(4, 6);

        retranslateUi(BalViewBlock);

        QMetaObject::connectSlotsByName(BalViewBlock);
    } // setupUi

    void retranslateUi(QWidget *BalViewBlock)
    {
        BalViewBlock->setWindowTitle(QCoreApplication::translate("BalViewBlock", "Form", nullptr));
        lb_id->setText(QCoreApplication::translate("BalViewBlock", "id", nullptr));
        label->setText(QCoreApplication::translate("BalViewBlock", "|", nullptr));
        lb_volt->setText(QCoreApplication::translate("BalViewBlock", "volt", nullptr));
        label_2->setText(QCoreApplication::translate("BalViewBlock", "|", nullptr));
        lb_stat->setText(QCoreApplication::translate("BalViewBlock", "state", nullptr));
    } // retranslateUi

};

namespace Ui {
    class BalViewBlock: public Ui_BalViewBlock {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_BALVIEWBLOCK_H
