#include "mainform.h"
#include "ui_mainform.h"
#include "views/bmudebug.h"
#include "views/UpdateDialog/UpdateDialog.h"

#include <myHelper.h>
#include <iconhelper.h>

#define red_Style   "min-width: 16px; min-height: 16px;max-width:16px; max-height: 16px;border-radius: 8px;  border:none;background:red"
#define green_Style "min-width: 16px; min-height: 16px;max-width:16px; max-height: 16px;border-radius: 8px;  border:none;background:green"
#define DEVICE_OP_TIME_MS 5

static uint16_t pu8ToU16(uint8_t* u8data) {
    uint16_t v = 0;
    if (!u8data) return 0;
    v = ((uint16_t)u8data[1] | (uint16_t)u8data[0] << 8);
    return v;
}

MainForm::MainForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MainForm)
{
    ui->setupUi(this);

    bmutestList.clear(); 

    // 相关UI显示初始化
    ui->btnOpenListen->hide();
    ui->canAdapterComboBox->addItem("USBCAN-II");
    ui->tb_BMUStatus->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tb_BootStatus->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    QList<int> sizes;
    sizes << 10000 << 50000;
    ui->splitter->setSizes(sizes);
    ui->listView->setContextMenuPolicy(Qt::CustomContextMenu);

    ui->tb_BMUStatus->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tb_BootStatus->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // 自动寻址操作
    ui->pb_autoAddr->setContextMenuPolicy(Qt::CustomContextMenu);
    QMenu* AutoAddrlMenu = new QMenu(this);
    AutoAddrlMenu->addAction(tr("自动寻址"), this, &MainForm::menuClicked);
    AutoAddrlMenu->actions().constLast()->setObjectName("auto_addr");
    AutoAddrlMenu->addAction(tr("地址重置"), this, &MainForm::menuClicked);
    AutoAddrlMenu->actions().constLast()->setObjectName("reset_addr");
    ui->pb_autoAddr->setMenu(AutoAddrlMenu);

    // 加载一些本地保存的参数
    ui->CANBaudrate->setCurrentText(QSettings("config.ini", QSettings::IniFormat).value("bmu/baudrate", "125K").toString());

    connect(ui->listView, &pageListView::signalDoubleClicked, this,
            [this](QModelIndex iIndex) { ui->stackedWidget->setCurrentIndex(iIndex.row()+1); });
    connect(ui->listView, &pageListView::customContextMenuRequested, this, &MainForm::listMenuClick);
    connect(ui->stackedWidget, &QStackedWidget::widgetRemoved, ui->listView, &pageListView::remove_device);
    connect(ui->stackedWidget, &QStackedWidget::currentChanged, ui->listView, &pageListView::change_device);
    connect(ui->btnHome, &QPushButton::clicked, this, &MainForm::btnClick);
    connect(ui->btnAdd, &QPushButton::clicked, this, &MainForm::btnClick);
    connect(ui->pb_RefreshDev, &QPushButton::clicked, this, &MainForm::btnClick);
//    connect(ui->btnAddxxx, &QPushButton::clicked, this, &MainForm::btnClick);
//    connect(ui->tableView, &QTableView::doubleClicked, this, [this](const QModelIndex &index) {
//        ui->stackedWidget->setCurrentIndex(index.row() + 1);
//        qDebug() << index.row() << index.column();
//    });
    ui->stackedWidget->setCurrentIndex(0);
    ui->btnHome->setIcon(QIcon(IconHelper::Instance()->getPixmap("black", fa::home, 30, 32, 32)));
    ui->btnAdd->setIcon(QIcon(IconHelper::Instance()->getPixmap("black", fa::plus, 30, 32, 32)));
    ui->pb_RefreshDev->setToolTip(tr("广播获取ID帧，刷新设备列表"));
//   ui->btnAddxxx->setToolTip(tr("Add the device whose AP is not CUBCHG100"));
//   ui->btnAddxxx->hide();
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

    timerForUI.setInterval(100);
    connect(&timerForUI,&QTimer::timeout,this,&MainForm::RefreshUITimerOut);

    ui->cbProtoVer->setCurrentIndex(QSettings("config.ini", QSettings::IniFormat).value("bmu/protover", "0").toInt());
    can_proto_ver = ui->cbProtoVer->currentIndex();
    uiChange();

    Init_dv_BMSProtocol();

}
MainForm::~MainForm()
{
    //qDebug()<<tr("程序析构");
    if(timerForReadAddr.isActive()){
        timerForReadAddr.stop();
    }
    if(timerForUI.isActive()){
        timerForUI.stop();
    }
    if (m_thread->isRunning()) {
        m_thread->stopImmediately();
    }
//    if(ui->btnOpenPoll->text() == tr("CAN断线")){
//        ui->btnOpenPoll->click();
//    }

    while(m_thread->isRunning());
    //qDebug()<<tr("程序结束");
    //if (m_can){
        //delete m_can;
    //}

    delete ui;
}


// 液冷与并充协议发送接口
void MainForm::SendCANMes_WM(uint8_t id,uint8_t value[8],int ptp, uint8_t pf)
{
    uint8_t bmu_id = id;
    can_message_t msg;
    if (ptp) {
        msg.id = 0x18D0F100 | bmu_id | ((uint32_t)pf << 16);
    } else {
        msg.id = 0x18D0F1FF | ((uint32_t)pf << 16);
    }
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);

    msg.data[0] = value[0];
    msg.data[1] = value[1];

    msg.data[2] = value[2];
    msg.data[3] = value[3];

    msg.data[4] = value[4];
    msg.data[5] = value[5];

    msg.data[6] = value[6];
    msg.data[7] = value[7];

    m_can->Write(msg);
}

// 主动与被动均衡协议发送接口
void MainForm::SendCANMes_AP(uint8_t id,uint8_t value[8],int ptp)
{
    uint8_t bmu_id = id;
    can_message_t msg;
    if (ptp) {
        msg.id = 0x0C02F100 | bmu_id;
    } else {
        msg.id = 0x0C00F1FF;
    }
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);

    msg.data[0] = value[0];
    msg.data[1] = value[1];

    msg.data[2] = value[2];
    msg.data[3] = value[3];

    msg.data[4] = value[4];
    msg.data[5] = value[5];

    msg.data[6] = value[6];
    msg.data[7] = value[7];

    m_can->Write(msg);
}

