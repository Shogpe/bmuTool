#ifndef CHCHKER_H
#define CHCHKER_H

#include <QWidget>
#include "qcheckbox.h"


namespace Ui {
class CHchker;
}

class CHchker : public QWidget {
    Q_OBJECT

   public:
    explicit CHchker(QWidget *parent = nullptr);
    ~CHchker();
    void setCellNum(int n);
    uint64_t value(void);
    void setIncrease(int n);    //配置通道自增
    void setReverse(void);      //配置通道反转

   private slots:
    void on_btn_AllSel_clicked();

    void on_btn_OddEvenSel_clicked();

    void on_chk_AllSelA_stateChanged(int arg1);

    void on_chk_AllSelB_stateChanged(int arg1);

    void on_chk_AllSelC_stateChanged(int arg1);

    void on_chk_AllSelD_stateChanged(int arg1);

   private:
    Ui::CHchker *ui;
    bool bAllSel = false;
    bool bOddEvenSel = false;
    int cellNum = 0;

    QList<QCheckBox*> chkList[4]; // 0-A,1-B,2-C,3-D


    void clearAllChk(void);
    void chkListStatChangeAll(QList<QCheckBox*> list, bool ischked);
    void chkListStatChangeOE(QList<QCheckBox*> list);

};

#endif  // CHCHKER_H
