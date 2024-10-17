#ifndef CHCHKER16_H
#define CHCHKER16_H

#include <QWidget>
#include "qcheckbox.h"


namespace Ui {
class CHchker16;
}

class CHchker16 : public QWidget {
    Q_OBJECT

   public:
    explicit CHchker16(QWidget *parent = nullptr);
    ~CHchker16();
    void setCellNum(int n);
    uint16_t value(void);
    void setIncrease(int n);    //配置通道自增
    void setReverse(void);      //配置通道反转

   private slots:
    void on_btn_AllSel_clicked();

    void on_btn_OddEvenSel_clicked();

    void on_chk_AllSelL_stateChanged(int arg1);

    void on_chk_AllSelH_stateChanged(int arg1);

private:
    Ui::CHchker16 *ui;
    bool bAllSel = false;
    bool bOddEvenSel = false;
    int cellNum = 0;

    QList<QCheckBox*> chkList[2]; // 0-L,1-H

    void clearAllChk(void);
    void chkListStatChangeAll(QList<QCheckBox*> list, bool ischked);
    void chkListStatChangeOE(QList<QCheckBox*> list);

};

#endif  // CHCHKER_H
