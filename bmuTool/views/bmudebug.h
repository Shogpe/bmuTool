#ifndef BMUDEBUG_H
#define BMUDEBUG_H

#include <QDebug>
#include <QMutex>
#include <QThread>
#include <QTimer>
#include <QWidget>
#include <frmBalanceBox_WM.h>

#include "ECANClass.h"
#include "dataplot.h"
#include "frmbalancebox/frmbalancebox.h"
#include "extremumform.h"
#include "frmbalancebox_WP.h"
#include "localidsetform.h"
#include "singlebmumodel.h"
#include "views/balviewblock.h"
#include "views/debugrw.h"



struct BMUInfor
{
    bool GetALLAddrFlag;
    uint32_t RxCnt;// 当前bmu数据接收通信计数器，当接收到数据，此计数器会被清0，当长时间未被清0，则认为离线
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

//------PRO-V1------
#define PRO_ACTIVE_AND_PASSIVE 0 // 主动与被动均衡

//------PRO-V2------
#define PRO_MERGE              1 // 并充
#define PRO_WATER              2 // 液冷
#define PRO_WATER_PLUS         3 // 52串并充
#define ENABLE_DEBUG_CMD       1

//can_proto_ver变量在每一个会用到的类里同名，所以放心用宏
#define BMUPRO(NUM)     (can_proto_ver == NUM)
#define BMUPRO_IS_V2()    (can_proto_ver == PRO_MERGE || can_proto_ver == PRO_WATER || can_proto_ver == PRO_WATER_PLUS)
#define BMUPRO_IS_V1()    (can_proto_ver == PRO_ACTIVE_AND_PASSIVE)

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
    void tab_Export();
    void UpdataBmuReciveState(bool state);
    ExtremumForm *extremunmform = NULL;


private slots:
    void on_tableView_customContextMenuRequested(const QPoint &pos);

private:
    void SendCANAskDataForOnce(void);

    // 主动均衡相关
    QString BmuStateStr_a[16] = {tr("存储地址与拨码地址不一致"),tr("地址锁定"),tr("干接点开路"),tr("风机开机"),
                                 tr("+5V 辅源状态正常"),tr(""),tr(""),tr(""),
                                 tr("自动寻址完成"),tr("地址未锁定"),tr("干接点闭合"),tr("风机关机"),
                                 tr("+5V 辅源状态异常"),tr(""),tr(""),tr("")};

    QString BmuBalErrStr_a[8] = {tr("1.25V 参考电压错误"),tr("均衡前正母线电压错误"),tr("均衡电流异常"),tr("24V母线电压超范围"),
                                 tr("单体电压超范围"),tr("均衡参数错误"),tr("极性Mos故障"),tr("均衡前副边电压错误")};

    QString BmuErrStr_a[16] = {tr("采样芯片处于配置状态"),tr("BMU处于均衡状态"),tr("采样芯片时钟异常"),tr("温度低温异常"),
                               tr("温度过温异常"),tr("单体过压故障汇总"),tr("单体欠压故障汇总"),tr("单体断线故障汇总(B1-,B1+~B16+)"),
                               tr("采样线总正断线故障"),tr("采样线总负断线故障"),tr("采样芯片寄存器校验异常"),tr("采样芯片参考电压异常"),
                               tr("采样芯片校准电压异常"),tr("采样芯片复用采样通道异常"),tr("采样芯片故障1"),tr("采样芯片故障2")};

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
    QString BmuStateStr_w[16] = {tr("自动寻址过程中"),tr("地址锁定"),tr("干接点开路"),tr("地址输入状态H"),
                                 tr("AFE_A_5V辅源有效"),tr("AFE_B_5V辅源有效"),tr("AFE_C_5V辅源有效"),tr("AFE_D_5V辅源有效"),
                                 tr("自动寻址完成"),tr("地址未锁定"),tr("干接点闭合"),tr("地址输入状态L"),
                                 tr("AFE_A_5V辅源无效"),tr("AFE_B_5V辅源无效"),tr("AFE_C_5V辅源无效"),tr("AFE_D_5V辅源无效")};

    QString BmuStateStr_m[16] = {tr("自动寻址过程中"),tr("地址锁定"),tr("干接点开路"),tr("风机开机"),
                                 tr("均衡母线关闭"),tr(""),tr(""),tr(""),
                                 tr("自动寻址完成"),tr("地址未锁定"),tr("干接点闭合"),tr("风机关机"),
                                 tr("均衡母线打开"),tr(""),tr(""),tr("")};

    QString BmuBalErrStr_w[8] = {tr("24V母线电流过流"),tr("均衡前1.25V参考电压故障"),tr("均衡前总线正对地电压故障"),tr("均衡中电流与目标电流差值过大"),
                              tr("均衡前24V母线电压故障"),tr("均衡前单体电压越界"),tr("均衡中VP,VB,IP异常"),tr("均衡前副边电压检测异常")};
    QString BmuBalErrStr_m[8] = {tr("均衡设置参数错误"),tr("均衡母线零点电流异常"),tr("均衡母线均衡电流异常"),tr("通道均衡电流异常"),
                              tr("均衡母线电压异常"),tr("均衡通道DCDC模块开启失败"),tr("均衡通道DCDC模块关闭失败"),tr("均衡通道DCDC输出电压异常")};