void MainForm::SendMesGetALLAddr(int proVersion)
{
    can_message_t msg;
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    can_proto_ver = proVersion;

    if(BMUPRO_IS_V1()){
        msg.id = (((0x60 & 0xFF) << 21) | ((0 & 0x01) << 17) | ((0xF0 & 0xFF) << 8) | (0xFF & 0xFF));

        msg.data[0] = 0x3F;
        msg.data[1] = 0xE0;
    }else if(BMUPRO_IS_V2()){
        msg.id = 0x18FEF1FF;
        msg.data[0] = 0xC1;
    }

    if (m_can->Write(msg) != STATUS_OK) {
        qDebug()<<tr("请求板卡地址报文发送失败");
    } else {
        qDebug()<<tr("请求板卡地址报文发送成功");
    }
}

void MainForm::menuClicked() {
    QAction* act = (QAction*)sender();
    qDebug() << act->objectName();
    if(act->objectName() == "auto_addr"){
        if(myHelper::ShowMessageBoxQuesion(tr("是否进行自动寻址？")) == QDialog::Accepted){
            autoAddrTriggerFlag = true;
        }
    }else if(act->objectName() == "reset_addr")
    {
        if(myHelper::ShowMessageBoxQuesion(tr("是否重置地址？")) == QDialog::Accepted){
            if(BMUPRO_IS_V1())
            {
                uint8_t value[8] = {0x24,0x00,0xAA,0x55,0xAA};
                // 仅广播写
                SendCANMes_AP(0xFF,value,0);
            }
            if(BMUPRO_IS_V2())
            {
                uint8_t value[8] = {0xA5,0xAA,0x55,0xAA};
                // 仅广播写
                SendCANMes_WM(0xFF,value,0,0xD0);
            }

        }
    }
}

// 上位机的自动寻址功能需要一些硬件外部条件
// 当只有一个板子需要寻址时，需要外部给低电平信号给addrin,可以一直供着，直到下一次寻址再提供低电平
// 当有多个板子串联起来后，就需要额外的板子去提供一个低电平信号，且这个控制信号需要受上位机控制
void MainForm::AutoSearchAddr(bool ok)
{
    if(ok != true){
        return;
    }
    static autoAddrState_T autoAddrState = STATE_FIRST_START;
    static uint8_t ID = 1;
    static uint8_t start_id = 1;

    if(autoAddrTriggerFlag){
        switch (autoAddrState) {
        case 0:
            {
                // 触发重新寻址 -- 广播
                if(BMUPRO_IS_V1())
                {
                    uint8_t value[8] = {0x24,0x00,0xAA,0x55,0xAA};
                    SendCANMes_AP(0xFF,value,0);
                }
                if(BMUPRO_IS_V2())
                {
                    uint8_t value[8] = {0xA5,0xAA,0x55,0xAA};
                    SendCANMes_WM(0xFF,value,0,0xD0);
                }

                autoAddrState = STATE_SET_ADDR;
                timerForUI.stop();
                bool ok;
                QString v = myHelper::showInputBox(tr("请填入起始ID"), ok);
                if (ok) {
                    bool result;
                    start_id = v.toInt(&result,10);
                    if(result == false){
                        myHelper::ShowMessageBoxError(tr("起始ID设置异常"),tr("错误"));
                        autoAddrState = STATE_END;
                        start_id = 1;
                    }
                    ID = start_id;
                }else{
                    autoAddrState = STATE_END;
                }
                timerForUI.start();
                break;
            }
        case STATE_SET_ADDR:
            {                
                if(ID == start_id){
                    timerForUI.stop();
                    myHelper::ShowMessageBoxInfo(tr("请将第一块板子Addr_IN拉低"));
                    timerForUI.start();
                }

                // 对当前addrin电平为高的板卡进行寻址--广播
                // 触发重新寻址 -- 广播
                if(BMUPRO_IS_V1())
                {
                    uint8_t value[8] = {0x24,0x00,0x55};
                    value[4] = ID;
                    SendCANMes_AP(0xFF,value,0);
                }
                if(BMUPRO_IS_V2())
                {
                    uint8_t value[8] = {0xA5,0x55};
                    value[3] = ID;
                    SendCANMes_WM(0xFF,value,0,0xD0);
                }

                memset(rxSearchIdTemp,0,8);
                autoAddrState = STATE_ADDR_CONFIRM;
                break;
            }
        case STATE_ADDR_CONFIRM:
            {   // 收到寻址确认命令
                if(BMUPRO_IS_V1())
                {
                    if(rxSearchIdTemp[0] == 0xA4 &&
                       rxSearchIdTemp[1] == 0x00 &&
                       rxSearchIdTemp[2] == 0x55 &&
                       rxSearchIdTemp[4] == ID){

                        // 将当前ID的板子的地址电平输出为高
                        uint8_t value[8] = {0x24,0x00,0x33,0x01,0x00};
                        // 仅点对点写
                        SendCANMes_AP(ID,value,1);
                        memset(rxSearchIdTemp,0,8);

                        ID++;
                        autoAddrState = STATE_FRONT_B_UNSEL;
                    }else{
                        autoAddrState = STATE_END;
                    }
                }
                if(BMUPRO_IS_V2())
                {
                    if(rxSearchIdTemp[0] == 0xA5 &&
                       rxSearchIdTemp[1] == 0x55 &&
                       rxSearchIdTemp[3] == ID){

                        // 将当前ID的板子的地址电平输出为高
                        uint8_t value[8] = {0xA5,0x33,0x01,0x00};
                        // 仅点对点写
                        SendCANMes_WM(ID,value,1,0xD0);
                        memset(rxSearchIdTemp,0,8);

                        ID++;
                        autoAddrState = STATE_FRONT_B_UNSEL;
                    }else{
                        autoAddrState = STATE_END;
                    }
                }
                break;
            }
        case STATE_FRONT_B_UNSEL:
            {

                if(BMUPRO_IS_V1())
                {
                    // 收到电平升高成功的回复
                    if(rxSearchIdTemp[0] == 0xA4 &&
                       rxSearchIdTemp[1] == 0x00 &&
                       rxSearchIdTemp[2] == 0x33 &&
                       rxSearchIdTemp[3] == 0x01){

                        if(ID>=(start_id+2)){
                            // 将当前ID-1的板子的地址电平输出为低
                            uint8_t value[8] = {0x24,0x00,0x33,0x00};
                            // 仅点对点写
                            SendCANMes_AP(ID-1-1,value,1);
                            memset(rxSearchIdTemp,0,8);
                            autoAddrState = STATE_UNSEL_CONFIRM;
                        }else{
                            timerForUI.stop();
                            myHelper::ShowMessageBoxInfo(tr("请将第一块板子Addr_IN拉高"));
                            timerForUI.start();
                            autoAddrState = STATE_SET_ADDR;
                        }

                    }else{
                        autoAddrState = STATE_END;
                    }
                }
                if(BMUPRO_IS_V2())
                {
                    // 收到电平升高成功的回复
                    if(rxSearchIdTemp[0] == 0xA5 &&
                       rxSearchIdTemp[1] == 0x33 &&
                       rxSearchIdTemp[2] == 0x01){

                        if(ID>=(start_id+2)){
                            // 将当前ID-1的板子的地址电平输出为低
                            uint8_t value[8] = {0xA5,0x33,0x00};
                            // 仅点对点写
                            SendCANMes_WM(ID-1-1,value,1,0xD0);
                            memset(rxSearchIdTemp,0,8);
                            autoAddrState = STATE_UNSEL_CONFIRM;
                        }else{
                            timerForUI.stop();
                            myHelper::ShowMessageBoxInfo(tr("请将第一块板子Addr_IN拉高"));
                            timerForUI.start();
                            autoAddrState = STATE_SET_ADDR;
                        }

                    }else{
                        autoAddrState = STATE_END;
                    }
                }
                break;
            }
        case STATE_UNSEL_CONFIRM:
            {
                if(BMUPRO_IS_V1())
                {
                    // 收到电平拉低成功的回复
                    if(rxSearchIdTemp[0] == 0xA4 &&
                       rxSearchIdTemp[1] == 0x00 &&
                       rxSearchIdTemp[2] == 0x33 &&
                       rxSearchIdTemp[3] == 0x00){

                        memset(rxSearchIdTemp,0,8);
                        autoAddrState = STATE_SET_ADDR;
                    }else{
                        autoAddrState = STATE_END;
                    }
                }
                if(BMUPRO_IS_V2())
                {
                    // 收到电平拉低成功的回复
                    if(rxSearchIdTemp[0] == 0xA5 &&
                       rxSearchIdTemp[1] == 0x33 &&
                       rxSearchIdTemp[2] == 0x00){

                        memset(rxSearchIdTemp,0,8);
                        autoAddrState = STATE_SET_ADDR;
                    }else{
                        autoAddrState = STATE_END;
                    }
                }
                break;
            }
        case STATE_END:
            {
            // 未收到寻址确认指令，退出此次寻址
                autoAddrTriggerFlag = false;
                ID = start_id;
                autoAddrState = STATE_FIRST_START;
                memset(rxSearchIdTemp,0,8);
                myHelper::ShowMessageBoxInfo(tr("搜寻结束"));
                break;
            }
        default:
            break;
        }
    }
}

