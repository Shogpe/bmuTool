#ifndef BMUDEBUG_H
#define BMUDEBUG_H

#include <QDebug>
#include <QMutex>
#include <QThread>
#include <QTimer>
#include <QWidget>
#include <frmBalanceBox_WM.h>
#include <frmsavelog.h>
#include "drivers/ECan/ECanClass.h"
#include "frmbalancebox/frmbalancebox.h"
#include "localidsetform.h"
#include "singlebmumodel.h"
#include "can_protocol.h"

namespace Ui {
class bmuDebug;
}

class CanReadThread : public QThread {
    Q_OBJECT
   private:
    ECanClass *can;
    QMutex m_lock;
    bool m_isCanRun = true;

   public:
    void run() {
        qDebug() << "run";
        m_isCanRun = true;
        do {
            {
                if (!m_isCanRun)  //在每次循环判断是否可以运行，如果不行就退出循环
                {
                    QMutexLocker locker(&m_lock);
                    qDebug() << this->currentThreadId() << "exit by user.";
                    m_isCanRun = true;
                    return;
                }
            }
            if (!can) {
                qDebug() << this->currentThreadId() << "exit by can.";
                m_isCanRun = true;
                return;
            }
            can_message_t msg;
            if (can->Read(msg, 2000) != 1) {
                ERR_INFO err_info;
                can->GetErrorText(&err_info);
                if (err_info.ErrCode == 0) continue;
                qDebug() << err_info.ErrCode << err_info.ArLost_ErrData << err_info.Passive_ErrData;
                qDebug() << this->currentThreadId() << "exit on err.";
                break;
            } else {
                emit receive_data(msg);
            }

        } while (true);
    }
    void stopImmediately() {
        QMutexLocker locker(&m_lock);
        qDebug() << "stopImmediately";
        can->Uninitialize();
        m_isCanRun = false;
    }
    void setCan(ECanClass *port) {
        QMutexLocker locker(&m_lock);
        this->can = port;
    }
   signals:
    void receive_data(can_message_t msg);  //接收数据
};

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

    BMU_DATA_T m_bmu_data = {0};
    void doCommand(uint16_t v[4], int ptp);
    bool parseData(can_message_t &msg);

    WM_BMU_DATA_T m_bmu_data_WM = {0};  
    void doCommandV2_0(uint16_t value[4], uint8_t cmd, int ptp, uint8_t pf);
    void doCommandV2_0(uint8_t value[8],int ptp, uint8_t pf);
    void doCommandV2_0(uint16_t value[4],int ptp, uint8_t pf);
    bool parseData_v2_0(can_message_t &msg);


    void uiUpdate();
    int get_all_addr();
    QString sendGetVersionAsk(uint8_t addr);
    bool sendBarCodeAsk(uint8_t addr);

    void SetCurrentBoardID(QString id);

private:
    Ui::bmuDebug *ui;
    QMutex m_mutex;
    QMutex m_upDatetex;

    ECanClass *m_can;
    CanReadThread *m_thread;
    int can_proto_ver = PRO_ACTIVE_AND_PASSIVE;
    QTimer *m_timer;
    frmBalanceBox *inputBalance;      // 主动与被动协议的主动均衡对象 
    LocalIDSetForm localIDSetForm;
    frmSaveLog savelog;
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
