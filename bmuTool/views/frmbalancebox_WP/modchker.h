#ifndef MODCHKER_H
#define MODCHKER_H

#include <QWidget>
#include "qcheckbox.h"

namespace Ui {
class MODchker;
}

class MODchker : public QWidget {
    Q_OBJECT

   public:
    explicit MODchker(QWidget *parent = nullptr);
    ~MODchker();

    void InitAllChk();
    void setReverse();
    uint8_t value();

   private slots:
    void on_chk_AllSel_stateChanged(int arg1);

   private:
    Ui::MODchker *ui;
    QList<QCheckBox*> chkList;

    void chkListStatChangeAll(QList<QCheckBox*> list, bool ischked);

};

#endif  // MODCHKER_H
