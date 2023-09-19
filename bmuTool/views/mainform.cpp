#include "mainform.h"
#include "ui_mainform.h"
#include "views/bmudebug.h"
#include "views/UpdateDialog/UpdateDialog.h"

#include <myHelper.h>

#define red_Style   "min-width: 16px; min-height: 16px;max-width:16px; max-height: 16px;border-radius: 8px;  border:none;background:red"
#define green_Style "min-width: 16px; min-height: 16px;max-width:16px; max-height: 16px;border-radius: 8px;  border:none;background:green"


MainForm::MainForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MainForm)
{
    ui->setupUi(this);

    // 相关UI显示初始化
    ui->btnOpenListen->hide();
    ui->canAdapterComboBox->addItem("USBCAN-II");

    // 加载一些本地保存的参数
    ui->CANBaudrate->setCurrentText(QSettings("config.ini", QSettings::IniFormat).value("bmu/baudrate", "125K").toString());

    QList<int> sizes;
    sizes << 10000 << 50000;
    ui->splitter->setSizes(sizes);
    connect(ui->listView, &pageListView::signalDoubleClicked, this,
            [this](QModelIndex iIndex) { ui->stackedWidget->setCurrentIndex(iIndex.row()+1); });

    ui->listView->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->listView, &pageListView::customContextMenuRequested, this, &MainForm::listMenuClick);
    connect(ui->stackedWidget, &QStackedWidget::widgetRemoved, ui->listView, &pageListView::remove_device);
    connect(ui->stackedWidget, &QStackedWidget::currentChanged, ui->listView, &pageListView::change_device);
    connect(ui->btnHome, &QPushButton::clicked, this, &MainForm::btnClick);
    connect(ui->btnAdd, &QPushButton::clicked, this, &MainForm::btnClick);
    connect(ui->pb_RefreshDev, &QPushButton::clicked, this, &MainForm::btnClick);
    connect(ui->btnAddxxx, &QPushButton::clicked, this, &MainForm::btnClick);
    connect(ui->tableView, &QTableView::doubleClicked, this, [this](const QModelIndex &index) {
        ui->stackedWidget->setCurrentIndex(index.row() + 1);
        qDebug() << index.row() << index.column();
    });
    ui->stackedWidget->setCurrentIndex(0);
    ui->btnHome->setIcon(QIcon(IconHelper::Instance()->getPixmap("black", fa::home, 30, 32, 32)));
    ui->btnAdd->setIcon(QIcon(IconHelper::Instance()->getPixmap("black", fa::plus, 30, 32, 32)));
    ui->pb_RefreshDev->setToolTip(tr("广播获取ID帧，刷新设备列表"));
    ui->btnAddxxx->setToolTip(tr("Add the device whose AP is not CUBCHG100"));

    m_can = new ECanClass();
    m_thread = new CanReadThread;
    m_thread->setCan(m_can);

    qRegisterMetaType<can_message_t>("can_message_t");
    connect(m_thread, &CanReadThread::receive_data, this, [this](can_message_t msg) {
        recvieCANData(msg);
    });

    connect(ui->btnOpenPoll, &QPushButton::clicked, this, &MainForm::btnClick);
    connect(ui->btnOpenListen, &QPushButton::clicked, this, &MainForm::btnClick);

    timerForReadAddr.setInterval(1000);
    connect(&timerForReadAddr,&QTimer::timeout,this,&MainForm::RefreshAddrTimerOut);

    ui->cbProtoVer->setCurrentIndex(QSettings("config.ini", QSettings::IniFormat).value("bmu/protover", "0").toInt());
}
MainForm::~MainForm()
{
    if(ui->btnOpenPoll->text() == tr("CAN断线")){
        ui->btnOpenPoll->click();
    }
    while(m_thread->isRunning());
    if (m_can) delete m_can;
    delete ui;
}

void MainForm::SendMesGetALLAddr(int proVersion)
{
    can_message_t msg;
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);

    if(proVersion == PRO_ACTIVE_AND_PASSIVE){
        msg.id = (((0x60 & 0xFF) << 21) | ((0 & 0x01) << 17) | ((0xF0 & 0xFF) << 8) | (0xFF & 0xFF));

        msg.data[0] = 0x3F;
        msg.data[1] = 0xE0;
    }else if(proVersion == PRO_WATER_AND_MERGE){
        msg.id = 0x18FEF1FF;
        msg.data[0] = 0xC1;
    }

    if (m_can->Write(msg) != STATUS_OK) {
        qDebug()<<tr("请求板卡地址报文发送失败");
    } else {
        qDebug()<<tr("请求板卡地址报文发送成功");
    }
}