void MainForm::deal_msg(const QString& msg) {
    if (msg == "actUpgrade") {
        if (!ui->status->text().contains(tr("已连接"))) {
            myHelper::ShowMessageBoxError(tr("请打开接口!"));
            return;
        }
        if ((!BMUPRO_IS_V2())&&(!BMUPRO_IS_V1())) {
            myHelper::ShowMessageBoxError(tr("不支持该类型BMU远程升级！"));
            return;
        }
        QList <int> deviceId;

        foreach (bmuDebug *var ,bmuMap) {
            var->EnableAutoSend(false);//关闭每个设备的定时发送
            deviceId.append(var->GetBmuID());
            qInfo() << "关闭发送和界面-ID:"<< var->GetBmuID();
        }

        for(int tryCnt = 0; (ui->listView->model()->rowCount() >= 0)&&(tryCnt < 100) ; tryCnt++)
        {
            remove_device(0);
            myHelper::Sleep(DEVICE_OP_TIME_MS);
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
                    dlg->ShowWriteStatusError(false);
                } else {
                    dlg->ShowWriteStatusError(true);
                }
            },
            Qt::UniqueConnection);

        disconnect(&timerForUI,&QTimer::timeout,this,&MainForm::RefreshUITimerOut);
        dlg->exec();
        connect(&timerForUI,&QTimer::timeout,this,&MainForm::RefreshUITimerOut);

        m_thread->setCan(m_can);
        disconnect(id);
        m_can->ClearBuf();

        foreach (int id ,deviceId) {
            if (!bmuMap.contains(id))
            {
                add_device(id, true);
            }
            myHelper::Sleep(DEVICE_OP_TIME_MS);
        }
        //        dlg->deleteLater();
    }else if(msg == "action_LogView")
    {
        savelog.show();
    }
}

