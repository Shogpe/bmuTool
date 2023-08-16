/********************************************************************************
** Form generated from reading UI file 'frmsavelog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRMSAVELOG_H
#define UI_FRMSAVELOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_frmSaveLog
{
public:
    QHBoxLayout *horizontalLayout;
    QTextEdit *txtMain;
    QFrame *frame;
    QVBoxLayout *verticalLayout;
    QGridLayout *gridLayout;
    QLineEdit *txtPort;
    QComboBox *cboxSize;
    QComboBox *cboxRow;
    QLabel *labRow_2;
    QLabel *labSize;
    QLabel *labRow;
    QComboBox *cboxViewRows;
    QLabel *labPort;
    QListWidget *listType;
    QRadioButton *rb_LogtoFile;
    QRadioButton *rb_LogtoNet;
    QRadioButton *rb_LogtoForm;
    QRadioButton *rb_LogCancel;
    QPushButton *btnLog;

    void setupUi(QWidget *frmSaveLog)
    {
        if (frmSaveLog->objectName().isEmpty())
            frmSaveLog->setObjectName(QString::fromUtf8("frmSaveLog"));
        frmSaveLog->resize(991, 710);
        horizontalLayout = new QHBoxLayout(frmSaveLog);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        txtMain = new QTextEdit(frmSaveLog);
        txtMain->setObjectName(QString::fromUtf8("txtMain"));

        horizontalLayout->addWidget(txtMain);

        frame = new QFrame(frmSaveLog);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setMinimumSize(QSize(200, 0));
        frame->setMaximumSize(QSize(200, 16777215));
        frame->setFrameShape(QFrame::Box);
        frame->setFrameShadow(QFrame::Sunken);
        verticalLayout = new QVBoxLayout(frame);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        gridLayout = new QGridLayout();
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        txtPort = new QLineEdit(frame);
        txtPort->setObjectName(QString::fromUtf8("txtPort"));

        gridLayout->addWidget(txtPort, 2, 1, 1, 1);

        cboxSize = new QComboBox(frame);
        cboxSize->setObjectName(QString::fromUtf8("cboxSize"));

        gridLayout->addWidget(cboxSize, 0, 1, 1, 1);

        cboxRow = new QComboBox(frame);
        cboxRow->setObjectName(QString::fromUtf8("cboxRow"));

        gridLayout->addWidget(cboxRow, 1, 1, 1, 1);

        labRow_2 = new QLabel(frame);
        labRow_2->setObjectName(QString::fromUtf8("labRow_2"));

        gridLayout->addWidget(labRow_2, 4, 0, 1, 1);

        labSize = new QLabel(frame);
        labSize->setObjectName(QString::fromUtf8("labSize"));

        gridLayout->addWidget(labSize, 0, 0, 1, 1);

        labRow = new QLabel(frame);
        labRow->setObjectName(QString::fromUtf8("labRow"));

        gridLayout->addWidget(labRow, 1, 0, 1, 1);

        cboxViewRows = new QComboBox(frame);
        cboxViewRows->setObjectName(QString::fromUtf8("cboxViewRows"));

        gridLayout->addWidget(cboxViewRows, 4, 1, 1, 1);

        labPort = new QLabel(frame);
        labPort->setObjectName(QString::fromUtf8("labPort"));

        gridLayout->addWidget(labPort, 2, 0, 1, 1);


        verticalLayout->addLayout(gridLayout);

        listType = new QListWidget(frame);
        listType->setObjectName(QString::fromUtf8("listType"));

        verticalLayout->addWidget(listType);

        rb_LogtoFile = new QRadioButton(frame);
        rb_LogtoFile->setObjectName(QString::fromUtf8("rb_LogtoFile"));

        verticalLayout->addWidget(rb_LogtoFile);

        rb_LogtoNet = new QRadioButton(frame);
        rb_LogtoNet->setObjectName(QString::fromUtf8("rb_LogtoNet"));

        verticalLayout->addWidget(rb_LogtoNet);

        rb_LogtoForm = new QRadioButton(frame);
        rb_LogtoForm->setObjectName(QString::fromUtf8("rb_LogtoForm"));

        verticalLayout->addWidget(rb_LogtoForm);

        rb_LogCancel = new QRadioButton(frame);
        rb_LogCancel->setObjectName(QString::fromUtf8("rb_LogCancel"));

        verticalLayout->addWidget(rb_LogCancel);

        btnLog = new QPushButton(frame);
        btnLog->setObjectName(QString::fromUtf8("btnLog"));

        verticalLayout->addWidget(btnLog);


        horizontalLayout->addWidget(frame);


        retranslateUi(frmSaveLog);

        QMetaObject::connectSlotsByName(frmSaveLog);
    } // setupUi

    void retranslateUi(QWidget *frmSaveLog)
    {
        frmSaveLog->setWindowTitle(QCoreApplication::translate("frmSaveLog", "Form", nullptr));
        txtPort->setText(QCoreApplication::translate("frmSaveLog", "6000", nullptr));
        labRow_2->setText(QCoreApplication::translate("frmSaveLog", "\347\252\227\345\217\243\350\241\214\346\225\260", nullptr));
        labSize->setText(QCoreApplication::translate("frmSaveLog", "\346\226\207\344\273\266\345\244\247\345\260\217", nullptr));
        labRow->setText(QCoreApplication::translate("frmSaveLog", "\346\226\207\344\273\266\350\241\214\346\225\260", nullptr));
        labPort->setText(QCoreApplication::translate("frmSaveLog", "\347\233\221\345\220\254\347\253\257\345\217\243", nullptr));
        rb_LogtoFile->setText(QCoreApplication::translate("frmSaveLog", "\345\274\200\345\220\257\346\227\245\345\277\227\346\226\207\344\273\266\351\207\215\345\256\232\345\220\221", nullptr));
        rb_LogtoNet->setText(QCoreApplication::translate("frmSaveLog", "\346\227\245\345\277\227\350\276\223\345\207\272\345\210\260\347\275\221\347\273\234", nullptr));
        rb_LogtoForm->setText(QCoreApplication::translate("frmSaveLog", "\345\274\200\345\220\257\347\252\227\345\217\243\351\207\215\345\256\232\345\220\221", nullptr));
        rb_LogCancel->setText(QCoreApplication::translate("frmSaveLog", "\345\217\226\346\266\210\351\207\215\345\256\232\345\220\221", nullptr));
        btnLog->setText(QCoreApplication::translate("frmSaveLog", "\346\211\213\345\212\250\346\270\205\351\231\244\347\252\227\344\275\223\346\227\245\345\277\227", nullptr));
    } // retranslateUi

};

namespace Ui {
    class frmSaveLog: public Ui_frmSaveLog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRMSAVELOG_H
