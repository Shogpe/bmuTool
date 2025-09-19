/********************************************************************************
** Form generated from reading UI file 'localidsetform.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOCALIDSETFORM_H
#define UI_LOCALIDSETFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_LocalIDSetForm
{
public:
    QVBoxLayout *verticalLayout_3;
    QGroupBox *gb_localIDSet;
    QVBoxLayout *verticalLayout_2;
    QVBoxLayout *verticalLayout;
    QFrame *frame;
    QHBoxLayout *horizontalLayout;
    QSplitter *splitter;
    QLabel *label;
    QComboBox *cb_setID;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QLabel *label_3;
    QLabel *label_4;
    QLabel *label_5;
    QLabel *label_6;
    QComboBox *cb_setCodeYear;
    QComboBox *cb_setCodeMonth;
    QComboBox *cb_setCodeDay;
    QLineEdit *le_setCodeNum;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *pb_localIDlock;
    QSpacerItem *horizontalSpacer;
    QPushButton *pb_localIUnDlock;

    void setupUi(QWidget *LocalIDSetForm)
    {
        if (LocalIDSetForm->objectName().isEmpty())
            LocalIDSetForm->setObjectName(QString::fromUtf8("LocalIDSetForm"));
        LocalIDSetForm->resize(312, 164);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(LocalIDSetForm->sizePolicy().hasHeightForWidth());
        LocalIDSetForm->setSizePolicy(sizePolicy);
        LocalIDSetForm->setMaximumSize(QSize(312, 164));
        verticalLayout_3 = new QVBoxLayout(LocalIDSetForm);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_3->setContentsMargins(2, 0, 2, 0);
        gb_localIDSet = new QGroupBox(LocalIDSetForm);
        gb_localIDSet->setObjectName(QString::fromUtf8("gb_localIDSet"));
        sizePolicy.setHeightForWidth(gb_localIDSet->sizePolicy().hasHeightForWidth());
        gb_localIDSet->setSizePolicy(sizePolicy);
        verticalLayout_2 = new QVBoxLayout(gb_localIDSet);
        verticalLayout_2->setSpacing(0);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setSizeConstraint(QLayout::SetFixedSize);
        frame = new QFrame(gb_localIDSet);
        frame->setObjectName(QString::fromUtf8("frame"));
        sizePolicy.setHeightForWidth(frame->sizePolicy().hasHeightForWidth());
        frame->setSizePolicy(sizePolicy);
        frame->setFrameShape(QFrame::Box);
        frame->setFrameShadow(QFrame::Raised);
        horizontalLayout = new QHBoxLayout(frame);
        horizontalLayout->setSpacing(2);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setSizeConstraint(QLayout::SetNoConstraint);
        horizontalLayout->setContentsMargins(2, 2, 2, 2);
        splitter = new QSplitter(frame);
        splitter->setObjectName(QString::fromUtf8("splitter"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(splitter->sizePolicy().hasHeightForWidth());
        splitter->setSizePolicy(sizePolicy1);
        splitter->setOrientation(Qt::Horizontal);
        label = new QLabel(splitter);
        label->setObjectName(QString::fromUtf8("label"));
        splitter->addWidget(label);
        cb_setID = new QComboBox(splitter);
        cb_setID->setObjectName(QString::fromUtf8("cb_setID"));
        splitter->addWidget(cb_setID);

        horizontalLayout->addWidget(splitter);


        verticalLayout->addWidget(frame);

        groupBox = new QGroupBox(gb_localIDSet);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        sizePolicy.setHeightForWidth(groupBox->sizePolicy().hasHeightForWidth());
        groupBox->setSizePolicy(sizePolicy);
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setHorizontalSpacing(6);
        gridLayout->setVerticalSpacing(0);
        gridLayout->setContentsMargins(2, 2, 2, 2);
        label_3 = new QLabel(groupBox);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        gridLayout->addWidget(label_3, 0, 0, 1, 1);

        label_4 = new QLabel(groupBox);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        gridLayout->addWidget(label_4, 0, 1, 1, 1);

        label_5 = new QLabel(groupBox);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        gridLayout->addWidget(label_5, 0, 2, 1, 1);

        label_6 = new QLabel(groupBox);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        gridLayout->addWidget(label_6, 0, 3, 1, 1);

        cb_setCodeYear = new QComboBox(groupBox);
        cb_setCodeYear->setObjectName(QString::fromUtf8("cb_setCodeYear"));

        gridLayout->addWidget(cb_setCodeYear, 1, 0, 1, 1);

        cb_setCodeMonth = new QComboBox(groupBox);
        cb_setCodeMonth->setObjectName(QString::fromUtf8("cb_setCodeMonth"));

        gridLayout->addWidget(cb_setCodeMonth, 1, 1, 1, 1);

        cb_setCodeDay = new QComboBox(groupBox);
        cb_setCodeDay->setObjectName(QString::fromUtf8("cb_setCodeDay"));

        gridLayout->addWidget(cb_setCodeDay, 1, 2, 1, 1);

        le_setCodeNum = new QLineEdit(groupBox);
        le_setCodeNum->setObjectName(QString::fromUtf8("le_setCodeNum"));

        gridLayout->addWidget(le_setCodeNum, 1, 3, 1, 1);


        verticalLayout->addWidget(groupBox);


        verticalLayout_2->addLayout(verticalLayout);


        verticalLayout_3->addWidget(gb_localIDSet);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(0);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setSizeConstraint(QLayout::SetMinimumSize);
        pb_localIDlock = new QPushButton(LocalIDSetForm);
        pb_localIDlock->setObjectName(QString::fromUtf8("pb_localIDlock"));

        horizontalLayout_2->addWidget(pb_localIDlock);

        horizontalSpacer = new QSpacerItem(128, 15, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        pb_localIUnDlock = new QPushButton(LocalIDSetForm);
        pb_localIUnDlock->setObjectName(QString::fromUtf8("pb_localIUnDlock"));

        horizontalLayout_2->addWidget(pb_localIUnDlock);


        verticalLayout_3->addLayout(horizontalLayout_2);


        retranslateUi(LocalIDSetForm);

        cb_setID->setCurrentIndex(-1);
        cb_setCodeYear->setCurrentIndex(-1);
        cb_setCodeMonth->setCurrentIndex(-1);
        cb_setCodeDay->setCurrentIndex(-1);


        QMetaObject::connectSlotsByName(LocalIDSetForm);
    } // setupUi

    void retranslateUi(QWidget *LocalIDSetForm)
    {
        LocalIDSetForm->setWindowTitle(QCoreApplication::translate("LocalIDSetForm", "Form", nullptr));
        gb_localIDSet->setTitle(QCoreApplication::translate("LocalIDSetForm", "\345\217\202\346\225\260\350\256\276\347\275\256", nullptr));
        label->setText(QCoreApplication::translate("LocalIDSetForm", "ID\345\200\274\357\274\232", nullptr));
        cb_setID->setCurrentText(QString());
        groupBox->setTitle(QCoreApplication::translate("LocalIDSetForm", "\346\235\241\347\240\201", nullptr));
        label_3->setText(QCoreApplication::translate("LocalIDSetForm", "\345\271\264\357\274\232", nullptr));
        label_4->setText(QCoreApplication::translate("LocalIDSetForm", "\346\234\210\357\274\232", nullptr));
        label_5->setText(QCoreApplication::translate("LocalIDSetForm", "\346\227\245\357\274\232", nullptr));
        label_6->setText(QCoreApplication::translate("LocalIDSetForm", "\347\224\237\344\272\247\345\272\217\345\217\267\357\274\232", nullptr));
        cb_setCodeYear->setCurrentText(QString());
        cb_setCodeMonth->setCurrentText(QString());
        cb_setCodeDay->setCurrentText(QString());
        pb_localIDlock->setText(QCoreApplication::translate("LocalIDSetForm", "\345\234\260\345\235\200\350\256\276\345\256\232", nullptr));
        pb_localIUnDlock->setText(QCoreApplication::translate("LocalIDSetForm", "\350\247\243\351\224\201\350\256\276\345\256\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LocalIDSetForm: public Ui_LocalIDSetForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOCALIDSETFORM_H