void MainForm::recvieCANData(can_message_t &msg)
{
    bool goOn = false;
    int addr = 0;

    if(BMUPRO_IS_V1()){
        Packet_Typedef CanPacket;
        if (true == dv_BMSProtocol.packet_unpack(&msg, &CanPacket)){

            addr = CanPacket.id.SrcAddr;
            uint16_t value_type = CanPacket.u16ValueType;

            if (CanPacket.id.ErrType != BMSP_ERR_OK){
            }else if (CanPacket.id.SrcAddr >= SYS_MAX_BmuNum){
            }else if(CanPacket.id.ProtoNo == BMSP_PROTNO){
                if (CanPacket.u8MsgType != BMSP_MSGTYPE_BYTE_GET_REPLY && CanPacket.u8MsgType != BMSP_MSGTYPE_BYTE_SET_REPLY &&
                    CanPacket.u8MsgType != BMSP_MSGTYPE_BYTE_READ_REPLY&& CanPacket.u8MsgType != BMSP_MSGTYPE_AUTO_LOAD) {

                }else{
                    if(CanPacket.u8MsgType == BMSP_MSGTYPE_AUTO_LOAD){
                        // 主动均衡版本APP主动上传报文
                        addAutoDicHandleRequest();
                        if(!app_auto_dic.keys().contains(addr))
                        {
                            BMU_STATUS_T *app_status = new BMU_STATUS_T;
                            app_auto_dic[addr] = app_status;
                        }

                        app_auto_dic[addr]->u8_CurrentBomaAddr = CanPacket.u8Data[0];
                        app_auto_dic[addr]->u8_CurrentConnectAddr = CanPacket.u8Data[1];
                        app_auto_dic[addr]->u16_StatusInfor = pu8ToU16(&CanPacket.u8Data[2]);
                        app_auto_dic[addr]->u16_MCU_ID = pu8ToU16(&CanPacket.u8Data[4]);
                        app_auto_dic[addr]->bl_initFlag = false;
                    }else{
                        if(value_type == BMSP_VALUE_READ_ADDR_TRIGGER){
                            if(!addrDic.contains(addr)){
                                board_addr_t *temp = new board_addr_t;
                                addrDic[addr] = temp;
                            }
                            addrDic[addr]->boma = pu8ToU16(&CanPacket.u8Data[0]);
                            addrDic[addr]->addr = pu8ToU16(&CanPacket.u8Data[2]);
                        }

                        // 设备上线记录,不取主动上传的值，而是读取bmu回应的帧
                        if(!bmuIDList.contains(addr)){
                            bmuIDList.append(addr);
                        }
                        goOn = true;


                        if(CanPacket.u8MsgType == BMSP_MSGTYPE_BYTE_SET_REPLY){
                            if(value_type == 0x400)
                            {
                                memcpy(rxSearchIdTemp,&msg.data[0],8);
                                goOn = false;
                            }
                        }

                    }                   
                }
            }else if (CanPacket.id.ProtoNo == ATUP_PROTNO){
                // 主动均衡版本BOOT主动上传报文
                addAutoDicHandleRequest();
                if(!boot_auto_dic.keys().contains(addr))
                {
                    BMU_BOOT_T *boot_status = new BMU_BOOT_T;

                    boot_status->EnterBootCnt = 0;
                    boot_auto_dic[addr] = boot_status;
                }

                boot_auto_dic[addr]->EnterBootCnt++;
                if(boot_auto_dic[addr]->EnterBootCnt == 0)
                {
                    boot_auto_dic[addr]->EnterBootCnt = 1;
                }
                boot_auto_dic[addr]->PrjNum = pu8ToU16(&msg.data[0]);
                boot_auto_dic[addr]->BootVersion = pu8ToU16(&msg.data[2]);
                boot_auto_dic[addr]->bl_initFlag = false;
            }
        }
    }else if(BMUPRO_IS_V2()){
        J1939_Packet_Typedef CanPacket;

        uint8_t BmuAddr;      // BMU偏移地址
        uint8_t PCAddr;       // pc偏移地址
        uint16_t value_type;  // 报文值类型
        uint8_t EDP = 0;      // 报文EDP
        uint8_t DP =  0;      // 报文DP
        if (true == J1939_Unpack(&msg, &CanPacket)) {
            PCAddr = CanPacket.id.SA;
            BmuAddr = CanPacket.id.PS;
            addr = BmuAddr;
            value_type = CanPacket.id.PF;
            EDP = CanPacket.id.EDP;
            DP = CanPacket.id.DP;
            if( PCAddr == 0xF1 || PCAddr == 0xF0 || PCAddr == 0xFF){
                if (BmuAddr < SYS_MAX_BmuNum){
                    if(value_type == 0xFE){
                        // 并充APP主动上传报文
                        addAutoDicHandleRequest();
                        if(!app_auto_dic_wm.contains(BmuAddr))
                        {
                            APP_AutoUPLoad_WM *status = new APP_AutoUPLoad_WM;
                            app_auto_dic_wm[BmuAddr] = status;
                        }
                        app_auto_dic_wm[BmuAddr]->u8_BomaAddr = CanPacket.u8Data[0];
                        app_auto_dic_wm[BmuAddr]->u8_ConnectAddr = CanPacket.u8Data[1];
                        app_auto_dic_wm[BmuAddr]->u16_StatusInfor= pu8ToU16(&CanPacket.u8Data[2]);
                        app_auto_dic_wm[BmuAddr]->u16_AlarmInfor = pu8ToU16(&CanPacket.u8Data[4]);
                        app_auto_dic_wm[BmuAddr]->u16_MCU_ID     = pu8ToU16(&CanPacket.u8Data[6]);
                        app_auto_dic_wm[BmuAddr]->bl_initFlag    = false;

                        // 并充设备上线记录,地址信息主动上传和下发指令应答都存在，这里就去主动上传的信息
                        if(!bmuIDList.contains(addr)){
                            bmuIDList.append(addr);
                        }

                    }else if(value_type == 0xC2 && EDP == 1 && DP == 1){
                        // Boot主动上传的数据0x1BC2xxxx;APP协议里不能存在EDP=1,DP=1,value_type == 0xC2的情况，会造成上位机误解
                        addAutoDicHandleRequest();
                        if(!boot_auto_dic_wm.contains(BmuAddr))
                        {
                            BOOT_AutoUPLoad_WM *status = new BOOT_AutoUPLoad_WM;

                            status->u8_EnterBootCnt = 0;
                            boot_auto_dic_wm[BmuAddr] = status;
                        }

                        boot_auto_dic_wm[BmuAddr]->u8_EnterBootCnt++;
                        if(boot_auto_dic_wm[BmuAddr]->u8_EnterBootCnt == 0 )
                        {
                            boot_auto_dic_wm[BmuAddr]->u8_EnterBootCnt = 1;
                        }
                        boot_auto_dic_wm[BmuAddr]->u16_PrjNum = pu8ToU16(&msg.data[0]);
                        boot_auto_dic_wm[BmuAddr]->u16_BootVersion = pu8ToU16(&msg.data[2]);
                        boot_auto_dic_wm[BmuAddr]->bl_initFlag = false;
                    }else{
                        if(value_type == 0xD0){
                            memcpy(rxSearchIdTemp,&msg.data[0],8);
                            goOn = false;
                        }else{
                            goOn = true;
                        }
                    }

                }
            }
        }
    }

    // 转发接收报文到子对象
    foreach (bmuDebug *var, bmuMap) {
        if(var->ReciveCANData(addr,msg,goOn)){
            break;
        }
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
            if(bmuMap.contains(var)){
                // 保持
            }else{
                // 添加
                if (var >= 0 && var <= 31) {
                    add_device(var,TRUE);
                }
            }
        }
    }else{

        // 删除超过10s都没有通信的设备
        std::sort(bmuIDList.begin(), bmuIDList.end());//从小到大
        QMap<int, bmuDebug*>::const_iterator iter = bmuMap.constBegin();
        while (iter != bmuMap.constEnd()) {
            if(bmuIDList.contains(iter.key())){
                // 保持
            }else{
                // 删除
                if (iter.key() >= 0 && iter.key() <= 31) {

                    remove_device(bmuMap.keys().indexOf(iter.key()));
                }
            }
            ++iter;
        }
        ui->pb_RefreshDev->setEnabled(true);
        Cnt = 0;
        timerForReadAddr.stop();
    }

}

