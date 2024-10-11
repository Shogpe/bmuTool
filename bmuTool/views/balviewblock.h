#ifndef BALVIEWBLOCK_H
#define BALVIEWBLOCK_H

#include <QWidget>

namespace Ui {
class BalViewBlock;
}

class BalViewBlock : public QWidget {
    Q_OBJECT

   public:
    explicit BalViewBlock(QWidget *parent = nullptr);
    ~BalViewBlock();

    enum balStat_T
    {
        BAL_IDL,
        BAL_DBG,
        BAL_CHG,
        BAL_DSG,
        BAL_ERR,
    };

    void setId(int arg);
    void setVolt(double arg);
    void setStat(balStat_T arg1, double arg2 = 0);
    void clear();
   private:
    Ui::BalViewBlock *ui;
    int id;
    double volt;
    double curr;
    QString stat;

    int fontSizeVolt = 9;
    int fontSizeStat = 9;

   protected:
    virtual void resizeEvent(QResizeEvent *event);

};

#endif  // BALVIEWBLOCK_H
