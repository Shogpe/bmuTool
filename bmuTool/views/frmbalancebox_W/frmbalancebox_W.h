#ifndef frmBalanceBox_W_H
#define frmBalanceBox_W_H

#include <QDialog>
#include <QTimer>


namespace Ui {
class frmBalanceBox_W;
}

typedef struct
{

}fbbIniW_T;

class frmBalanceBox_W : public QDialog {
    Q_OBJECT

   public:
    explicit frmBalanceBox_W(QWidget *parent = 0);
    ~frmBalanceBox_W();

    const QString iniGroupStr = "frmBalanceBox_W/";
    int save_config();
    int load_ui();
    bool isLoadedUi = false;

    void setMessage(const QString title);

    QByteArray getValue() const { return Value; }

    bool setNcellU(uint8_t u8_NcellU);

    void updateVoltData(double* cellV);
    void updateCurrentBalMode(uint8_t mode) { currentBalMode = mode;}

    private:
    QString cmdDataToFrame(QByteArray data);

    void loadSendManuCmd();
    void loadSendAutoCmd();
    void balCmdChange();

    QString manuBalValueToString(QByteArray data);
    QString autoBalValueToString(QByteArray data);


    void selAllConfigEnable(bool set);
    void cmdLogOut(QString cmd);
    void cmdLogOut(QString cmd, QColor c);
    void reloadTimeLeft(void);
    void updateTimeLeft(int msChange);

    double cellVolt[64] = {0.0};
    double modVolt[4]   = {0.0};

    int64_t leftCnt     = 0;
    int64_t singleGapMs = 0;
    int64_t leftTimeMs  = 0;

    int64_t lestAutoGap = 0;

    uint8_t currentBalMode = 0x00;

    QTimer* timer;
    QTimer* timerAutoScan;


    void timerTimeOutHandle();

private slots:
 void on_btn_BalStop_clicked();

 void on_btn_BalStart_clicked();

 void on_chk_balCfgLoop_stateChanged(int arg1);

 void on_btn_expend_clicked();

 void on_sp_gapTime_textChanged(const QString &arg1);

 void on_sp_loopCnt_textChanged(const QString &arg1);

 void on_btn_setMaxCnt_clicked();

 void on_chk_loopChange_stateChanged(int arg1);

 void on_chk_keepTop_stateChanged(int arg1);

 void on_chk_balCfgManu_stateChanged(int arg1);

 void on_chk_balCfgAuto_stateChanged(int arg1);

 void on_chk_AutoLoop_stateChanged(int arg1);

 void on_chk_chInc_stateChanged(int arg1);

 void on_chk_chAl_stateChanged(int arg1);

signals:
    void valueChange(QByteArray b);

   private:
    Ui::frmBalanceBox_W *ui;

    void initStyle();  //初始化无边框窗体
    uint8_t curMode;   
    QByteArray Value;

    uint64_t chBitCache = 0;    //H B64 -> L B0
    uint8_t  modBitCache = 0;   //H B8  -> L B0

    uint8_t  loopCnt =0;
    uint8_t  alSel = 1;

    bool firstStartFlag = false;

    int cellNum = 0;

    // QDialog interface
public slots:
    void open() override;
};

#endif  // FRMBALANCEBOX_H
