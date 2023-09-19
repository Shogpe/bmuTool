#ifndef MAINFORM_H
#define MAINFORM_H

#include <QWidget>
#include <frmSaveLog.h>
#include "drivers/ECan/ECanClass.h"
#include "ListView.h"
#include "iconhelper.h"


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

public:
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
                ERR_INFO err_info;
                can->GetErrorText(&err_info);
                if (err_info.ErrCode == 0) continue;
                //qDebug() << err_info.ErrCode << err_info.ArLost_ErrData << err_info.Passive_ErrData;
                 qWarning() << tr("请重新进行CAN连接")<<err_info.ErrCode << err_info.ArLost_ErrData << err_info.Passive_ErrData;
                //qDebug() << this->currentThreadId() << "exit on err.";
                //break;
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

public:
    explicit MainForm(QWidget *parent = nullptr);
    ~MainForm();
    ECanClass *m_can;
    CanReadThread *m_thread;
    void SendMesGetALLAddr(int proVersion);

public slots:
    void deal_msg(const QString &msg);

signals:
    void RxThreadIsRunChanged();

private slots:
    void listMenuClick(const QPoint &pos);
    void btnClick();
    void RefreshAddrTimerOut(void);


    void on_cbProtoVer_currentIndexChanged(int index);

private:
    Ui::MainForm *ui;
    frmSaveLog savelog;
    QMap<int,bmuDebug*>bmuMap;
    QList<int>bmuIDList;
    QTimer timerForReadAddr;

    bool _canOpenIsOk;

    void add_device(int deviceid);
    void remove_device(int device_id);
    void recvieCANData(can_message_t &msg);
    void RefreshDevList(void);
};

#endif // MAINFORM_H
