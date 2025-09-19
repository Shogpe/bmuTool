/********************************************************************************
** Form generated from reading UI file 'resoveform.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_RESOVEFORM_H
#define UI_RESOVEFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ResoveForm
{
public:
    QVBoxLayout *verticalLayout_4;
    QHBoxLayout *horizontalLayout_2;
    QCheckBox *chk_keepTop;
    QSpacerItem *horizontalSpacer;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout;
    QVBoxLayout *verticalLayout_2;
    QLabel *lb_res;
    QTableWidget *tb_res;
    QPushButton *pb_expend;
    QVBoxLayout *verticalLayout;
    QLabel *lb_std;
    QTableWidget *tb_std;

    void setupUi(QWidget *ResoveForm)
    {
        if (ResoveForm->objectName().isEmpty())
            ResoveForm->setObjectName(QString::fromUtf8("ResoveForm"));
        ResoveForm->resize(191, 605);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(ResoveForm->sizePolicy().hasHeightForWidth());
        ResoveForm->setSizePolicy(sizePolicy);
        ResoveForm->setMinimumSize(QSize(0, 0));
        verticalLayout_4 = new QVBoxLayout(ResoveForm);
        verticalLayout_4->setSpacing(2);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        verticalLayout_4->setContentsMargins(2, 2, 2, 2);
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        chk_keepTop = new QCheckBox(ResoveForm);
        chk_keepTop->setObjectName(QString::fromUtf8("chk_keepTop"));

        horizontalLayout_2->addWidget(chk_keepTop);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::MinimumExpanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);


        verticalLayout_4->addLayout(horizontalLayout_2);

        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setSizeConstraint(QLayout::SetMinimumSize);
        lb_res = new QLabel(ResoveForm);
        lb_res->setObjectName(QString::fromUtf8("lb_res"));
        QSizePolicy sizePolicy1(QSizePolicy::Minimum, QSizePolicy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(lb_res->sizePolicy().hasHeightForWidth());
        lb_res->setSizePolicy(sizePolicy1);
        lb_res->setMinimumSize(QSize(0, 0));

        verticalLayout_2->addWidget(lb_res);

        tb_res = new QTableWidget(ResoveForm);
        tb_res->setObjectName(QString::fromUtf8("tb_res"));
        sizePolicy.setHeightForWidth(tb_res->sizePolicy().hasHeightForWidth());
        tb_res->setSizePolicy(sizePolicy);
        tb_res->setMinimumSize(QSize(0, 550));
        QFont font;
        font.setPointSize(9);
        tb_res->setFont(font);
        tb_res->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        tb_res->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tb_res->setTabKeyNavigation(false);
        tb_res->setProperty("showDropIndicator", QVariant(false));
        tb_res->setDragDropOverwriteMode(false);
        tb_res->horizontalHeader()->setCascadingSectionResizes(false);

        verticalLayout_2->addWidget(tb_res);


        horizontalLayout->addLayout(verticalLayout_2);

        pb_expend = new QPushButton(ResoveForm);
        pb_expend->setObjectName(QString::fromUtf8("pb_expend"));
        QSizePolicy sizePolicy2(QSizePolicy::Minimum, QSizePolicy::Expanding);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(pb_expend->sizePolicy().hasHeightForWidth());
        pb_expend->setSizePolicy(sizePolicy2);
        pb_expend->setMinimumSize(QSize(25, 0));
        pb_expend->setMaximumSize(QSize(25, 16777215));

        horizontalLayout->addWidget(pb_expend);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setSizeConstraint(QLayout::SetMinimumSize);
        lb_std = new QLabel(ResoveForm);
        lb_std->setObjectName(QString::fromUtf8("lb_std"));
        QSizePolicy sizePolicy3(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(lb_std->sizePolicy().hasHeightForWidth());
        lb_std->setSizePolicy(sizePolicy3);
        lb_std->setMinimumSize(QSize(0, 0));

        verticalLayout->addWidget(lb_std);

        tb_std = new QTableWidget(ResoveForm);
        tb_std->setObjectName(QString::fromUtf8("tb_std"));
        sizePolicy.setHeightForWidth(tb_std->sizePolicy().hasHeightForWidth());
        tb_std->setSizePolicy(sizePolicy);
        tb_std->setMinimumSize(QSize(0, 550));
        tb_std->setFont(font);
        tb_std->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        tb_std->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tb_std->setTabKeyNavigation(false);
        tb_std->setProperty("showDropIndicator", QVariant(false));
        tb_std->setDragDropOverwriteMode(false);
        tb_std->horizontalHeader()->setCascadingSectionResizes(false);

        verticalLayout->addWidget(tb_std);


        horizontalLayout->addLayout(verticalLayout);


        verticalLayout_3->addLayout(horizontalLayout);


        verticalLayout_4->addLayout(verticalLayout_3);


        retranslateUi(ResoveForm);

        QMetaObject::connectSlotsByName(ResoveForm);
    } // setupUi

    void retranslateUi(QWidget *ResoveForm)
    {
        ResoveForm->setWindowTitle(QCoreApplication::translate("ResoveForm", "Form", nullptr));
        chk_keepTop->setText(QCoreApplication::translate("ResoveForm", "\347\275\256\351\241\266\347\252\227\345\217\243", nullptr));
        lb_res->setText(QCoreApplication::translate("ResoveForm", "\350\247\243\346\236\220\347\273\223\346\236\234\357\274\232", nullptr));
        pb_expend->setText(QCoreApplication::translate("ResoveForm", ">", nullptr));
        lb_std->setText(QCoreApplication::translate("ResoveForm", "\345\215\217\350\256\256\345\206\205\345\256\271\357\274\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ResoveForm: public Ui_ResoveForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_RESOVEFORM_H
