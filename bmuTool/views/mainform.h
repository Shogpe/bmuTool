#ifndef MAINFORM_H
#define MAINFORM_H

#include <QWidget>
#include <frmSaveLog.h>
#include "drivers/ECan/ECanClass.h"
#include "ListView.h"
#include "iconhelper.h"
#include "can_protocol.h"

namespace Ui {
class MainForm;
}

class bmuDebug;

class CanReadThread : public QThread {
    Q_OBJECT

private:
    ECanClass *can;
    QMutex m_lock;
    bool m_isCanRun = true;
    uint8_t ErrCnt = 0;
    ERR_INFO err_info;


public:
    bool reciveStatus = true;
    bool needROpen = false;

    void run() {
        qDebug() << "Recive THread is run";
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

                can->GetErrorText(&err_info);
                if (err_info.ErrCode != 0){

                    reciveStatus = false;
                    ErrCnt++;
                    msleep(1000);
                    if(ErrCnt>=3){
                        ErrCnt = 0;
                        needROpen = true;
                    }

                    qDebug()<< QString("err_info.ErrCode:0x%1").arg(err_info.ErrCode,4,16,QLatin1Char('0'));
                    qDebug()<< QString("err_info.ArLost_ErrData:0x%1").arg(err_info.ArLost_ErrData,4,16,QLatin1Char('0'));
                    qDebug()<< QString("err_info.Passive_ErrData[0]:0x%1").arg(err_info.Passive_ErrData[0],2,16,QLatin1Char('0'));
                    qDebug()<< QString("err_info.Passive_ErrData[1]:0x%1").arg(err_info.Passive_ErrData[1],2,16,QLatin1Char('0'));
                    qDebug()<< QString("err_info.Passive_ErrData[2]:0x%1").arg(err_info.Passive_ErrData[2],2,16,QLatin1Char('0'));

                    if(err_info.ErrCode & 0x0001)qDebug() << QObject::tr("CAN控制器内部FIFO溢出");
                    if(err_info.ErrCode & 0x0002)qDebug() << QObject::tr("CAN控制器错误报警");
                    if(err_info.ErrCode & 0x0004)qDebug() << QObject::tr("CAN控制器消极错误");
                    if(err_info.ErrCode & 0x0008)qDebug() << QObject::tr("CAN控制器仲裁丢失");

                    if(err_info.ErrCode & 0x0010)qDebug() << QObject::tr("CAN控制器总线错误");
                    if(err_info.ErrCode & 0x0020)qDebug() << QObject::tr("CAN接收寄存器满");
                    if(err_info.ErrCode & 0x0040)qDebug() << QObject::tr("CAN接收寄存器溢出");
                    if(err_info.ErrCode & 0x0080)qDebug() << QObject::tr("CAN控制器主动错误");

                    if(err_info.ErrCode & 0x0100)qDebug() << QObject::tr("设备已经打开");
                    if(err_info.ErrCode & 0x0200)qDebug() << QObject::tr("打开设备错误");
                    if(err_info.ErrCode & 0x0400)qDebug() << QObject::tr("设备没有打开");
                    if(err_info.ErrCode & 0x0800)qDebug() << QObject::tr("缓冲区溢出");

                    if(err_info.ErrCode & 0x1000)qDebug() << QObject::tr("此设备不存在");
                    if(err_info.ErrCode & 0x2000)qDebug() << QObject::tr("装载动态库失败");
                    if(err_info.ErrCode & 0x4000)qDebug() << QObject::tr("表示为执行命令失败错误");
                    if(err_info.ErrCode & 0x8000)qDebug() << QObject::tr("内存不足");

                    if(err_info.ErrCode&0x0004){
                        QStringList PassiveErrInfor;
                        PassiveErrInfor.clear();
                        PassiveErrInfor<<QObject::tr("消极错误类型:");
                        switch((err_info.Passive_ErrData[0]>>6)&0x03){
                            case 0x00: PassiveErrInfor << QObject::tr("位错误");break;
                            case 0x01: PassiveErrInfor << QObject::tr("格式错误");break;
                            case 0x02: PassiveErrInfor << QObject::tr("填充错误");break;
                            case 0x03: PassiveErrInfor << QObject::tr("其它错误");break;
                            default:break;
                        }
                        PassiveErrInfor<<QObject::tr("消极错误属性:");
                        switch((err_info.Passive_ErrData[0]>>5)&0x01){
                            case 0x00: PassiveErrInfor << QObject::tr("发送时错误");break;
                            case 0x01: PassiveErrInfor << QObject::tr("接收时错误");break;
                            default:break;
                        }
                        PassiveErrInfor<<QObject::tr("消极错误位段码:0x%1").arg(err_info.Passive_ErrData[0]&0x3F,2,16,QLatin1Char('0'));
                        qDebug()<<PassiveErrInfor;
                    }
                    if(err_info.ErrCode&0x0008){
                        qDebug() << QObject::tr("仲裁丢失码:0x%1").arg(err_info.ArLost_ErrData,2,16,QLatin1Char('0'));
                    }
                }else
                {
                    reciveStatus = true;
                }
            } else {
                reciveStatus = true;
                emit receive_data(msg);
            }
        } while (true);
    }
    void stopImmediately() {     
        QMutexLocker locker(&m_lock);        
        can->Uninitialize();
        qDebug() << "stopImmediately";
        m_isCanRun = false;
    }
    void setCan(ECanClass *port) {
        QMutexLocker locker(&m_lock);
        this->can = port;
    }
   signals:
    void receive_data(can_message_t msg);  //接收数据
};