void MainForm::deal_msg(const QString& msg) {
    if (msg == "actUpgrade") {
        if (!ui->status->text().contains(tr("已连接"))) {
            myHelper::ShowMessageBoxError(tr("请打开接口!"));
            return;
        }
        if ((ui->cbProtoVer->currentIndex() != PRO_ACTIVE_AND_PASSIVE) && (ui->cbProtoVer->currentIndex() != PRO_WATER_AND_MERGE)) {
            myHelper::ShowMessageBoxError(tr("不支持该类型BMU远程升级！"));
            return;
        }
        foreach (bmuDebug *var ,bmuMap) {
            var->EnableAutoSend(false);//关闭每个设备的定时发送
        }
        //
        auto dlg = new UpdateDialog();
        auto id = connect(
            dlg, &UpdateDialog::msg_send, this,
            [&dlg,this](uint32_t id, QByteArray b) {
                can_message_t msg;
                msg.id = id;
                msg.dlc = 8;
                msg.RTR = 0;
                msg.IDE = 1;
                memset(msg.data, 0, msg.dlc);
                memcpy(msg.data, b.data(), 8);
                if (m_can->Write(msg) == STATUS_OK) {
                    dlg->ShowWriteStatus(green_Style);
                } else {
                    dlg->ShowWriteStatus(red_Style);
                }
            },
            Qt::UniqueConnection);
        dlg->exec();
        disconnect(id);
        m_can->ClearBuf();
        //        dlg->deleteLater();
    }else if(msg == "action_LogView")
    {
        savelog.show();
    }
}

void MainForm::recvieCANData(can_message_t &msg)
{
    int temp = 0;

    foreach (bmuDebug *var, bmuMap) {
        if(var->ReciveCANData(msg)){            
            break;
        }
    }

    temp = (msg.id&0x0000FF00)>>8;
    if(!bmuIDList.contains(temp)){
        bmuIDList.append(temp);
    }
}

void MainForm::RefreshDevList()
{
    // 先停止所有已存在的设备
//    foreach (bmuDebug *var, bmuMap) {
//        var->Stop();
//    }

    // 广播一次获取总线上的设备地址
    bmuIDList.clear();
    SendMesGetALLAddr(ui->cbProtoVer->currentIndex());

    // 打开一个定时器,每间隔1秒对比旧列表，到第10s,如果旧
    timerForReadAddr.start();

}
void MainForm::RefreshAddrTimerOut()
{
    static int Cnt = 0;

    Cnt++;

    if(Cnt<=10)
    {
        foreach (int var, bmuIDList) {
            if(bmuMap.keys().contains(var)){
                // 保持
            }else{
                // 添加
                if (var >= 0 && var <= 31) {
                    add_device(var);
                }
            }
        }
    }else{

        // 删除超过10s都没有通信的设备
        QMap<int, bmuDebug*>::const_iterator iter = bmuMap.constBegin();
        while (iter != bmuMap.constEnd()) {
            if(bmuIDList.contains(iter.key())){
                // 保持
            }else{
                // 删除
                if (iter.key() >= 0 && iter.key() <= 31) {
                    remove_device(iter.value()->FormIndexInListView);
                }
            }
            ++iter;
        }
        ui->pb_RefreshDev->setEnabled(true);
        Cnt = 0;
        timerForReadAddr.stop();
    }

}

void MainForm::btnClick() {
    auto btn = qobject_cast<QPushButton *>(sender());
    if (!btn) return;
    qDebug() << btn->objectName();

    if (btn->objectName() == "btnOpenPoll") {
        if (btn->text() == tr("CAN连线")) {
            if (ui->CANBaudrate->currentText() == "500K") {
                m_can->canSetBaudRate(CAN_500K);
            } else if (ui->CANBaudrate->currentText() == "250K") {
                m_can->canSetBaudRate(CAN_250K);
            } else {
                m_can->canSetBaudRate(CAN_125K);
            }
            m_can->canSetMode(VCI_MODE_NORMAL);

            for(int i =0;i<10;i++){
                _canOpenIsOk = m_can->Initialize(USBCAN2, i, 0);
                if(_canOpenIsOk)break;
            }

            if (_canOpenIsOk == STATUS_OK) {               
                if (!m_thread->isRunning()) {
                    m_thread->start();
                }
                ui->status->setStyleSheet("color:green");
                ui->status->setText(tr("已连接"));
                btn->setText(tr("CAN断线"));
            } else {
                ui->status->setStyleSheet("color:red");
                ui->status->setText(tr("连接失败"));
            }
            QSettings("config.ini", QSettings::IniFormat).setValue("bmu/baudrate", ui->CANBaudrate->currentText());
        } else {
            if (m_thread->isRunning()) {
                m_thread->stopImmediately();
            }
            btn->setText(tr("CAN连线"));
            m_can->Uninitialize();
            _canOpenIsOk = FALSE;
            ui->status->setStyleSheet("color:black");
            ui->status->setText(tr("连接关闭"));
        }
    }else if(btn->objectName() == "btnOpenListen"){
        if (ui->CANBaudrate->currentText() == "500K") {
            m_can->canSetBaudRate(CAN_500K);
        } else if (ui->CANBaudrate->currentText() == "250K") {
            m_can->canSetBaudRate(CAN_250K);
        } else {
            m_can->canSetBaudRate(CAN_125K);
        }
        m_can->canSetMode(VCI_MODE_LISTEN);
        int status = m_can->Initialize(USBCAN2, 0, 0);
        if (status == STATUS_OK) {
            //            timer->start();
            if (!m_thread->isRunning()) {
                m_thread->start();
            }
            ui->status->setStyleSheet("color:green");
            ui->status->setText(tr("已连接"));
        } else {
            ui->status->setStyleSheet("color:red");
            ui->status->setText(tr("连接失败"));
        }
        QSettings("config.ini", QSettings::IniFormat).setValue("bmu/baudrate", ui->CANBaudrate->currentText());
    }else if (btn->objectName() == "setCutOffVoltage") {

    } else if (btn->objectName() == "setMaxI") {

    } else if (btn->objectName() == "btnHome") {
        ui->stackedWidget->setCurrentIndex(0);
    } else if (btn->objectName() == "btnAdd") {

        if(ui->btnOpenPoll->text() == tr("CAN连线")){
            myHelper::ShowMessageBoxError(tr("请先打开CAN设备！"));
            return;
        }

        bool ok = false;
        QString addr_str = myHelper::showInputBox(tr("请输入设备地址 ") + "[0,31]", ok);
        if (ok) {
            int val = addr_str.toInt(&ok);
            if (ok) {
                if (val >= 0 && val <= 31) {
                    add_device(val);
                }else {
                    myHelper::ShowMessageBoxError(tr("输入设备编号不合法！"));
                }
            }
        }
    } else if (btn->objectName() == "pb_RefreshDev") {
        if(ui->btnOpenPoll->text() == tr("CAN连线")){
            myHelper::ShowMessageBoxError(tr("请先打开CAN设备！"));
            return;
        }
        RefreshDevList();
        ui->pb_RefreshDev->setEnabled(false);

    } else if (btn->objectName() == "btnAddxxx") {

    }
}



