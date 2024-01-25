#ifndef BMUDEBUG_H
#define BMUDEBUG_H

#include <QDebug>
#include <QMutex>
#include <QThread>
#include <QTimer>
#include <QWidget>
#include <frmBalanceBox_WM.h>

#include "ECANClass.h"
#include "frmbalancebox/frmbalancebox.h"
#include "localidsetform.h"
#include "singlebmumodel.h"



struct BMUInfor
{
    bool GetALLAddrFlag;
};

namespace Ui {
class bmuDebug;
}

class CanReadThread;

class bmuDebug : public QWidget {
    Q_OBJECT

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
#define PRO_MERGE    1 // 并充
#define PRO_WATER    2 // 液冷
#define ENABLE_DEBUG_CMD 1



public:
    explicit bmuDebug(QWidget *parent = nullptr);
    ~bmuDebug();

    // 公共资源-由主界面调用或赋值
    void SetCurrentBoardID(QString id);
    void EnableAutoSend(bool arg);
    bool ReciveCANData(int addr,can_message_t &msg,bool isPasMes);
    void ChangeUI(int index);
    void uiUpdate();
    ECanClass *m_can;
    CanReadThread *m_thread;
    BMUInfor BmuInfor;
    int  FormIndexInListView;
    bool CANOpenIsoK = false;
    void Start(void);
    void Stop(void);
    bool SendCANAskData(void);
    bool SendAskDataIsOk = false;
    bool GetAutoSendState(void);
    int  GetBmuID(void);


private:
    // 主动均衡相关
    BMU_DATA_T m_bmu_data = {0};
    void doCommand(uint16_t v[4], int ptp);
    bool parseData(can_message_t &msg);
    int get_all_addr();
    uint16_t err_status = 0;
    uint16_t balerr_status = 0;       // 主动均衡均衡故障信息

    frmBalanceBox *inputBalance;      // 主动与被动协议的主动均衡对象
    LocalIDSetForm localIDSetForm;
    SingleBmuModel *bmuModel;
    void writeBarCode(QString v);
    bool sendReadForByteCMD(uint8_t addr,uint16_t ValueType,bool ptp = 0x1);
    int SynthesizeCmdIndex = 0 ;

private:
    // 并充与液冷相关
    WM_BMU_DATA_T m_bmu_data_WM = {0};  
    void doCommandV2_0(uint16_t value[4], uint8_t cmd, int ptp, uint8_t pf);
    void doCommandV2_0(uint8_t value[8],int ptp, uint8_t pf);
    void doCommandV2_0(uint16_t value[4],int ptp, uint8_t pf);
    bool parseData_v2_0(can_message_t &msg);
    void ReNewBalOverView(WM_BMU_DATA_T &bmu_data);
    bool bl_ReNewBalOverViewPause = false;


    frmBalanceBox_WM *inputBalance_WM;// 液冷与并充协议的主动均衡对象
    void writeBarCode_WM(QString v);
    void ParseBootVer_WM(WM_BMU_DATA_T* pBmuData);
    void ParseBMUVer_WM(WM_BMU_DATA_T* pBmuData);
    void ParseBarCode_WM(WM_BMU_DATA_T* pBmuData);
    uint16_t err_status_wm = 0;
    uint16_t balerr_status_wm = 0;



    #if ENABLE_DEBUG_CMD
    QString BalStepStr[16] = {tr("获取通道"),tr("预使能通道"),tr("预充pwm输出"),tr("停止预充"),tr("闭合均衡通道"),tr("检查均衡总线正对地电压"),
                              tr("启动均衡输出"),tr("均衡中-VP正常"),tr("均衡中-VB正常"),tr("均衡中-IP正常"),tr("均衡中"),tr("副边电流检查，以及能量统计"),
                              tr("副边电容放电占空比初始化"),tr("停止均衡"),tr("开始副边电容放电"),tr(" ")};
    QString BalAlertStr[8] = {tr("24V母线电流过流"),tr("均衡前1.25V参考电压故障"),tr("均衡前总线正对地电压故障"),tr("均衡中电流与目标电流差值过大"),
                              tr("均衡前24V母线电压故障"),tr("均衡前单体电压越界"),tr("均衡中VP,VB,IP异常"),tr("均衡前副边电压检测异常")};
    #endif

private:
    Ui::bmuDebug *ui;
    QMutex m_mutex;
    QMutex m_upDatetex;
    uint32_t m_rx_count = 0;
    uint32_t m_tx_count = 0;
    int can_proto_ver = PRO_ACTIVE_AND_PASSIVE;
    QTimer *m_timer; 
    QString statusBarText;
    status_bar_chl_em statusBarMulChl;   // 状态栏复用通道
    fan_status fanStatus;                // 风扇控制相关信息
    bmuInfor_request_flag_t bmu_REQ_flag;// bmu请求相关信息使能标志
    int  currentBMUID;
    bool PTPFlag;                  // 广播报文标志



    void uiChange();
    bool WriteCANMes(can_message_t& msg);

signals:
    void AskMCUID(int id, uint16_t &mcu_id);
    void AskClearAddrMap();

private slots:
    void btn_clicked();
    void timerUpdate();
    void menuClicked();
    void pushButton_clicked();
    void ParseBarCode(uint16_t arg[],uint16_t len);

public slots:
    void deal_msg(const QString &msg);   
};

#endif  // BMUDEBUG_H