    QString BmuErrStr_wm[16] = {tr("采样芯片故障"),tr("采样芯片参考电压异常(VREF)"),tr("采样芯片参数配置异常"),tr("单体电压断线故障汇总(B1+~B56+)"),
                                tr("电池温度断线故障汇总"),tr("采样线总正断线故障"),tr("采样线总负断线故障"),tr("采样芯片电压采样通道异常"),
                                tr("采样芯片温度采样通道异常"),tr("PCB板温度异常"),tr("EEPROM故障"),tr("G03离线告警"),
                                tr(""),tr(""),tr(""),tr("")};

    QString BmuStateStr_wp[32] = {tr("bit0 √"),tr("bit1 √"),tr("bit2 √"),tr("bit3 √"),
                                  tr("bit4 √"),tr("bit5 √"),tr("bit6 √"),tr("bit7 √"),
                                  tr("bit8 √"),tr("bit9 √"),tr("bit10√"),tr("bit11√"),
                                  tr("bit12√"),tr("bit13√"),tr("bit14√"),tr("bit15√"),
                                  tr("bit0 X"),tr("bit1 X"),tr("bit2 X"),tr("bit3 X"),
                                  tr("bit4 X"),tr("bit5 X"),tr("bit6 X"),tr("bit7 X"),
                                  tr("bit8 X"),tr("bit9 X"),tr("bit10X"),tr("bit11X"),
                                  tr("bit12X"),tr("bit13X"),tr("bit14X"),tr("bit15X")};

    QString BmuBalErrStr_wp[16] = {tr("bit0 "),tr("bit1 "),tr("bit2 "),tr("bit3 "),
                                   tr("bit4 "),tr("bit5 "),tr("bit6 "),tr("bit7 "),
                                   tr("bit8 "),tr("bit9 "),tr("bit10"),tr("bit11"),
                                   tr("bit12"),tr("bit13"),tr("bit14"),tr("bit15")};

    QString BmuErrStr_wp[16] =   {tr("bit0 "),tr("bit1 "),tr("bit2 "),tr("bit3 "),
                                  tr("bit4 "),tr("bit5 "),tr("bit6 "),tr("bit7 "),
                                  tr("bit8 "),tr("bit9 "),tr("bit10"),tr("bit11"),
                                  tr("bit12"),tr("bit13"),tr("bit14"),tr("bit15")};

    WM_BMU_DATA_T m_bmu_data_WM = {0};  
    void doCommandV2_0(uint16_t value[4], uint8_t cmd, int ptp, uint8_t pf);
    void doCommandV2_0(uint8_t value[8],int ptp, uint8_t pf);
    void doCommandV2_0(uint16_t value[4],int ptp, uint8_t pf);
    bool parseData_v2_0(can_message_t &msg);
    void ReNewBalOverView(WM_BMU_DATA_T &bmu_data);
    bool bl_ReNewBalOverViewPause = false;

    frmBalanceBox_WM *inputBalance_WM = nullptr;;// 液冷与并充协议的主动均衡对象
    frmBalanceBox_WP *inputBalance_WP = nullptr;// 液冷PLUS协议的主动均衡对象
    void writeBarCode_WM(QString v);
    void ParseBootVer_WM(WM_BMU_DATA_T* pBmuData);
    void ParseBMUVer_WM(WM_BMU_DATA_T* pBmuData);
    void ParseBarCode_WM(WM_BMU_DATA_T* pBmuData);
    QStringList ConverBitToInfortring_WM(QString* arg,uint64_t data,int startPos,int bit_len,bool isHValid);
    uint16_t err_status_wm = 0;
    uint16_t balerr_status_wm = 0;

    int testCntDebug = 0;//---测试用的计数器

    DebugRW* debugRWWidget = nullptr;

    #if ENABLE_DEBUG_CMD
    QList<int>BalAlarmChlLog = {0,0,0,0};
    QString BalStepStr[16] = {tr("获取通道"),tr("预使能通道"),tr("预充pwm输出"),tr("停止预充"),tr("闭合均衡通道"),tr("检查均衡总线正对地电压"),
                              tr("启动均衡输出"),tr("均衡中-VP正常"),tr("均衡中-VB正常"),tr("均衡中-IP正常"),tr("均衡中"),tr("副边电流检查，以及能量统计"),
                              tr("副边电容放电占空比初始化"),tr("停止均衡"),tr("开始副边电容放电"),tr(" ")};
    QString BalAlertStr[9] = {tr("24V母线电流过流"),tr("均衡前1.25V参考电压故障"),tr("均衡前总线正对地电压故障"),tr("均衡中电流与目标电流差值过大"),
                              tr("均衡前24V母线电压故障"),tr("均衡前单体电压越界"),tr("均衡中VP,VB,IP异常"),tr("均衡前副边电压检测异常"),tr("均衡前电池电流采样异常")};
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

    uint16_t errStateCache = 0, balAlCache = 0, stateCache = 0;

    //均衡小窗口相关
    QList<BalViewBlock*>* balViewBlockList = nullptr;
    void balViewBlockListRefresh(int cellNum);
    void balViewBlockListCurrRefresh(WM_BMU_DATA_T *pBmuData);

    void uiChange();
    bool WriteCANMes(can_message_t& msg);

signals:
    void AskMCUID(int id, uint16_t &mcu_id);
    void AskClearAddrMap();

    void errStatusTipsChanged();
    void balAlertInforTipsChanged();
    void balStatusTipsChanged();

private slots:
    void btn_clicked();
    void timerUpdate();
    void menuClicked();
    void pushButton_clicked();
    void ParseBarCode(uint16_t arg[],uint16_t len);

public slots:
    void deal_msg(const QString &msg);   
    void sendData();
};

#endif  // BMUDEBUG_H