void MainForm::listMenuClick(const QPoint &pos) {  // Handle global position
    QListView *view = qobject_cast<QListView *>(sender());
    QModelIndex index;
    if (!view) {
        auto v = qobject_cast<QTableView *>(sender());
        if (v) index = v->indexAt(pos);
    } else {
        index = view->indexAt(pos);
    };
    //    if (index.row() + 1 == view->model()->rowCount()) return;
    if (!index.isValid()) return;
    // Create menu and insert some actions
    QMenu *myMenu = new QMenu(this);
    myMenu->addAction(tr("remove device"), this, [this, index]() {
        this->remove_device(index.row());
    });
    // Show context menu at handling position
    myMenu->move(cursor().pos());
    myMenu->show();
    myMenu->setAttribute(Qt::WA_DeleteOnClose);
}

void MainForm::add_device(int addr) {

    if ((addr < 0) || (addr > 31)) return;

    if (bmuMap.keys().contains(addr)) {
        myHelper::ShowMessageBoxError(tr("Device already exists."));
        return;
    }    
    qDebug() << "add dev " << addr;

    bmuDebug *page = new bmuDebug(this);
    page->SetCurrentBoardID(QString("%1").arg(addr));
    page->CANOpenIsoK = _canOpenIsOk;
    page->m_can = this->m_can;
    page->m_thread = this->m_thread;

    if (!page) return;

    int index = ui->stackedWidget->addWidget((QWidget*)page);
    bmuMap[addr] = page;
    //QString device_name = QString("bmu_")+QString("%1").arg(addr, 3, 10, QChar('0'));

    ui->listView->add_device(addr);

    ui->stackedWidget->setCurrentIndex(index);

    page->Start();
    page->FormIndexInListView = index-1;
}


void MainForm::remove_device(int page_id) {

    qDebug()<<"remove id:"<<page_id;
    if(page_id <= -1)return;

    // pagelist是从0开时操作的，其0对应stackedWidget的1，因为stackedWidget的0是主页面
    auto page = ui->stackedWidget->widget(page_id + 1);

    if (page) {

        // 移除bmumap中的成员
        QMap<int, bmuDebug*>::const_iterator iter;
        for(iter = bmuMap.constBegin();iter != bmuMap.constEnd();iter++){
            if(iter.value()->FormIndexInListView == page_id){
                break;
            }
        }
        if(iter != NULL){
            bmuMap.remove(iter.key());

            // 根据listview删除成员后，其他成员索引变化规则刷新bmumap中剩余成员的索引
            foreach (bmuDebug*var, bmuMap) {
                if(var->FormIndexInListView>=page_id){
                    var->FormIndexInListView -=1 ;
                }
            }
            ui->stackedWidget->removeWidget(page);
            page->deleteLater();
        }
    }
}

void MainForm::on_cbProtoVer_currentIndexChanged(int index)
{
    qDebug()<<"index:"<<index;
    QSettings("config.ini", QSettings::IniFormat).setValue("bmu/protover", index);
    foreach (auto var, bmuMap.values()) {
        var->ChangeUI(index);
    }
}

