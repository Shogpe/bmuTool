#ifndef FRMBALANCEBOX_WP_H
#define FRMBALANCEBOX_WP_H

#include <QDialog>
#include <QTimer>


namespace Ui {
class frmBalanceBox_WP;
}

typedef struct
{

}fbbIniWP_T;

class frmBalanceBox_WP : public QDialog {
    Q_OBJECT

   public:
    explicit frmBalanceBox_WP(QWidget *parent = 0);
    ~frmBalanceBox_WP();

    const QString iniGroupStr = "frmBalanceBox_WP/";
    int save_config();
    int load_ui();
    bool isLoadedUi = false;

    void setMessage(const QString title);

    QByteArray getValue() const { return Value; }

    bool setNcellU(uint8_t u8_NcellU);

    void updateVoltData(double* cellV);


    private:
    QString cmdDataToFrame(QByteArray data);
    QString selBitToString(uint64_t bit);
    QString selBitToString(uint8_t bit);
    void selAllConfigEnable(bool set);
    void cmdLogOut(QString cmd);
    void cmdLogOut(QString cmd, QColor c);
    void calVoltInfor(void);
    void reloadTimeLeft(void);
    void updateTimeLeft(int msChange);
    void getChVoltProtectBit(bool newCmdFlag);
    void getModVoltProtectBit(bool newCmdFlag);

    double cellVolt[64] = {0.0};
    double modVolt[4]   = {0.0};

    int64_t leftCnt     = 0;
    int64_t singleGapMs = 0;
    int64_t leftTimeMs  = 0;

    QTimer* timer;


    void timerTimeOutHandle();

    void loadSendModCmd();
    void loadSendChsCmd();

    QString modBalValueToString(QByteArray data,uint8_t mode);
    QString chsBalValueToString(QByteArray data,uint8_t mode);

private slots:
 void on_btn_BalStop_clicked();

 void on_btn_BalStart_clicked();

 void on_chk_balCfgOutside_stateChanged(int arg1);

 void on_chk_balCfgInside_stateChanged(int arg1);

 void on_chk_balCfgLoop_stateChanged(int arg1);

 void on_btn_expend_clicked();

 void on_sp_gapTime_textChanged(const QString &arg1);

 void on_sp_loopCnt_textChanged(const QString &arg1);

 void on_sp_cellVolt_textChanged(const QString &arg1);

 void on_sp_modVolt_textChanged(const QString &arg1);

 void on_btn_setMaxCnt_clicked();

 void on_chk_chInc_stateChanged(int arg1);

 void on_chk_chReverse_stateChanged(int arg1);

 void on_chk_loopVolt_stateChanged(int arg1);

 void on_chk_loopChange_stateChanged(int arg1);

 void on_chk_keepTop_stateChanged(int arg1);

signals:
    void valueChange(QByteArray b, uint8_t mode);

   private:
    Ui::frmBalanceBox_WP *ui;

    void initStyle();  //初始化无边框窗体
    uint8_t curMode;   
    QByteArray Value;

    uint64_t chBitCache = 0;    //H B64 -> L B0
    uint8_t  modBitCache = 0;   //H B8  -> L B0

    uint64_t chBitProtect  = 0;
    uint8_t  modBitProtect = 0;

    int cellNum = 0;

    bool firstStartFlag = false;

    // QDialog interface
public slots:
    void open() override;
};

#endif  // FRMBALANCEBOX_H