void MainForm::UpDateBootStatusUI()
{
    int boot_dic_row = 0;
    int currentRow = 0;
    static int clearCnt = 0;

    foreach (BMU_BOOT_T* var, boot_auto_dic)
    {
        if(var->bl_initFlag == false)
        {
            boot_dic_row++;
        }
    }
    clearCnt++;
    if(clearCnt>1000)
    {
        ui->tb_BootStatus->clearContents();
        clearCnt = 0;
    }

    ui->tb_BootStatus->setRowCount(boot_dic_row);
    ui->tb_BootStatus->setEditTriggers(QAbstractItemView::NoEditTriggers);

    if(boot_dic_row == 0)
    {
        return;
    }

    QMap<int,BMU_BOOT_T*>::Iterator item;
    for (item = boot_auto_dic.begin(); item != boot_auto_dic.end(); item++)
    {
        if(item.value()->bl_initFlag == true)
        {
            continue;
        }
        BMU_BOOT_T * data = item.value();
        //是否进入Boot
        if(data->EnterBootCnt != 0)
        {
            ui->tb_BootStatus->setItem(currentRow,0,new QTableWidgetItem(tr("是")));
        }
        else
        {
            ui->tb_BootStatus->setItem(currentRow,0,new QTableWidgetItem(tr("否")));
        }


        // 进入boot计数
        ui->tb_BootStatus->setItem(currentRow,1,new QTableWidgetItem(tr("%1").arg(data->EnterBootCnt)));


        // boot版本
        QString bigpv   = QString::number((data->PrjNum>>8), 10).rightJustified(2,'0');
        QString smallpv = QString::number((uint8_t)data->PrjNum, 10).rightJustified(2,'0');
        QString bigsv   = QString::number((data->BootVersion>>8), 10).rightJustified(2,'0');
        QString smallsv = QString::number((uint8_t)data->BootVersion, 10).rightJustified(2,'0');
        ui->tb_BootStatus->setItem(currentRow,2,new QTableWidgetItem("V"+bigpv+"."+smallpv +"." +bigsv+"." +smallsv));

        //这里的设置有可能操作nullptr，不清楚为什么，如果在设置文本后马上操作对齐有概率闪退,(setItem本质上是个委托？猜的)
        for(int col = 0; col < ui->tb_BMUStatus->columnCount(); col++)
        {
            if(ui->tb_BMUStatus->item(currentRow,col)!=nullptr)
            {
                ui->tb_BMUStatus->item(currentRow,col)->setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);
            }
        }

        currentRow++;
    }
    //ui->tb_BootStatus->resizeColumnsToContents();
}

void MainForm::UpDateBMUStatusUI()
{
    int app_dic_row = 0;
    int currentRow = 0;
    static int clearCnt = 0;

    foreach (BMU_STATUS_T* var, app_auto_dic)
    {
        if(var->bl_initFlag == false)
        {
            app_dic_row++;
        }
    }

    clearCnt++;
    if(clearCnt>1000)
    {
        ui->tb_BMUStatus->clearContents();
        clearCnt = 0;
    }

    ui->tb_BMUStatus->setRowCount(app_dic_row);

    ui->tb_BMUStatus->setEditTriggers(QAbstractItemView::NoEditTriggers);

    if(app_dic_row == 0)
    {
        return;
    }

    QMap<int,BMU_STATUS_T*>::Iterator item;
    for (item = app_auto_dic.begin(); item != app_auto_dic.end(); ++item)
    {
        if(item.value()->bl_initFlag == true)
        {
            continue;
        }
        BMU_STATUS_T* data = item.value();

        // ID 地址
        ui->tb_BMUStatus->setItem(currentRow,0,new QTableWidgetItem(tr("%1").arg(item.key())));

        // 拨码地址
        ui->tb_BMUStatus->setItem(currentRow,1,new QTableWidgetItem(tr("%1").arg(data->u8_CurrentBomaAddr)));

        // 通信地址
        ui->tb_BMUStatus->setItem(currentRow,2,new QTableWidgetItem(tr("%1").arg(data->u8_CurrentConnectAddr)));

        // 状态信息
        //ui->tb_BMUStatus->setItem(i,3,new QTableWidgetItem(tr("%1").arg(app_status_dic[i]->u16_StatusInfor,16,2,QChar('0')).insert(4,' ').insert(9,' ').insert(14,' ')));
        ui->tb_BMUStatus->setItem(currentRow,3,new QTableWidgetItem(tr("0x%1").arg(data->u16_StatusInfor,4,16,QChar('0'))));

        // MCU_ID
        ui->tb_BMUStatus->setItem(currentRow,4,new QTableWidgetItem(tr("0x%1").arg(data->u16_MCU_ID,4,16,QChar('0'))));

        //这里的设置有可能操作nullptr，不清楚为什么，如果在设置文本后马上操作对齐有概率闪退,(setItem本质上是个委托？猜的)
        for(int col = 0; col < ui->tb_BMUStatus->columnCount(); col++)
        {
            if(ui->tb_BMUStatus->item(currentRow,col)!=nullptr)
            {
                ui->tb_BMUStatus->item(currentRow,col)->setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);
            }
        }
        currentRow++;
    }

    //ui->tb_BMUStatus->resizeColumnsToContents();
}

