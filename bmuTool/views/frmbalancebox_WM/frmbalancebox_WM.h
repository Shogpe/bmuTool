#ifndef FRMBALANCEBOX_WM_H
#define FRMBALANCEBOX_WM_H

#include <QDialog>
#include <QTimer>

enum BalanceBoard
{
    WaterCold = 1,
    MergeCharge,
};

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
    bool setNcellU(uint8_t u8_NcellU);
    BalanceBoard m_board;
    int CurrentID;


    private:
    QVariantList loop_ch_List;
    QList<int> loop_send_list;
    QTimer *m_timer = NULL;
    QTimer *m_scriptTimer = NULL;
    uint cmdCount;
    bool btn_AlternateLoop_clickFlag = false; // 交替轮询标志

private slots:

    void on_btnManually_clicked();

    void on_btnForce_clicked();

    void on_btnMode_clicked();
    void on_btnAuto_clicked();

    void on_btnManually_loop_clicked();

private slots:
    void timerUpdate();

    void on_btnManually_AlternateLoop_clicked();
    void cb_AllCheckStateChange();
    void ScriptpBClicked();
    void ScriptTimerOut();
    void sPinBox_valueChangedSlot();

    void on_chk_keepTop_stateChanged(int arg1);

   signals:
    void valueChange(QByteArray b);

   private:
    Ui::frmBalanceBox_WM *ui;

    void initStyle();  //初始化无边框窗体
    uint8_t curMode;   
    QByteArray Value;
    void loadValue();
    void saveValue();

    // QDialog interface
public slots:
    void open() override;
};

#endif  // FRMBALANCEBOX_H