// 页面管理类
class pageListView : public ListView {
    Q_OBJECT

   public:
    pageListView(QWidget *parent = Q_NULLPTR) : ListView(parent) { initUi(); }
    ~pageListView() {}

   public slots:   
    void remove_device(int index) {
        index -= 1;
        m_model.removeRow(index);
    }
    void change_device(int index) {
        index -= 1;
        for (int i = 0; i < m_model.rowCount(); i++) {
            QStandardItem *item = m_model.item(i);
            if (i == index) {
                item->setIcon(QIcon(IconHelper::Instance()->getPixmap("green", QChar(0xf0a4), 30, 32, 32)));
                QFont font;
                font.setBold(true);
                item->setFont(font);
            } else {
                item->setIcon(QIcon());
                QFont font;
                font.setBold(false);
                item->setFont(font);
            }
        }
    }
    void add_device(int device_ip) {
        QStandardItem *newItem = new QStandardItem();
        newItem->setEditable(false);
        newItem->setData(device_ip, Qt::DisplayRole);
        newItem->setTextAlignment(Qt::AlignCenter);
        newItem->setToolTip(tr("Double-click to switch the device, right-click to delete the device"));
        m_model.appendRow(newItem);
    }

    void insert_device(int row,int device_ip) {
        QStandardItem *newItem = new QStandardItem();
        newItem->setEditable(false);
        newItem->setData(device_ip, Qt::DisplayRole);
        newItem->setTextAlignment(Qt::AlignCenter);
        newItem->setToolTip(tr("Double-click to switch the device, right-click to delete the device"));
        m_model.insertRow(row,newItem);
    }

   private:
    void initUi() {
        setModel(&m_model);
    };

   private:
    QStandardItemModel m_model;

};

class MainForm : public QWidget
{
    Q_OBJECT

    struct board_addr_t {
        uint16_t boma;
        uint16_t addr;
    };

public:
    explicit MainForm(QWidget *parent = nullptr);
    ~MainForm();
    ECanClass *m_can;
    CanReadThread *m_thread;    

public slots:
    void deal_msg(const QString &msg);

signals:
    void RxThreadIsRunChanged();

private slots:
    void listMenuClick(const QPoint &pos);
    void btnClick();
    void RefreshAddrTimerOut(void);
    void RefreshUITimerOut(void);

    void on_cbProtoVer_currentIndexChanged(int index);
    void GetMCUID(int id,uint16_t &mcu_id);
    void ClearAddrMap();

    void on_pb_update_app_status_clicked();
    void on_pb_update_boot_status_clicked();
    void menuClicked();

//    void on_pushButton_clicked();
//    void on_pushButton_2_clicked();

    void on_cb_ListenOnly_stateChanged(int arg1);

   private:
    Ui::MainForm *ui;
    frmSaveLog savelog;

    QMap<int,bmuDebug*>bmuMap;

    QList<int>bmuIDList;
    QTimer timerForReadAddr;
    QTimer timerForUI;
    bool _canOpenIsOk;
    bool autoAddrTriggerFlag;//自动寻址触发标志

    QMap<int,BMU_STATUS_T*>app_auto_dic;
    QMap<int,BMU_BOOT_T*>boot_auto_dic;

    QMap<int,APP_AutoUPLoad_WM*>app_auto_dic_wm;       // 接收所有板卡主动上传的app报文
    QMap<int,BOOT_AutoUPLoad_WM*>boot_auto_dic_wm;     // 接收所有板卡主动上传的boot报文
    bool dicHandledFlag = false;                       // 是否已经处理过主动上传报文
    void addAutoDicHandleRequest() {dicHandledFlag = true;};
    bool isAutoDicHandleRequest()   {return dicHandledFlag;};
    void clearAutoDicHandleRequest() {dicHandledFlag = false;};

    QMap<uint,board_addr_t*>addrDic;
    uint8_t rxSearchIdTemp[8];
    //QMap<uint,board_addr_t*>addrDic_wm;


    QList<bmuDebug*>bmutestList;

    int can_proto_ver = 0;

    void add_device(int addr,bool needstart);
    void remove_device(int device_id);
    void recvieCANData(can_message_t &msg);
    void RefreshDevList(void);
    void SendMesGetALLAddr(int proVersion);
    void SendCANMes_WM(uint8_t id,uint8_t value[8],int ptp, uint8_t pf);
    void SendCANMes_AP(uint8_t id,uint8_t value[8],int ptp);

    void UpDateBootStatusUI();
    void UpDateBMUStatusUI();
    void UpDateBootStatusUI_WM();
    void UpDateBMUStatusUI_WM();

    typedef enum
    {
        STATE_FIRST_START    = 0,
        STATE_SET_ADDR       = 1,
        STATE_ADDR_CONFIRM   = 2,
        STATE_FRONT_B_UNSEL  = 3,
        STATE_UNSEL_CONFIRM  = 4,
        STATE_END            = 5,
    }autoAddrState_T;
    void AutoSearchAddr(bool ok);


    void uiChange();
};

#endif // MAINFORM_H
