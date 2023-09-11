#ifndef BMUDEBUG_H
#define BMUDEBUG_H

#include <QDebug>
#include <QMutex>
#include <QThread>
#include <QTimer>
#include <QWidget>
#include <frmBalanceBox_WM.h>

#include "frmbalancebox/frmbalancebox.h"
#include "localidsetform.h"
#include "singlebmumodel.h"
#include "can_protocol.h"

namespace Ui {
class bmuDebug;
}

class bmuDebug : public QWidget {
    Q_OBJECT
    struct board_addr_t {
        uint16_t boma;
        uint16_t addr;
    };
    enum status_bar_chl_em
    {
        ch_BMUVersion = 1,
        ch_BootVersion,
        ch_BarCode,
        ch_Addr
    };
    struct fan_status
    {
        uint8_t status;
        uint8_t pwmValue;
    };
    struct bmuInfor_request_flag_t
    {
        bool barCodeFlag;
        bool bmuVersionFlag;
        bool bmuBootVersionFlag;
        bool reserve;
    };


#define PRO_ACTIVE_AND_PASSIVE 0 // 主动与被动均衡
#define PRO_WATER_AND_MERGE    1 // 液冷与并充


   public:
    explicit bmuDebug(QWidget *parent = nullptr);
    ~bmuDebug();

    bool ReciveCANData(can_message_t &msg);


    BMU_DATA_T m_bmu_data = {0};
    void doCommand(uint16_t v[4], int ptp);
    bool parseData(can_message_t &msg);

    WM_BMU_DATA_T m_bmu_data_WM = {0};  
    void doCommandV2_0(uint16_t value[4], uint8_t cmd, int ptp, uint8_t pf);
    void doCommandV2_0(uint8_t value[8],int ptp, uint8_t pf);
    void doCommandV2_0(uint16_t value[4],int ptp, uint8_t pf);
    bool parseData_v2_0(can_message_t &msg);

    bool CANOpenIsoK = false;
    void uiUpdate();
    int get_all_addr();
    QString sendGetVersionAsk(uint8_t addr);
    bool sendBarCodeAsk(uint8_t addr);

    // 由主界面调用
    void SetCurrentBoardID(QString id);
    void SetSendByTimer(bool arg);

private:
    Ui::bmuDebug *ui;
    QMutex m_mutex;
    QMutex m_upDatetex;
    uint32_t m_rx_count;
    uint32_t m_tx_count;


    int can_proto_ver = PRO_ACTIVE_AND_PASSIVE;
    QTimer *m_timer;
    frmBalanceBox *inputBalance;      // 主动与被动协议的主动均衡对象 
    LocalIDSetForm localIDSetForm;

    SingleBmuModel *bmuModel;
    QMap<uint,board_addr_t*>addrDic;
    QMap<int,BMU_STATUS_T*>app_status_dic;
    QMap<int,BMU_BOOT_T*>boot_status_dic;
    QString statusBarText;

    status_bar_chl_em statusBarMulChl;   // 状态栏复用通道
    fan_status fanStatus;                // 风扇控制相关信息
    bmuInfor_request_flag_t bmu_REQ_flag;// bmu请求相关信息使能标志

    bool PTPFlag;                  // 广播报文标志
    int  currentBMUID;

    void uiChange();
    void writeBarCode(QString v);
    bool sendReadForByteCMD(uint8_t addr,uint16_t ValueType,bool ptp = 0x1);
    void UpDateBootStatusUI();
    void UpDateBMUStatusUI();

    uint16_t err_status = 0;

private:
    frmBalanceBox_WM *inputBalance_WM;// 液冷与并充协议的主动均衡对象

    void writeBarCode_WM(QString v);
    void ParseBootVer_WM(WM_BMU_DATA_T* pBmuData);
    void ParseBMUVer_WM(WM_BMU_DATA_T* pBmuData);
    void ParseBarCode_WM(WM_BMU_DATA_T* pBmuData);
    void UpDateBootStatusUI_WM();
    void UpDateBMUStatusUI_WM();

    uint16_t err_status_wm = 0;


private slots:
    void btn_clicked();
    void timerUpdate();
    void menuClicked();
    void pushButton_clicked();
    // 2.0版本定时请求
    void timer_bmu2_0();
    void ParseBarCode(uint16_t arg[],uint16_t len);

    void on_pb_update_app_status_clicked();

    void on_pb_update_boot_status_clicked();


public slots:
    void deal_msg(const QString &msg);   
};
// class CanWorker : public QObject {
//     Q_OBJECT
//    public:
//     explicit CanWorker(QObject *parent = nullptr);
//     ~CanWorker();
//    signals:
//     void recvDataSignal(const QByteArray &);
//     void sendedSignal(const QString &);  //发送成功
//     void getAString(QString str);
//    private slots:
//     void initSlot();
//     void requestSlot();
//     void sendSlot(const QByteArray &);
//     void closeSlot();

//   private:
//    ECanClass *can;

//   private:
//};

#endif  // BMUDEBUG_H
