#ifndef CHchkerSingle_H
#define CHchkerSingle_H

#include <QWidget>
#include "qcheckbox.h"


namespace Ui {
class CHchkerSingle;
}

class CHchkerSingle : public QWidget {
    Q_OBJECT

   public:
    explicit CHchkerSingle(QWidget *parent = nullptr);
    ~CHchkerSingle();
    void setCellNum(int n);
    uint64_t value(void);
    void setIncrease(int n);    //配置通道自增
    void setEachChByOffset(int n);
   private slots:
    void clearOtherChker(int arg);    //注意arg 不是通道号的意思

   private:
    Ui::CHchkerSingle *ui;

    int cellNum = 0;

    QList<QCheckBox*> chkList[4]; // 0-A,1-B,2-C,3-D

    void clearAllChk(void);
};

#endif  // CHchkerSingleSINGLE_H