void MainForm::UpDateBootStatusUI_WM()
{
    int boot_dic_row = 0;
    int currentRow = 0;
    static int clearCnt = 0;

    QMap<int,BOOT_AutoUPLoad_WM*>*bootDic = &(boot_auto_dic_wm);
    QMap<int,BOOT_AutoUPLoad_WM*>::Iterator item;

    foreach (BOOT_AutoUPLoad_WM *var, bootDic->values())
    {
        if(var->bl_initFlag == false)
        {
            boot_dic_row++;
        }
    }
    clearCnt++;
    if(clearCnt>1000)
    {
        ui->tb_BootStatus->clearContents();
        clearCnt = 0;
    }

    ui->tb_BootStatus->setRowCount(boot_dic_row);
    ui->tb_BootStatus->setEditTriggers(QAbstractItemView::NoEditTriggers);

    if(boot_dic_row == 0)
    {
        return;
    }

    for (item = bootDic->begin(); item != bootDic->end(); item++)
    {
        if(item.value()->bl_initFlag == true)
        {
            continue;
        }

        //是否进入Boot
        if(item.value()->u8_EnterBootCnt != 0)
        {
            ui->tb_BootStatus->setItem(currentRow,0,new QTableWidgetItem(tr("是")));
        }
        else
        {
            ui->tb_BootStatus->setItem(currentRow,0,new QTableWidgetItem(tr("否")));
        }

        // 进入boot计数
        ui->tb_BootStatus->setItem(currentRow,1,new QTableWidgetItem(tr("%1").arg(item.value()->u8_EnterBootCnt)));

        // boot版本
        QString bigpv   = QString::number((item.value()->u16_PrjNum>>8), 10).rightJustified(2,'0');
        QString smallpv = QString::number((uint8_t)item.value()->u16_PrjNum, 10).rightJustified(2,'0');
        QString bigsv   = QString::number((item.value()->u16_BootVersion>>8), 10).rightJustified(2,'0');
        QString smallsv = QString::number((uint8_t)item.value()->u16_BootVersion, 10).rightJustified(2,'0');
        ui->tb_BootStatus->setItem(currentRow,2,new QTableWidgetItem("V"+bigpv+"."+smallpv +"." +bigsv+"." +smallsv));

        //这里的设置有可能操作nullptr，不清楚为什么，如果在设置文本后马上操作对齐有概率闪退,(setItem本质上是个委托？猜的)
        for(int col = 0; col < ui->tb_BMUStatus->columnCount(); col++)
        {
            if(ui->tb_BMUStatus->item(currentRow,col)!=nullptr)
            {
                ui->tb_BMUStatus->item(currentRow,col)->setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);
            }
        }
        currentRow++;
    }
}

void MainForm::UpDateBMUStatusUI_WM()
{
    int app_dic_row = 0;
    int currentRow = 0;
    static int clearCnt = 0;

    QMap<int,APP_AutoUPLoad_WM*>*appDic = &(app_auto_dic_wm);
    QMap<int,APP_AutoUPLoad_WM*>::Iterator item;

    foreach (APP_AutoUPLoad_WM* var, appDic->values())
    {
        if(var->bl_initFlag == false)
        {
            app_dic_row++;
        }
    }

    clearCnt++;
    if(clearCnt>1000)
    {
        ui->tb_BMUStatus->clearContents();
        clearCnt = 0;
    }

    ui->tb_BMUStatus->setRowCount(app_dic_row);

    ui->tb_BMUStatus->setEditTriggers(QAbstractItemView::NoEditTriggers);

    if(app_dic_row == 0)
    {
        return;
    }

    for (item = appDic->begin(); item != appDic->end(); ++item)
    {
        if(item.value()->bl_initFlag == true)
        {
            continue;
        }
        qDebug()<< item.key()
                << item.value()->u8_BomaAddr
                << item.value()->u8_ConnectAddr
                << tr("0x%1").arg(item.value()->u16_StatusInfor,4,16,QChar('0')).toUpper()
                << tr("0x%1").arg(item.value()->u16_AlarmInfor,4,16,QChar('0')).toUpper()
                << tr("0x%1").arg(item.value()->u16_MCU_ID,4,16,QChar('0')).toUpper();
        // ID 地址
        ui->tb_BMUStatus->setItem(currentRow,0,new QTableWidgetItem(tr("%1").arg(item.key())));

        // 拨码地址
        ui->tb_BMUStatus->setItem(currentRow,1,new QTableWidgetItem(tr("%1").arg(item.value()->u8_BomaAddr)));

        // 通信地址
        ui->tb_BMUStatus->setItem(currentRow,2,new QTableWidgetItem(tr("%1").arg(item.value()->u8_ConnectAddr)));

        // 状态信息
        //ui->tb_BMUStatus->setItem(i,3,new QTableWidgetItem(tr("%1").arg(app_status_dic[i]->u16_StatusInfor,16,2,QChar('0')).insert(4,' ').insert(9,' ').insert(14,' ')));
        ui->tb_BMUStatus->setItem(currentRow,3,new QTableWidgetItem(tr("0x%1").arg(item.value()->u16_StatusInfor,4,16,QChar('0')).toUpper()));

        // 告警信息
        ui->tb_BMUStatus->setItem(currentRow,4,new QTableWidgetItem(tr("0x%1").arg(item.value()->u16_AlarmInfor,4,16,QChar('0')).toUpper()));

        // MCU_ID
        ui->tb_BMUStatus->setItem(currentRow,5,new QTableWidgetItem(tr("0x%1").arg(item.value()->u16_MCU_ID,4,16,QChar('0')).toUpper()));

        //这里的设置有可能操作nullptr，不清楚为什么，如果在设置文本后马上操作对齐有概率闪退,(setItem本质上是个委托？猜的)
        for(int col = 0; col < ui->tb_BMUStatus->columnCount(); col++)
        {
            if(ui->tb_BMUStatus->item(currentRow,col)!=nullptr)
            {
                ui->tb_BMUStatus->item(currentRow,col)->setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);
            }
        }

        currentRow++;
    }
}

void MainForm::on_pb_update_app_status_clicked()
{
    if (BMUPRO_IS_V1())
    {
        foreach (BMU_STATUS_T* var, app_auto_dic)
        {
            var->bl_initFlag = true;
        }
    }
    else if(BMUPRO_IS_V2())
    {
        foreach (APP_AutoUPLoad_WM* var, app_auto_dic_wm)
        {
            var->bl_initFlag = true;
        }
    }
}

