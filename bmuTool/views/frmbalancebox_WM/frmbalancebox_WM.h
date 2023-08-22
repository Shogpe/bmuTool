#ifndef FRMBALANCEBOX_WM_H
#define FRMBALANCEBOX_WM_H

#include <QDialog>

namespace Ui {
class frmBalanceBox_WM;
}

class frmBalanceBox_WM : public QDialog {
    Q_OBJECT

   public:
    explicit frmBalanceBox_WM(QWidget *parent = 0);
    ~frmBalanceBox_WM();

    void setMessage(const QString title);

    QByteArray getValue() const { return Value; }
    uint8_t getMode() const { return curMode; }
    bool setMode(uint8_t mode);

    private:
    QVariantList loop_ch_List;
    QList<int> loop_send_list;
    QTimer *m_timer;
    bool btn_AlternateLoop_clickFlag = false;

    private slots:

    void on_btnManually_clicked();

    void on_btnForce_clicked();

    void on_btnMode_clicked();
    void on_btnAuto_clicked();

    void on_btnManually_loop_clicked();

private slots:
    void timerUpdate();

    void on_btnManually_AlternateLoop_clicked();

signals:
    void valueChange(QByteArray b);

   private:
    Ui::frmBalanceBox_WM *ui;

    void initStyle();  //初始化无边框窗体
    uint8_t curMode;
    QByteArray Value;
    void loadValue();
    void saveValue();
};

#endif  // FRMBALANCEBOX_H
