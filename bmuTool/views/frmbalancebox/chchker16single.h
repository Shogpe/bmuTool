#ifndef CHchker16SingleSINGLE_H
#define CHchker16SingleSINGLE_H

#include <QWidget>
#include "qcheckbox.h"


namespace Ui {
class CHchker16Single;
}

class CHchker16Single : public QWidget {
    Q_OBJECT

   public:
    explicit CHchker16Single(QWidget *parent = nullptr);
    ~CHchker16Single();
    void setCellNum(int n);
    uint16_t valueBit(void);
    uint8_t valueNum(void);
    bool setIncrease(int n);    //配置通道自增 返回值 - 一圈结束
    void setValue(int n);

private:
    Ui::CHchker16Single *ui;
    int cellNum = 0;

    QList<QCheckBox*> chkList[2]; // 0-L,1-H

    void clearAllChk(void);

private slots:
    void clearOtherChker(int arg);    //注意arg 不是通道号的意思
};

#endif  // CHCHKER_H