void MainForm::on_pb_update_boot_status_clicked()
{

    if (BMUPRO_IS_V1())
    {
        QMap<int,BMU_BOOT_T*>::Iterator ditem;
        for (ditem = boot_auto_dic.begin(); ditem != boot_auto_dic.end(); ++ditem)
        {
            ditem.value()->bl_initFlag = true;
        }
    }
    else if(BMUPRO_IS_V2())
    {
        QMap<int,BOOT_AutoUPLoad_WM*>::Iterator ditem;
        for (ditem = boot_auto_dic_wm.begin(); ditem != boot_auto_dic_wm.end(); ++ditem)
        {
            ditem.value()->bl_initFlag = true;
        }
    }
}

void MainForm::uiChange()
{
    ui->statusBar->setText("");

    if (BMUPRO(PRO_AP_MOS_16)) {
        if(ui->tb_BMUStatus->columnCount() == 6){
            QStringList strs = {tr("ID地址"),tr("拨码地址"),tr("通信地址"),tr("状态信息(H)"),tr("MCU_ID(H)")};
            ui->tb_BMUStatus->setColumnCount(5);
            ui->tb_BMUStatus->setHorizontalHeaderLabels(strs);
        }
        ui->pb_autoAddr->show();
    }else if (BMUPRO(PRO_A_PAR_16)){
        if(ui->tb_BMUStatus->columnCount() == 5){
            QStringList strs = {tr("ID地址"),tr("拨码地址"),tr("通信地址"),tr("状态信息(H)"),tr("告警信息(H)"),tr("MCU_ID(H)")};
            ui->tb_BMUStatus->setColumnCount(6);
            ui->tb_BMUStatus->setHorizontalHeaderLabels(strs);
        }
        ui->pb_autoAddr->hide();
    }else if(BMUPRO(PRO_A_MOS_52)){
        if(ui->tb_BMUStatus->columnCount() == 5){
            QStringList strs = {tr("ID地址"),tr("拨码地址"),tr("通信地址"),tr("状态信息(H)"),tr("告警信息(H)"),tr("MCU_ID(H)")};
            ui->tb_BMUStatus->setColumnCount(6);
            ui->tb_BMUStatus->setHorizontalHeaderLabels(strs);
        }
        ui->pb_autoAddr->show();
    }else if(BMUPRO(PRO_A_PAR_64)){
        if(ui->tb_BMUStatus->columnCount() == 5){
            QStringList strs = {tr("ID地址"),tr("拨码地址"),tr("通信地址"),tr("状态信息(H)"),tr("告警信息(H)"),tr("MCU_ID(H)")};
            ui->tb_BMUStatus->setColumnCount(6);
            ui->tb_BMUStatus->setHorizontalHeaderLabels(strs);
        }
        ui->pb_autoAddr->show();
    }else if(BMUPRO(PRO_A_MOS_64))
    {
        if(ui->tb_BMUStatus->columnCount() == 5){
            QStringList strs = {tr("ID地址"),tr("拨码地址"),tr("通信地址"),tr("状态信息(H)"),tr("告警信息(H)"),tr("MCU_ID(H)")};
            ui->tb_BMUStatus->setColumnCount(6);
            ui->tb_BMUStatus->setHorizontalHeaderLabels(strs);
        }
        ui->pb_autoAddr->show();
    }

}

void MainForm::RefreshUITimerOut()
{
    static int Cnt = 1;
    static bool loopFlag = false;


    QMap<int, bmuDebug*>::const_iterator bmuMapIter;

    // qDebug()<<"100ms";
    // 200ms
    if((Cnt % 2) == 0){

        // qDebug()<<"200ms";
        // 200ms 刷新一次当前展示的板卡UI
        // 200ms 轮询请求一个板卡的概述信息
        // 每一次发送成功一个bmu请求数据,则退出for循环,若遇到不需要自动发送的bmu,则跳过,然后发送下一个需要自动发送的bmu
        for (bmuMapIter = bmuMap.constBegin(); bmuMapIter!=bmuMap.constEnd(); ) {
            // qDebug()<<"id:"<<bmuMapIter.key()<<"last id:"<<bmuMap.lastKey();
            if(bmuMapIter.value()->SendAskDataIsOk == loopFlag){
                bmuMapIter.value()->SendAskDataIsOk = !loopFlag;

                if(bmuMapIter.value()->GetAutoSendState()){
                    bmuMapIter.value()->SendCANAskData();
                    qInfo() << "auto Send Id:" << bmuMapIter.key() << bmuMapIter.value()->CurrentBMUID() ;
                    if(bmuMapIter.value()->BmuInfor.RxCnt++ >= 10){
                        bmuMapIter.value()->UpdataBmuReciveState(false);
                    }
                    else{
                        bmuMapIter.value()->UpdataBmuReciveState(true);
                    }
                    ++bmuMapIter;
                    break;
                }else{
                    ++bmuMapIter;
                    continue;
                }
            }
            ++bmuMapIter;
        }

        if(bmuMapIter == bmuMap.constEnd()){
            loopFlag = !loopFlag;
        }else{// 当退出for循环后，bmuMapIter不是end，则检索自bmuMapIter位置及后面位置是否有不需要自动发送的bmu,有则
              // 直接退出while,上文的for循环会去执行这一个需要自动发送的bmu,若没有,则一直检索到最后一个元素，若到最后一
              // 元素都没有需要自动发送的bmu,则取反loopFlag,若存在，则不取反loopFlag
            while(bmuMapIter != bmuMap.constEnd()){
                if(bmuMapIter.value()->GetAutoSendState()){
                    break;
                }else{
                    bmuMapIter++;
                    if(bmuMapIter == bmuMap.constEnd()){
                        loopFlag = !loopFlag;
                    }
                }
            }
        }

        AutoSearchAddr(autoAddrTriggerFlag);
    }
    // 500ms
    if((Cnt % 5) == 0){
        // 定时刷新捕捉到的对象触发标志
        static uint8_t getCMD = 0;
        foreach (bmuDebug*bmu, bmuMap) {
            if(bmu->BmuInfor.GetALLAddrFlag){
                getCMD = 0x01;
                bmu->BmuInfor.GetALLAddrFlag = false;
            }
        }

        QStringList res;
        QMap<uint,board_addr_t*>::Iterator item;
        for (item = addrDic.begin(); item != addrDic.end();item++)
        {
            res << tr("地址%1,拨码:%2").arg(item.value()->addr).arg(item.value()->boma);
        }

        switch (getCMD) {
        case 0x01:
            ui->statusBar->setText(res.join(";"));
            break;
        default:
            ui->statusBar->setText("");
            break;
        }
        // 定时刷新主动上传到的信息
        if(isAutoDicHandleRequest())
        {
            if (BMUPRO_IS_V1()){
                UpDateBootStatusUI();
                UpDateBMUStatusUI();
            }
            else if (BMUPRO_IS_V2()){
                UpDateBootStatusUI_WM();
                UpDateBMUStatusUI_WM();
            }
            clearAutoDicHandleRequest();
        }


        if (m_thread->reciveStatus) {
            ui->com->setStyleSheet(green_Style);
            ui->statusBar_RxState->setText(tr(""));
            ui->statusBar_RxState->setStyleSheet("color:green");
        } else {
            ui->com->setStyleSheet(red_Style);
            ui->statusBar_RxState->setText(tr("接收失败"));
            ui->statusBar_RxState->setStyleSheet("color:red");
        }
    }


    if(m_thread->needROpen)
    {
        if(ui->btnOpenPoll->text() == tr("CAN断线")){
              ui->btnOpenPoll->click();

        }
        else if(ui->btnOpenPoll->text() == tr("CAN连线")){
              ui->btnOpenPoll->click();
              if(_canOpenIsOk == STATUS_OK){
                  m_thread->needROpen = false;
              }
        }
    }

    Cnt++;// 当Cnt等于2和5的最小公倍数+1时，需要将Cnt置1
    if(Cnt == 11){
        Cnt = 1;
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
                    if(!timerForUI.isActive()){
                        timerForUI.start();
                    }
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
                m_thread->wait();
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

        addr_str.remove(" ");
        if (ok) {
            QList<int> idList;
            if(addr_str.contains("-"))
            {
                //ID范围
                QRegExp reg("([0-9+])-([0-9]+)");
                int min = -1;
                int max = -1;

                reg.indexIn(addr_str);

                min = reg.cap(1).toInt();
                max = reg.cap(2).toInt();

                for(int id = 0; id <= 31; id++)
                {
                    if(id >= min && id <= max)
                    {
                        qDebug()<< "+" << id;
                        idList.append(id);
                    }
                }
            }
            else
            {
                idList.append(addr_str.toInt(&ok));
            }

            //添加
            qDebug()<<idList;
            foreach(int id, idList)
            {
                if (id >= 0 && id <= 31) {
                    add_device(id,FALSE);
                    myHelper::Sleep(DEVICE_OP_TIME_MS);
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

void MainForm::add_device(int addr,bool needstart) {

    if ((addr < 0) || (addr > 31)) return;

    if (bmuMap.contains(addr)) {
//        myHelper::ShowMessageBoxError(tr("Device already exists."));
        return;
    }    
    qInfo() << "add dev " << addr;

    bmuDebug *page = new bmuDebug();
    connect(page,&bmuDebug::AskMCUID,this,&MainForm::GetMCUID);
    connect(page,&bmuDebug::AskClearAddrMap,this,&MainForm::ClearAddrMap);
    page->SetCurrentBoardID(QString("%1").arg(addr));
    page->CANOpenIsoK = _canOpenIsOk;
    page->m_can = this->m_can;
    page->m_thread = this->m_thread;

    if (!page) return;

    int index;
    bmuMap[addr] = page;
    index = bmuMap.keys().indexOf(addr);
    ui->stackedWidget->insertWidget(index+1,(QWidget*)page);

    ui->listView->insert_device(index,addr);

    ui->stackedWidget->setCurrentIndex(index+1);

    if(needstart){
        page->Start();
    }
}


void MainForm::remove_device(int page_id) {

    qInfo()<<"remove id:"<<page_id;
    if(page_id <= -1)return;

    // pagelist是从0开时操作的，其0对应stackedWidget的1，因为stackedWidget的0是主页面
    bmuDebug* page = (bmuDebug*)ui->stackedWidget->widget(page_id + 1);


    if (page) {

            disconnect(page,&bmuDebug::AskMCUID,this,&MainForm::GetMCUID);
            disconnect(page,&bmuDebug::AskClearAddrMap,this,&MainForm::ClearAddrMap);
            bmuMap.remove(bmuMap.keys()[page_id]);

            ui->stackedWidget->removeWidget(page);
            //page->deleteLater();
            delete page;
    }
    else
    {
        qInfo()<< "page not found" << page_id;
    }

    QString idRemain;
    foreach(bmuDebug* page ,ui->stackedWidget->findChildren<bmuDebug*>())
    {
        idRemain += QString::number(ui->stackedWidget->indexOf(page)) + ",";
    }

    qInfo() << "ui->stackedWidget remain widgets:" << idRemain;
}

void MainForm::on_cbProtoVer_currentIndexChanged(int index)
{
    qDebug()<<"index:"<<index;
    QSettings("config.ini", QSettings::IniFormat).setValue("bmu/protover", index);
    can_proto_ver = index;
    uiChange();
    foreach (auto var, bmuMap) {
        var->ChangeUI(index);
    }

}

void MainForm::GetMCUID(int id, uint16_t &mcu_id)
{
    if(app_auto_dic_wm.contains(id))
    {
        mcu_id = app_auto_dic_wm[id]->u16_MCU_ID;
    }
    else
    {
        mcu_id = 0;
    }
}

void MainForm::ClearAddrMap()
{
    for (int i = 0; i < MainForm::addrDic.size(); ++i)
    {
        delete MainForm::addrDic[i];
    }
    MainForm::addrDic.clear();
}


void MainForm::on_cb_ListenOnly_stateChanged(int arg1)
{
    foreach (bmuDebug* tempVar, bmuMap)
    {
        if(arg1 && tempVar != nullptr)
        {
            tempVar->setPoll(false);
        }
        else
        {
            tempVar->setPoll(true);
        }
    }

}

