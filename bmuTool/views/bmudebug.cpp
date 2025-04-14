#include "bmudebug.h"
#include <QDebug>
#include <QMenu>
#include <QMetaType>
#include <QSettings>
#include "can_protocol.h"
#include "frmaddrbox.h"
#include "myhelper.h"
#include "qglobal.h"
#include "ui_bmudebug.h"
#include "views/balviewblock.h"
#include "views/mainform.h"

#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif

#ifndef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif

#define GET_BIT(x, b) (((x) & ((uint64_t)0x01 << (b))) > 0)

#define red_Style   "min-width: 16px; min-height: 16px;max-width:16px; max-height: 16px;border-radius: 8px;  border:none;background:red"
#define green_Style "min-width: 16px; min-height: 16px;max-width:16px; max-height: 16px;border-radius: 8px;  border:none;background:green"

static uint32_t gen_id(uint32_t proto_no = 0x60, uint8_t saddr = 0xF0, uint8_t daddr = 0, uint8_t err_type = 0x0, bool cnt = 0x0, bool ptp = 0x1) {
    daddr = ptp == 0 ? 0xFF : daddr;
    return (((proto_no & 0xFF) << 21) | ((err_type & 0x07) << 18) | ((ptp & 0x01) << 17) | ((cnt & 0x01) << 16) | ((saddr & 0xFF) << 8) | (daddr & 0xFF));
}
static uint32_t gen_request(uint8_t daddr = 0, bool ptp = 0x1) {
    daddr = ptp == 0 ? 0xFF : daddr;
    return (((0x60 & 0xFF) << 21) | ((ptp & 0x01) << 17) | ((0xF0 & 0xFF) << 8) | (daddr & 0xFF));
}
static uint32_t pu8ToU32(uint8_t* u8data) {
    uint32_t v = 0;
    if (!u8data) return 0;
    int i = 0;
    do {
        v = v << 8 | u8data[i++];
    } while (i < sizeof(v));
    return v;
}
static uint64_t pu8ToU64(uint8_t* u8data) {
    uint64_t v = 0;
    if (!u8data) return 0;
    int i = 0;
    do {
        v = v << 8 | u8data[i++];
    } while (i < sizeof(v));
    return v;
}
static int16_t pu8ToI16(uint8_t* u8data) {
    int16_t v = 0;
    if (!u8data) return 0;
    v = (int16_t)((uint16_t)u8data[1] | (uint16_t)u8data[0] << 8);
    return v;
}
static uint16_t pu8ToU16(uint8_t* u8data) {
    uint16_t v = 0;
    if (!u8data) return 0;
    v = ((uint16_t)u8data[1] | (uint16_t)u8data[0] << 8);
    return v;
}

bmuDebug::bmuDebug(QWidget* parent) : QWidget(parent), ui(new Ui::bmuDebug) {

    //ui->pb_watchlog->hide();
    //ui->gCommand->hide();
    ui->setupUi(this);

    ui->drawVolwidget->setLabel(tr("单体电压："));
    ui->tableView->setContextMenuPolicy(Qt::CustomContextMenu);
    qRegisterMetaType<can_message_t>("can_message_t");
    //    ui->verticalLayout->setSizeConstraint(QLayout::SetFixedSize);
    //    ui->verticalLayout->setSizeConstraint(QLayout::SetDefaultConstraint);
    // 填充选择数据
    //    QString adapterName = QSettings().value("main/CanAdapter").toString();

    // 加载保存的数据
    PTPFlag = QSettings("config.ini", QSettings::IniFormat).value("bmu/ptpflag","1").toBool();
    ui->cb_BroadEnable->setCheckState((PTPFlag)?(Qt::Unchecked):(Qt::Checked));

    connect(ui->cb_BroadEnable,&QCheckBox::stateChanged,this,[this](int state){
        PTPFlag = (state == 0)?(true):(false);
        QSettings("config.ini", QSettings::IniFormat).setValue("bmu/ptpflag", PTPFlag);
    });

    //connect(ui->BalStatus,&QLineEdit::)

    for (int i = 0; i < 32; i++) {
        ui->canDstAddr->addItem(QString::number(i), i);
    }

    //    ui->canAdapterComboBox->setCurrentText(adapterName);
    //connect(ui->btnOpenPoll, &QPushButton::clicked, this, &bmuDebug::btn_clicked);
    //connect(ui->btnOpenListen, &QPushButton::clicked, this, &bmuDebug::btn_clicked);
    //ui->btnOpenListen->hide();

    memset(&m_bmu_data, 0, sizeof(m_bmu_data));
    uint16_t val = myHelper::GetAppValue("num_of_cell", 16).toUInt();
    m_bmu_data.NcellU = val;
    val = myHelper::GetAppValue("num_of_temp", 6).toUInt();
    m_bmu_data.NcellT = val;

    m_timer = new QTimer();
    inputBalance = new frmBalanceBox();
    connect(inputBalance, &frmBalanceBox::valueChange, this, [this](QByteArray b) {
        uint16_t value[4] = {0x1200, 0, 0, 0};
        if (b.size() == 6) {
            value[1] = uint8_t(b[0])<<8 | uint8_t(b[1])<<0;
            value[2] = uint8_t(b[2])<<8 | uint8_t(b[3])<<0;
            value[3] = uint8_t(b[4])<<8 | uint8_t(b[5])<<0;
        }
        doCommand(value, 0);
    });

    inputBalance_M = new frmBalanceBox_M();
    connect(inputBalance_M, &frmBalanceBox_M::valueChange, this, [this](QByteArray b) {

        uint8_t value[8] = {0, 0, 0, 0, 0, 0, 0, 0};
        uint8_t mode = b[0];

        if (b.size() > 0){
            memcpy(value, b.data(), sizeof(value));
        }

        switch (mode){
            case 0x00:// 停止均衡
                doCommandV2_0(value,0,0xD3);
                break;
            case 0x55:// 强制均衡(并充板卡暂时没有强制均衡)
                break;
            case 0x88:// 手动均衡
                doCommandV2_0(value,1,0xD3);
                break;
            case 0xAA:// 自动均衡(该命令支持广播和点对点)
                doCommandV2_0(value,PTPFlag,0xD3);
                break;
            default:
                break;
        }
    });

    inputBalance_W = new frmBalanceBox_W();
    connect(inputBalance_W, &frmBalanceBox_W::valueChange, this, [this](QByteArray b) {

        uint8_t value[8] = {0, 0, 0, 0, 0, 0, 0, 0};
        uint8_t mode = b[0];

        if (b.size() > 0){
            memcpy(value, b.data(), sizeof(value));
        }

        switch (mode){
            case 0x00:// 停止均衡
                doCommandV2_0(value,0,0xD2);
                break;
            case 0x55:// 强制均衡(液冷板卡暂时没有强制均衡)
                break;
            case 0x88:// 手动均衡
                doCommandV2_0(value,1,0xD2);
                break;
            case 0xAA:// 自动均衡(该命令支持广播和点对点)
                doCommandV2_0(value,0,0xD2);
                break;
            default:
                break;
        }
    });

    inputBalance_WP = new frmBalanceBox_WP();
    connect(inputBalance_WP, &frmBalanceBox_WP::valueChange, this, [this](QByteArray b, uint8_t mode) {

        uint8_t value[8] = {0, 0, 0, 0, 0, 0, 0, 0};

        if (b.size() > 0){
            memcpy(value, b.data(), sizeof(value));
        }
        switch (mode){
            case 0xE1:// 停止均衡
                doCommandV2_0(value,0,mode);
                break;
            case 0xE2:// 模组外均衡
                doCommandV2_0(value,1,mode);
                break;
            case 0xE3:// 模组内均衡
            case 0xE4:// 模组内均衡
            case 0xE5:// 模组内均衡
            case 0xE6:// 模组内均衡
                doCommandV2_0(value,1,mode);
                break;

            default:
                break;
        }
    });

    connect(&localIDSetForm, &LocalIDSetForm::valueChange, this, [this](QByteArray b) {
        //qDebug() << inputBalance->getMode() << b.toHex();
        uint16_t value[4] = {0x2206, 0, 0, 0};
        if (b.size() > 0) {
            memcpy(value, b.data(), sizeof(value));
        }
        doCommand(value, 0);
    });

    m_timer->setInterval(100);
    connect(m_timer, &QTimer::timeout, this, &bmuDebug::timerUpdate);
    m_timer->start();

//    ui->BalStatus->setContextMenuPolicy(Qt::CustomContextMenu);
//    connect(ui->BalStatus, static_cast<void (QLineEdit::*)(const QPoint& pos)>(&QDoubleSpinBox::customContextMenuRequested), this,
//            [=](const QPoint& pos){
//            qDebug()<<"sadswe";
//            ui->BalStatus->setToolTip("asdsad");
//    });
    //connect(ui->BalStatus, SIGNAL(cursorPositionChanged(int, int)), this, SLOT(slot_tooltip(int,int)));

    ui->canDstAddr->setCurrentText(QSettings("config.ini", QSettings::IniFormat).value("bmu/dstaddr", "1").toString());

    currentBMUID = ui->canDstAddr->currentData().toInt();
    connect(ui->canDstAddr, &QComboBox::currentTextChanged, this,
            [this](const QString& text) {
                        QSettings("config.ini", QSettings::IniFormat).setValue("bmu/dstaddr", text);
                        currentBMUID = ui->canDstAddr->currentData().toInt();
    });

    fanStatus.status = 0x00;
    fanStatus.pwmValue = 0x00;

    void (QComboBox::*indexChange)(int) = &QComboBox::currentIndexChanged;
    connect(ui->cbProtoVer, indexChange, this, [this](int index) {              
        Q_UNUSED(index)
        uiChange();
    });

//    connect(ui->cbProtoVer, SIGNAL(currentIndexChanged(int)), this, SLOT([this](int index) {
//        QSettings("config.ini", QSettings::IniFormat).setValue("bmu/protover", index);
//        uiChange();
//    }));

    ui->cbProtoVer->setCurrentIndex(QSettings("config.ini", QSettings::IniFormat).value("bmu/protover", "0").toInt());
    uiChange();
    QList<QPushButton*> btnList = ui->gCommand->findChildren<QPushButton*>();

    #if ENABLE_DEBUG_CMD
    btnList.append(ui->pb_ModuleA_CH_EN);
    btnList.append(ui->pb_ModuleB_CH_EN);
    btnList.append(ui->pb_ModuleC_CH_EN);
    btnList.append(ui->pb_ModuleD_CH_EN);
    btnList.append(ui->pb_ADDR_OUT);
    btnList.append(ui->pb_12V_HV);
    btnList.append(ui->pb_5V_CAN);

    #endif


    foreach (QPushButton* btn, btnList) {
        connect(btn, &QPushButton::released, this, &bmuDebug::pushButton_clicked);
    }
    connect(ui->resetCal, &QPushButton::released, this, &bmuDebug::pushButton_clicked);

    ui->resetPar->setContextMenuPolicy(Qt::CustomContextMenu);
    QMenu* resetParMenu = new QMenu(this);
    resetParMenu->addAction(tr("重置配置参数"), this, &bmuDebug::menuClicked);
    resetParMenu->actions().constLast()->setObjectName("resetCfgPar");
    resetParMenu->addAction(tr("重置均衡参数"), this, &bmuDebug::menuClicked);
    resetParMenu->actions().constLast()->setObjectName("resetBalPar");
    resetParMenu->addAction(tr("重置校准参数"), this, &bmuDebug::menuClicked);
    resetParMenu->actions().constLast()->setObjectName("resetAdjPar");
    resetParMenu->addAction(tr("重置运行参数"), this, &bmuDebug::menuClicked);
    resetParMenu->actions().constLast()->setObjectName("resetRunPar");
    ui->resetPar->setMenu(resetParMenu);

    // BMU 2_0 均衡模式
    ui->setBalanceMode->setContextMenuPolicy(Qt::CustomContextMenu);
    QMenu* balanceModeMenu = new QMenu(this);
    balanceModeMenu->addAction(tr("自动均衡"), this, &bmuDebug::menuClicked);
    balanceModeMenu->actions().constLast()->setObjectName("BalanceAuto");
    balanceModeMenu->addAction(tr("关闭均衡"), this, &bmuDebug::menuClicked);
    balanceModeMenu->actions().constLast()->setObjectName("BalanceStop");
    balanceModeMenu->addAction(tr("强制均衡"), this, &bmuDebug::menuClicked);
    balanceModeMenu->actions().constLast()->setObjectName("BalanceForce");
    ui->setBalanceMode->setMenu(balanceModeMenu);
    // 风扇控制
    ui->fanControl->setContextMenuPolicy(Qt::CustomContextMenu);
    QMenu* Menu = new QMenu(this);
    Menu->addAction(tr("开启风扇"), this, &bmuDebug::menuClicked);
    Menu->actions().constLast()->setObjectName("fan_on");
    Menu->addAction(tr("关闭风扇"), this, &bmuDebug::menuClicked);
    Menu->actions().constLast()->setObjectName("fan_off");
    Menu->addAction(tr("不动作"), this, &bmuDebug::menuClicked);
    Menu->actions().constLast()->setObjectName("fan_noAction");
    ui->fanControl->setMenu(Menu);

    // 单片机休眠唤醒重启控制
    ui->sleep->setContextMenuPolicy(Qt::CustomContextMenu);
    QMenu* mcuCtrlMenu = new QMenu(this);
    mcuCtrlMenu->addAction(tr("休眠"), this, &bmuDebug::menuClicked);
    mcuCtrlMenu->actions().constLast()->setObjectName("sleep");
    mcuCtrlMenu->addAction(tr("唤醒"), this, &bmuDebug::menuClicked);
    mcuCtrlMenu->actions().constLast()->setObjectName("wakeUp");
    mcuCtrlMenu->addAction(tr("重启"), this, &bmuDebug::menuClicked);
    mcuCtrlMenu->actions().constLast()->setObjectName("reboot");
    ui->sleep->setMenu(mcuCtrlMenu);

    // 拨码地址操作
    ui->pb_bomaCtrl->setContextMenuPolicy(Qt::CustomContextMenu);
    QMenu* bomaCtrlMenu = new QMenu(this);
    bomaCtrlMenu->addAction(tr("锁定"), this, &bmuDebug::menuClicked);
    bomaCtrlMenu->actions().constLast()->setObjectName("boma_locok");
    bomaCtrlMenu->addAction(tr("解锁"), this, &bmuDebug::menuClicked);
    bomaCtrlMenu->actions().constLast()->setObjectName("boma_unlocok");
    ui->pb_bomaCtrl->setMenu(bomaCtrlMenu);

    // 校准操作
    ui->pb_Adjusting->setContextMenuPolicy(Qt::CustomContextMenu);
    QMenu* AdjlMenu = new QMenu(this);
    AdjlMenu->addAction(tr("单体电压"), this, &bmuDebug::menuClicked);
    AdjlMenu->actions().constLast()->setObjectName("adj_Ucell");
    AdjlMenu->addAction(tr("电池包温度"), this, &bmuDebug::menuClicked);
    AdjlMenu->actions().constLast()->setObjectName("adj_PackTemp");
    AdjlMenu->addAction(tr("原边母线均衡电压"), this, &bmuDebug::menuClicked);
    AdjlMenu->actions().constLast()->setObjectName("adj_24V_Volt");
    AdjlMenu->addAction(tr("原边母线均衡电流"), this, &bmuDebug::menuClicked);
    AdjlMenu->actions().constLast()->setObjectName("adj_24V_I");

    QMenu* IAdj_24V_Menu = new QMenu(this);
    IAdj_24V_Menu->addAction(tr("零点"), this, &bmuDebug::menuClicked);
    IAdj_24V_Menu->actions().constLast()->setObjectName("adj_24V_IZero");
    IAdj_24V_Menu->addAction(tr("正向"), this, &bmuDebug::menuClicked);
    IAdj_24V_Menu->actions().constLast()->setObjectName("adj_24V_IPlus");
    IAdj_24V_Menu->addAction(tr("负向"), this, &bmuDebug::menuClicked);
    IAdj_24V_Menu->actions().constLast()->setObjectName("adj_24V_IMinus");
    AdjlMenu->actions().constLast()->setMenu(IAdj_24V_Menu);

    AdjlMenu->addAction(tr("DC/DC电池电压"), this, &bmuDebug::menuClicked);
    AdjlMenu->actions().constLast()->setObjectName("adj_DC_DC_Volt");
    AdjlMenu->addAction(tr("DC/DC电池电流"), this, &bmuDebug::menuClicked);
    AdjlMenu->actions().constLast()->setObjectName("adj_DC_DC_I");
    ui->pb_Adjusting->setMenu(AdjlMenu);

    // 读写条码
    ui->pb_WRBarCode->setContextMenuPolicy(Qt::CustomContextMenu);
    QMenu* BarCodeMenu = new QMenu(this);
    BarCodeMenu->addAction(tr("读条码"), this, &bmuDebug::menuClicked);
    BarCodeMenu->actions().constLast()->setObjectName("read_BarCode");
    BarCodeMenu->addAction(tr("写条码"), this, &bmuDebug::menuClicked);
    BarCodeMenu->actions().constLast()->setObjectName("write_BarCode");
    ui->pb_WRBarCode->setMenu(BarCodeMenu);

    //
    ui->gCommand->setDisabled(false);


    //
    bmuModel = new SingleBmuModel(ui->tableView);
    ui->tableView->setModel(bmuModel);
    ui->tableView->verticalHeader()->hide();
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableView->setAlternatingRowColors(true);

    balViewBlockList = new QList<BalViewBlock*>();
    // 标题勾选-全选
    //    QCheckBox* checkBox = new QCheckBox();
    //    QWidget* headerWidget = new QWidget();
    //    QHBoxLayout* layout = new QHBoxLayout(headerWidget);
    //    layout->addWidget(checkBox);
    //    layout->setAlignment(Qt::AlignCenter);
    //    layout->setContentsMargins(0, 0, 0, 0);
    //    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    //    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    //    ui->tableView->horizontalHeader()->setSectionsClickable(true);
    //    ui->tableView->horizontalHeader()->setSectionWidget(0, headerWidget);
    //    connect(ui->tableView, &QTableView::clicked, this, [this](const QModelIndex& index) {
    //        if (index.column() == 0 && (index.row() < this->bmuModel->rowCount())) {
    //            uint state = this->bmuModel->data(index, Qt::CheckStateRole).toUInt();
    //            qDebug() << index.row() << index.column() << "old" << state;
    //            state = (state == Qt::Checked ? Qt::Unchecked : Qt::Checked);
    //            this->bmuModel->setData(index, state, Qt::CheckStateRole);
    //            qDebug() << index.row() << index.column() << "new" << state;
    //        }
    //    });

    debugRWWidget = new DebugRW();
    connect(debugRWWidget, &DebugRW::cmdSend, this, [this](QByteArray b, uint8_t msgType) {

        uint8_t value[8] = {0, 0, 0, 0, 0, 0, 0, 0};

        if (b.size() > 0){
            memcpy(value, b.data(), sizeof(value));
        }

        doCommandV2_0(value,1,msgType);
    });

    resoveForm = new ResoveForm();
    connect(this, &bmuDebug::errStatusTipsChanged, this->resoveForm, &ResoveForm::refreashValue);
    connect(this, &bmuDebug::balAlertInforTipsChanged, this->resoveForm, &ResoveForm::refreashValue);
    connect(this, &bmuDebug::balStatusTipsChanged, this->resoveForm, &ResoveForm::refreashValue);
    connect(this, &bmuDebug::balAlertModInforTipsChanged, this->resoveForm, &ResoveForm::refreashValue);
}

bmuDebug::~bmuDebug() {  
    qDebug()<<"bmudebug is delete";
    m_can = NULL;
    m_thread = NULL;

    if (m_timer) m_timer->stop();

    delete bmuModel;
    delete inputBalance;
//    delete inputBalance_WM;
    delete inputBalance_WP;
    delete inputBalance_W;
    delete inputBalance_M;
    delete extremunmform;

    delete debugRWWidget;
    delete resoveForm;


    delete m_timer;


    delete ui;
}

bool bmuDebug::ReciveCANData(int addr,can_message_t &msg,bool isPasMes)
{
    bool result = false;
    if( addr == currentBMUID){
        m_rx_count++;
        BmuInfor.RxCnt = 0;
        if(isPasMes){
            if(BMUPRO_IS_V2())
            {
                parseData_v2_0(msg);
            }
            else
            {
                parseData(msg);
            }
        }
        result = true;
    }else{      
        result = false;
    }
    return result;
}

void bmuDebug::ChangeUI(int index)
{
    ui->cbProtoVer->setCurrentIndex(index);
}
void bmuDebug::btn_clicked() {
    QPushButton* btn = (QPushButton*)sender();
    qDebug() << btn->objectName();

    if (btn->objectName() == "btnOpenPoll") {
//        if (btn->text() == tr("打开")) {
//            if(CANOpenIsoK == TRUE){

//                ui->gCommand->setDisabled(false);
//                btn->setText(tr("关闭"));
//            }
//            else{
//                ui->gCommand->setDisabled(true);
//            }
//        }else{

//            btn->setText(tr("打开"));
//        }
    } else if (btn->objectName() == "btnOpenListen") {
        // 此按钮功能在主界面实现
    } else if (btn->objectName() == "btnClose") {
//        m_can->Uninitialize();
//        m_thread->stopImmediately();
//        ui->status->setStyleSheet("color:black");
//        ui->status->setText(tr("连接关闭"));
    }
}
void bmuDebug::deal_msg(const QString& msg) {
    if (msg == "get_addr") {
        auto dlg = new frmAddrBox();
        connect(
            dlg, &frmAddrBox::set_addr, this,
            [this](QString uid, int old_addr, int new_addr) {
                qDebug() << "send:" << uid << old_addr << ",new: " << new_addr;
                can_message_t msg;
                msg.id = 0x18D0F100 | (old_addr & 0xFF);
                msg.dlc = 8;
                msg.RTR = 0;
                msg.IDE = 1;
                memset(msg.data, 0, msg.dlc);
                QByteArray b = QByteArray::fromHex(uid.toUtf8());
                b.resize(4);
                b[0]= (byte)(0xB7);
                b[1]= b[2];
                b[2]= b[3];
                b[3] = new_addr & 0xFF;
                b.append(char(0x0));
                b.append(char(0x0));
                b.append(char(0x0));
                b.append(char(0x0));
                memcpy(msg.data, b.data(), 8);
                WriteCANMes(msg);
            },
            Qt::UniqueConnection);
        connect(
            dlg, &frmAddrBox::get_addr, this,
            [this]() {
                can_message_t msg;
                msg.id = 0x18FEF1FF;
                msg.dlc = 8;
                msg.RTR = 0;
                msg.IDE = 1;
                memset(msg.data, 0, msg.dlc);
                msg.data[0] = 0xC1;
                WriteCANMes(msg);
            },
            Qt::UniqueConnection);
        connect(m_thread, &CanReadThread::receive_data, dlg, [dlg](can_message_t msg) {
            uint8_t addr = (msg.id >> 8) & 0xFF;
            uint8_t pf = (msg.id >> 16) & 0xFF;
            uint32_t uid = pu8ToU32(&msg.data[4]);
            if ((pf == 0xD0 || pf == 0xFE) && (uid != 0)) {
                if (dlg) dlg->setList(uid, addr);
            }

        });
        dlg->exec();
        disconnect(dlg);
        dlg = nullptr;
        //        dlg->deleteLater();
    }
}

void bmuDebug::sendData()
{
    QMap<int,double> map;
    if (BMUPRO_IS_V2()) {
        WM_BMU_DATA_T* pBmuData = &m_bmu_data_WM;
        for (int i = 0; i < pBmuData->u8_NcellU; i++) {
            map.insert(i+1,pBmuData->d_Ucell[i]);
        }
    }
    extremunmform->showData(map);
}


// 根据版本修改界面
void bmuDebug::uiChange() {
    can_proto_ver = ui->cbProtoVer->currentIndex();
    stateCacheClear();
    ui->sn->setText("");
    ui->tabWidget->setTabVisible(1,false);
    ui->tabWidget->setTabVisible(2,false);
    ui->tabWidget->setTabVisible(3,false);

    uiExFlagTPole = false;//扩展极柱温度，仅在接收到后才展示
    uiExFlagTPCB  = false;//主动均衡的pcb温度，仅在接收到后才显示
    uiExFlagFanFB = false;//风机反馈信息，仅在接收到后才显示

    if (BMUPRO(PRO_AP_MOS_16)) {
        ui->tabWidget->setTabVisible(3,TRUE);

        ui->gInfo->setTitle(tr("均衡信息"));
        ui->ld_BalanceBusState->hide();
        ui->tw_BalOverView->hide();
        ui->tw_WPBalOverView->hide();
        ui->Tpole_1->setPrefix(tr("正极柱温度: "));
        ui->Tpole_2->setPrefix(tr("负极柱温度: "));
        ui->Tpole_3->hide();
        ui->Tpole_4->hide();
        ui->Trise->show();
        ui->ld_FanFB1->hide();
        ui->ld_FanFB2->hide();
        ui->cb_currView->hide();
        QList<QWidget*> allList;
        allList.append(ui->gCommand->findChildren<QWidget*>());
        allList.append(ui->gInfo->findChildren<QWidget*>());

        QList<QWidget*> hideList;
        hideList << ui->setBalanceMode<< ui->dSetBanlanceU << ui->dSetBanlanceUdiff
                 << ui->dSetBanlanceT << ui->setBalance << ui->setAddr<<ui->PCBBalT1<<ui->PCBBalT2
                 << ui->pb_StartPBalance_merge << ui->pb_StartPBalance_water << ui->pb_Extremum
                 << ui->pb_StartPBalance_waterPlus;
        foreach (QWidget* w, allList) {
            if (hideList.contains(w))
                w->hide();
            else {
                w->show();
            }
        }       

        ui->errStatus->setStyleSheet("QLabel { color : red; }");

    } else if (BMUPRO(PRO_A_MOS_52)) {
        #if ENABLE_DEBUG_CMD
        ui->tabWidget->setTabVisible(1,TRUE);
        ui->tabWidget->setTabVisible(2,TRUE);
        ui->tabWidget->setTabVisible(3,TRUE);
        #endif

        //ui->gInfo->setTitle(tr("其他信息"));
        //ui->info->setText("");
        ui->ld_BalanceBusState->show();
        ui->tw_BalOverView->show();
        ui->tw_BalOverView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        ui->tw_BalOverView->setAlternatingRowColors(true);
        ui->tw_WPBalOverView->hide();
        ui->Tpole_1->setPrefix(tr("A极柱温度: "));
        ui->Tpole_2->setPrefix(tr("B极柱温度: "));
        ui->Tpole_3->setPrefix(tr("C极柱温度: "));
        ui->Tpole_4->setPrefix(tr("D极柱温度: "));
        ui->Trise->show();
        ui->ld_FanFB1->hide();
        ui->ld_FanFB2->hide();
        ui->cb_currView->hide();
        QList<QWidget*> allList;
        allList.append(ui->gCommand->findChildren<QWidget*>());
        allList.append(ui->gInfo->findChildren<QWidget*>());

        QList<QWidget*> hideList;
        hideList << ui->setNTcell << ui->pb_localIDSet << ui->setBalanceMode << ui->setBalance<<ui->PCBBalT1<<ui->PCBBalT2
                 << ui->dSetBanlanceU << ui->dSetBanlanceUdiff << ui->dSetBanlanceT << ui->pb_StartPBalance<<ui->fanControl
                 << ui->pb_bomaCtrl<<ui->pb_StartPBalance_merge << ui->pb_StartPBalance_waterPlus;
        foreach (QWidget* w, allList) {
            if (hideList.contains(w))
                w->hide();
            else {
                w->show();
            }
        }
    }else if (BMUPRO(PRO_A_PAR_16)) {
        ui->tabWidget->setTabVisible(3,TRUE);
        //ui->gInfo->setTitle(tr("其他信息"));
        //ui->info->setText("");
        ui->ld_BalanceBusState->show();
        ui->tw_BalOverView->hide();
        ui->tw_WPBalOverView->hide();
        ui->Tpole_1->setPrefix(tr("正极柱温度: "));
        ui->Tpole_2->setPrefix(tr("负极柱温度: "));
        ui->Tpole_3->hide();
        ui->Tpole_4->hide();
        ui->Trise->show();
        ui->ld_FanFB1->hide();
        ui->ld_FanFB2->hide();
        ui->cb_currView->hide();
        QList<QWidget*> allList;
        allList.append(ui->gCommand->findChildren<QWidget*>());
        allList.append(ui->gInfo->findChildren<QWidget*>());

        QList<QWidget*> hideList;
        hideList << ui->setNTcell << ui->setNUcell << ui->pb_localIDSet << ui->setBalanceMode << ui->setBalance
                 << ui->dSetBanlanceU << ui->dSetBanlanceUdiff << ui->dSetBanlanceT << ui->pb_StartPBalance
                 << ui->pb_StartPBalance_water << ui->pb_StartPBalance_waterPlus<<ui->PCBBalT1<<ui->PCBBalT2;
        foreach (QWidget* w, allList) {
            if (hideList.contains(w))
                w->hide();
            else {
                w->show();
            }
        }
    }else if (BMUPRO(PRO_A_PAR_64)) {
        ui->tabWidget->setTabVisible(3,TRUE);

        ui->tw_WPBalOverView->show();
        ui->tw_BalOverView->hide();

        ui->tw_WPBalOverView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

        ui->tw_WPBalOverView->setAlternatingRowColors(true);

        ui->Tpole_1->setPrefix(tr("最高极柱温度: "));
        ui->Tpole_2->setPrefix(tr("最低极柱温度: "));
        ui->Trise->hide();
        ui->Tpole_3->hide();
        ui->Tpole_4->hide();
        ui->ld_BalanceBusState->hide();
        ui->ld_FanFB1->hide();
        ui->ld_FanFB2->hide();
        ui->cb_currView->show();
        QList<QWidget*> allList;
        allList.append(ui->gCommand->findChildren<QWidget*>());
        allList.append(ui->gInfo->findChildren<QWidget*>());

        QList<QWidget*> hideList;
        hideList << ui->setNTcell << ui->pb_localIDSet << ui->setBalanceMode << ui->setBalance
                 << ui->dSetBanlanceU << ui->dSetBanlanceUdiff << ui->dSetBanlanceT << ui->pb_StartPBalance<<ui->fanControl
                 << ui->pb_bomaCtrl << ui->pb_StartPBalance_merge << ui->BalIa << ui->PCBBalT1 << ui->PCBBalT2
                 << ui->pb_StartPBalance_water;
        foreach (QWidget* w, allList) {
            if (hideList.contains(w))
                w->hide();
            else {
                w->show();
            }
        }
    }
    else if(BMUPRO(PRO_A_MOS_64))
    {
        #if ENABLE_DEBUG_CMD
        ui->tabWidget->setTabVisible(1,TRUE);
        ui->tabWidget->setTabVisible(2,TRUE);
        ui->tabWidget->setTabVisible(3,TRUE);
        #endif

        //ui->gInfo->setTitle(tr("其他信息"));
        //ui->info->setText("");
        ui->ld_BalanceBusState->show();
        ui->tw_BalOverView->show();
        ui->tw_BalOverView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        ui->tw_BalOverView->setAlternatingRowColors(true);
        ui->tw_WPBalOverView->hide();
        ui->Tpole_1->setPrefix(tr("最高极柱温度: "));
        ui->Tpole_2->setPrefix(tr("最低极柱温度: "));
        ui->Trise->hide();
        ui->Tpole_3->hide();
        ui->Tpole_4->hide();
        ui->ld_FanFB1->hide();
        ui->ld_FanFB2->hide();
        ui->cb_currView->hide();
        QList<QWidget*> allList;
        allList.append(ui->gCommand->findChildren<QWidget*>());
        allList.append(ui->gInfo->findChildren<QWidget*>());

        QList<QWidget*> hideList;
        hideList << ui->setNTcell << ui->pb_localIDSet << ui->setBalanceMode << ui->setBalance<<ui->PCBBalT1<<ui->PCBBalT2
                 << ui->dSetBanlanceU << ui->dSetBanlanceUdiff << ui->dSetBanlanceT << ui->pb_StartPBalance<<ui->fanControl
                 << ui->pb_bomaCtrl<<ui->pb_StartPBalance_merge << ui->pb_StartPBalance_waterPlus;
        foreach (QWidget* w, allList) {
            if (hideList.contains(w))
                w->hide();
            else {
                w->show();
            }
        }
    }
}

bool bmuDebug::WriteCANMes(can_message_t &msg)
{
    if (m_can->Write(msg) == STATUS_OK) {
        m_tx_count++;
        return true;
    } else {
        return false;
    }
}
void bmuDebug::timerUpdate() {
    uiUpdate();
}
void bmuDebug::doCommand(uint16_t value[4], int ptp) {
    can_message_t msg;
    msg.id = gen_request(ui->canDstAddr->currentData().toUInt(), ptp);
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);

#if 1
    // 由于CAN协议支持的是浮点型字节顺序
    // 当数据位字节型数据时需要调换字节顺序
    msg.data[0] = value[0] >> 8;
    msg.data[1] = value[0] & 0xFF;

    msg.data[2] = value[1] >> 8;
    msg.data[3] = value[1] & 0xFF;

    msg.data[4] = value[2] >> 8;
    msg.data[5] = value[2] & 0xFF;

    msg.data[6] = value[3] >> 8;
    msg.data[7] = value[3] & 0xFF;
#else
    memcpy(msg.data, value, sizeof(value));
#endif
    m_mutex.lock();
    WriteCANMes(msg);
    m_mutex.unlock();
}

void bmuDebug::doCommandV2_0(uint16_t value[4], uint8_t cmd, int ptp, uint8_t pf) {
    uint8_t bmu_id = ui->canDstAddr->currentData().toUInt();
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
    msg.data[0] = cmd;
#if 1
    // 由于CAN协议支持的是浮点型字节顺序
    // 当数据位字节型数据时需要调换字节顺序
    msg.data[1] = value[0] >> 8;
    msg.data[2] = value[0] & 0xFF;

    msg.data[3] = value[1] >> 8;
    msg.data[4] = value[1] & 0xFF;

    msg.data[5] = value[2] >> 8;
    msg.data[6] = value[2] & 0xFF;

    msg.data[7] = value[3] & 0xFF;
#else
    memcpy(&msg.data[1], value, 7);
#endif
    //    m_mutex.lock();
    WriteCANMes(msg);
    //    m_mutex.unlock();
}

void bmuDebug::doCommandV2_0(uint8_t value[8],int ptp, uint8_t pf)
{
    uint8_t bmu_id = ui->canDstAddr->currentData().toUInt();
    can_message_t msg;
    if (ptp) {
        msg.id = 0x1800F100 | bmu_id | ((uint32_t)pf << 16);
    } else {
        msg.id = 0x1800F1FF | ((uint32_t)pf << 16);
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

    WriteCANMes(msg);
}

void bmuDebug::doCommandV2_0(uint16_t value[4], int ptp, uint8_t pf)
{
    uint8_t bmu_id = ui->canDstAddr->currentData().toUInt();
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

   // 由于CAN协议支持的是浮点型字节顺序
    // 当数据位字节型数据时需要调换字节顺序
    msg.data[0] = value[0] >> 8;
    msg.data[1] = value[0] & 0xFF;

    msg.data[2] = value[1] >> 8;
    msg.data[3] = value[1] & 0xFF;

    msg.data[4] = value[2] >> 8;
    msg.data[5] = value[2] & 0xFF;

    msg.data[6] = value[3] >> 8;
    msg.data[7] = value[3] & 0xFF;

    WriteCANMes(msg);
}

enum BALANCE_MODE {
    BALANCE_STOP = 0x0,
    BALANCE_FORCE = 0x55,
    BALANCE_MANUAL = 0x88,
    BALANCE_AUTO = 0xAA,
};

enum BALANCE_MODE_WP {
    BALANCE_ALL_STOP        = 0x0,
    BALANCE_MODULE_ONLY     = 0x55,
    BALANCE_MULTIPLE        = 0xFF,
    BALANCE_CHANNELS_ONLY   = 0xAA,
};

QString GetBalanceValue(uint8_t mode, int8_t i) {
    double Ib = i;
    Ib *= 0.1;
    switch (mode) {
        case BALANCE_STOP:
            return "STOP";
            break;
        case BALANCE_FORCE:
            if (i == 0) return QString("FORCE");
            return QString("FORCE:%1 A").arg(QString::number(Ib));
            break;
        case BALANCE_AUTO:
            if (i == 0) return QString("AUTO");

            return QString("AUTO:%1 A").arg(QString::number(Ib));
            break;
        case BALANCE_MANUAL:
            if (i == 0) return QString("MANUAL");
            return QString("MANUAL:%1 A").arg(QString::number(Ib));
            break;
        default:
            if (i == 0) return QString("ERR:0x%1").arg(QString::number(mode, 16));
            break;
    }
    return QString("ERR:0x%1,%2").arg(QString::number(mode, 16).arg(Ib));
}

QString GetBalanceValue(uint8_t mode) {
    switch (mode) {
        case BALANCE_ALL_STOP:
            return "STOP";

        case BALANCE_MODULE_ONLY:
            return "MODULE_ONLY";

        case BALANCE_CHANNELS_ONLY:
            return "CHANNELS_ONLY";

        case BALANCE_MULTIPLE:
            return "MULTIPLE";

        default:
            return QString("ERR:0x%1").arg(QString::number(mode, 16));
    }

}

QString GetBalanceStatus(uint16_t status) {
    QStringList statusList;
    if ((((status >> 0) & 0x01) > 0)) statusList << "1";
    if ((((status >> 1) & 0x01) > 0)) statusList << "2";
    if ((((status >> 2) & 0x01) > 0)) statusList << "3";
    if ((((status >> 3) & 0x01) > 0)) statusList << "4";
    if ((((status >> 4) & 0x01) > 0)) statusList << "5";
    if ((((status >> 5) & 0x01) > 0)) statusList << "6";
    if ((((status >> 6) & 0x01) > 0)) statusList << "7";
    if ((((status >> 7) & 0x01) > 0)) statusList << "8";
    if ((((status >> 8) & 0x01) > 0)) statusList << "9";
    if ((((status >> 9) & 0x01) > 0)) statusList << "10";
    if ((((status >> 10) & 0x01) > 0)) statusList << "11";
    if ((((status >> 11) & 0x01) > 0)) statusList << "12";
    if ((((status >> 12) & 0x01) > 0)) statusList << "13";
    if ((((status >> 13) & 0x01) > 0)) statusList << "14";
    if ((((status >> 14) & 0x01) > 0)) statusList << "15";
    if ((((status >> 15) & 0x01) > 0)) statusList << "16";
    //    if (statusList.size() > 0) statusList.insert(0, QString::number(status, 16));
    return statusList.join("|");
}
QString GetBitStatus(uint16_t value, QStringList tips) {
    QStringList statusList;
    QStringList tipList;
    if (tips.count() == 0) {
        tipList = QStringList({"1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16"});
    } else {
        tipList = tips;
    }
    for (int i = 0; i < tipList.size(); i++) {
        if ((((value >> i) & 0x01) > 0)) statusList << tipList.at(i);
    }
    return statusList.join("|");
}
void bmuDebug::ParseBootVer_WM(WM_BMU_DATA_T* pBmuData)
{

    QString bigpv   = QString::number(pBmuData->u8_BMU_BOOTVer[2], 10).rightJustified(2,'0');
    QString smallpv = QString::number(pBmuData->u8_BMU_BOOTVer[3], 10).rightJustified(2,'0');
    QString bigsv   = QString::number(pBmuData->u8_BMU_BOOTVer[4], 10).rightJustified(2,'0');
    QString smallsv = QString::number(pBmuData->u8_BMU_BOOTVer[5], 10).rightJustified(2,'0');

    union
    {
        uint8_t u8[2];
        uint16_t u16;
    }u16Temp;
    u16Temp.u8[1] = pBmuData->u8_BMU_BOOTVer[6];
    u16Temp.u8[0] = pBmuData->u8_BMU_BOOTVer[7];

    QString hwver = QString::number(u16Temp.u16, 16).rightJustified(4,'0').toUpper();

    statusBarText = tr("BOOT版本号：V") + bigpv + "." + smallpv + "." + bigsv + "." +smallsv;
}

void bmuDebug::ParseBMUVer_WM(WM_BMU_DATA_T* pBmuData)
{
    uint32_t hw = pBmuData->u8_BMUVerInfor[0];
    QChar A = 'A' + hw;
    QString bighv   = QString(A);
    QString smallhv = QString::number(pBmuData->u8_BMUVerInfor[1], 10).rightJustified(2,'0');
    QString bigpv   = QString::number(pBmuData->u8_BMUVerInfor[2], 10).rightJustified(2,'0');
    QString smallpv = QString::number(pBmuData->u8_BMUVerInfor[3], 10).rightJustified(2,'0');
    QString bigsv   = QString::number(pBmuData->u8_BMUVerInfor[4], 10).rightJustified(2,'0');
    QString smallsv = QString::number(pBmuData->u8_BMUVerInfor[5], 10).rightJustified(2,'0');
    QString debugsv = QString::number(pBmuData->u8_BMUVerInfor[6], 10).rightJustified(2,'0');

    union
    {
        uint8_t u8[2];
        uint16_t u16;
    }u16Temp;
    u16Temp.u8[1] = pBmuData->u8_BMUVerInfor[6];
    u16Temp.u8[0] = pBmuData->u8_BMUVerInfor[7];

    QString hwver = QString::number(u16Temp.u16, 16).rightJustified(4,'0').toUpper();
    if(pBmuData->u8_BMUVerInfor[6]<0xA0)
    {
        statusBarText = "HW:" + bighv + smallhv + " SW:V"  + bigpv + "." + smallpv+ "." + bigsv + "." + smallsv + "T" + debugsv;
    }
    else
    {
        statusBarText = "HW:" + bighv + smallhv + " SW:V"  + bigpv + "." + smallpv+ "." + bigsv + "." + smallsv + tr(" 固件版本:") + hwver;
    }

}

void bmuDebug::ParseBarCode_WM(WM_BMU_DATA_T* pBmuData)
{

    QString bighv   = QString::number((pBmuData->u8_BMU_BarCode[0]>>4)&0x0F, 16).toUpper();
    QString smallhv = QString::number( ((pBmuData->u8_BMU_BarCode[0]<<4)&0xF0)|
                                       ((pBmuData->u8_BMU_BarCode[1]>>4)&0x0F) , 10).rightJustified(2,'0');

    QString PCBA_type ="";
    switch (pBmuData->u8_BMU_BarCode[1]&0x0F) {
    case 1:
        PCBA_type = tr("03.01");
        break;
    case 2:
        PCBA_type = tr("03.02");
        break;
    case 3:
        PCBA_type = tr("03.03");
        break;
    default:
        PCBA_type = tr("PCBA_type无效");
        break;
    }
    QString PCBA_num =QString::number(pu8ToU16(&pBmuData->u8_BMU_BarCode[2]) , 10).rightJustified(4,'0');

    uint16_t year = (uint16_t)(pBmuData->u8_BMU_BarCode[4]>>4)&0x000F;
    if(year == 10)
    {
        year = 2019;
    }
    else
    {
        year += 2020;
    }
    uint8_t mon = (uint8_t)(pBmuData->u8_BMU_BarCode[4]&0x000F);
    uint8_t day = pBmuData->u8_BMU_BarCode[5];
    uint16_t serial = pu8ToU16(&pBmuData->u8_BMU_BarCode[6]);


    statusBarText =
            tr("SN:%1%2 PCBA:%3.%4 生产日期:%5.%6.%7 生产流水号:%8")
            .arg(bighv).arg(smallhv)
            .arg(PCBA_type).arg(PCBA_num)
            .arg(QString::number(year).rightJustified(4,'0'))
            .arg(QString::number(mon).rightJustified(2,'0'))
            .arg(QString::number(day).rightJustified(2,'0'))
            .arg(QString::number(serial).rightJustified(5,'0'));
}

QStringList bmuDebug::ConverBitToInfortring_WM(QString *arg, uint64_t data,int startPos, int bit_len,bool isHValid)
{
    QStringList res;
    res.clear();
    for (int i = startPos; i < (startPos+bit_len); ++i) {
        if(((data>>i)&0x01) == isHValid)
        {
            res.append(arg[i-startPos]);
        }
    }
    return res;
}

void bmuDebug::balViewBlockListRefresh(int cellNum)
{
    ui->tw_WPBalOverView->setRowCount(0);
    ui->tw_WPBalOverView->setRowCount(cellNum/4);

    balViewBlockList->clear();

    for(int idx = 0; idx < cellNum; idx++)
    {
        BalViewBlock* pBVB = new BalViewBlock();
        balViewBlockList->append(pBVB);
        // qDebug()<<"new "<<balViewBlockList->count();
        int iRow = idx%(cellNum/4);
        int jCol = idx/(cellNum/4);
        if(ui->tw_WPBalOverView->cellWidget(iRow,jCol) == nullptr)
        {
            // qDebug()<<"+++"<<idx;
            ui->tw_WPBalOverView->setCellWidget(iRow,jCol,pBVB);
        }
        ((BalViewBlock*)ui->tw_WPBalOverView->cellWidget(iRow,jCol))->setId(idx + 1);

    }
}

void bmuDebug::balViewBlockListCurrRefresh(WM_BMU_DATA_T* pBmuData)
{
    if(pBmuData == nullptr)
    {
        return;
    }

    double modVolt[4];
    for(int idx = 0; idx < 4; idx++)
    {
        double tempSum = 0;
        for(int i = 0; i < pBmuData->u8_NcellU/4; i++)
        {
            tempSum += pBmuData->d_Ucell[idx*(pBmuData->u8_NcellU/4) + i];
        }
        modVolt[idx] = tempSum;
    }

    //模块外总电流更新
    for(int i = 0; i < SYS_Modules_WATER; i++)
    {
        double currM = pBmuData->chgModuleInfo[i].curr;
        switch(pBmuData->chgModuleInfo[i].stat)
        {
            case CHG_Module_DSG:
                ui->tw_WPBalOverView->horizontalHeaderItem(i)->setText(tr("%1 %2 [%3]\n%4")
                                                                           .arg(QString(i+'A'))
                                                                           .arg(QString::number(currM,'f',1)+"A")
                                                                           .arg("放电")
                                                                           .arg(QString::number(modVolt[i],'f',3)+"V"));
                break;

            case CHG_Module_CHG:
                ui->tw_WPBalOverView->horizontalHeaderItem(i)->setText(tr("%1 %2 [%3]\n%4")
                                                                           .arg(QString(i+'A'))
                                                                           .arg(QString::number(currM,'f',1)+"A")
                                                                           .arg("充电")
                                                                           .arg(QString::number(modVolt[i],'f',3)+"V"));
                break;

            case CHG_Module_ERR:
                ui->tw_WPBalOverView->horizontalHeaderItem(i)->setText(tr("%1 %2 [%3]\n%4")
                                                                           .arg(QString(i+'A'))
                                                                           .arg(QString::number(currM,'f',1)+"A")
                                                                           .arg("告警")
                                                                           .arg(QString::number(modVolt[i],'f',3)+"V"));
                break;

            case CHG_Module_IDLE:
            default:
                if(ui->cb_currView->isChecked())
                {
                    ui->tw_WPBalOverView->horizontalHeaderItem(i)->setText(tr("%1 %2\n%3")
                                                                               .arg(QString(i+'A'))
                                                                               .arg(QString::number(currM,'f',1)+"A")
                                                                               .arg(QString::number(modVolt[i],'f',3)+"V"));
                }
                else
                {
                    ui->tw_WPBalOverView->horizontalHeaderItem(i)->setText(tr("%1\n%2")
                                                                           .arg(QString(i+'A'))
                                                                           .arg(QString::number(modVolt[i],'f',3)+"V"));
                }
                break;
        }

    }

    //模块内电压电流总览
    if(pBmuData->u8_NcellU == balViewBlockList->count())
    {
        for(int idx = 0; idx < pBmuData->u8_NcellU; idx++)
        {
            balViewBlockList->at(idx)->setVolt(pBmuData->d_Ucell[idx]);
            if(pBmuData->u64_ChlLockStatus >> idx & 0x01)
            {
                balViewBlockList->at(idx)->setStat(BalViewBlock::BAL_ERR);
            }
            else if(pBmuData->u64_BalanceStatus >> idx & 0x01)
            {
                balViewBlockList->at(idx)->setStat(BalViewBlock::BAL_CHG,pBmuData->d_BalanceCur[idx]);
            }
            else
            {
                if(ui->cb_currView->isChecked())
                {
                    balViewBlockList->at(idx)->setStat(BalViewBlock::BAL_DBG, pBmuData->d_BalanceCur[idx]);
                }
                else
                {
                    balViewBlockList->at(idx)->setStat(BalViewBlock::BAL_IDL);
                }
            }
        }
    }
}

void bmuDebug::statResoverUpdate()
{
    if(stateCache!=bmu_status)
    {
        emit this->balStatusTipsChanged(ui->BalStatus->text(), can_proto_ver);
        stateCache = bmu_status;
    }

    if(balerr_status!=balAlCache)
    {
        emit this->balAlertInforTipsChanged(ui->BalAlertInfor->text(), can_proto_ver);
        balAlCache = balerr_status;
    }

    if(err_status!=errStateCache)
    {
        emit this->errStatusTipsChanged(ui->errStatus->text(), can_proto_ver);
        errStateCache = err_status;
    }
}

void bmuDebug::statUpdate(uint16_t statNew, uint16_t balNew, uint16_t errNew)
{

    if(ui->cb_refreashStat->isChecked())
    {
        bmu_status = statNew;
        balerr_status = balNew;
        err_status = errNew;
    }
    else
    {
        bmu_status = statNew;
        balerr_status |= balNew;
        err_status |= errNew;
    }

    if(BMUPRO(PRO_A_PAR_64)||BMUPRO(PRO_A_MOS_64))
    {
        ui->BalStatus->setText(STR_HEADER_BMU_STAT + ":0x" + QString("%1").arg(bmu_status,4,16,QChar('0')).toUpper());
        ui->BalAlertInfor->setText(STR_HEADER_BAL_ERR + ":0x" + QString("%1").arg(balerr_status,4,16,QChar('0')).toUpper());
        ui->errStatus->setText(STR_HEADER_BMU_ERR + ":0x" + QString("%1").arg(err_status,4,16,QChar('0')).toUpper());
    }
    else
    {
        ui->BalStatus->setText(STR_HEADER_BMU_STAT + ":0x" + QString("%1").arg(bmu_status,2,16,QChar('0')).toUpper());
        ui->BalAlertInfor->setText(STR_HEADER_BAL_ERR + ":0x" + QString("%1").arg(balerr_status&0x00FF,2,16,QChar('0')).toUpper());
        ui->errStatus->setText(STR_HEADER_BMU_ERR + ":0x" + QString("%1").arg(err_status,4,16,QChar('0')).toUpper());
    }


    statResoverUpdate();

    if(balNew)
    {
        qInfo()<<STR_HEADER_BAL_ERR + ":0x" + QString("%1").arg((balNew),4,16,QChar('0'));
        ui->BalAlertInfor->setStyleSheet("color:red");
    }
    else
    {
        ui->BalAlertInfor->setStyleSheet("color:black");
    }

    if(errNew)
    {
        qInfo()<< STR_HEADER_BMU_ERR + ":0x"+QString("%1").arg(errNew,4,16,QChar('0'));
        ui->errStatus->setStyleSheet("color:red");
    }
    else
    {
        ui->errStatus->setStyleSheet("color:black");
    }

}

void bmuDebug::expendStatUpdate(uint16_t* balNewMod)
{
    if((!BMUPRO(PRO_A_PAR_64))&&(!BMUPRO(PRO_A_MOS_64)))
    {
        return;
    }

    if(ui->cb_refreashStat->isChecked())
    {
        for(int i = 0; i < 4; i++)
        {
            balerr_status_mod[i] = balNewMod[i];
        }
    }
    else
    {
        for(int i = 0; i < 4; i++)
        {
            balerr_status_mod[i] |= balNewMod[i];
        }
    }

    if(BMUPRO(PRO_A_PAR_64)||BMUPRO(PRO_A_MOS_64))
    {
        ui->BalStatus->setText(STR_HEADER_BMU_STAT + ":0x" + QString("%1").arg(bmu_status,4,16,QChar('0')).toUpper());
        ui->BalAlertInfor->setText(STR_HEADER_BAL_ERR + ":0x" + QString("%1").arg(balerr_status,4,16,QChar('0')).toUpper());
        ui->errStatus->setText(STR_HEADER_BMU_ERR + ":0x" + QString("%1").arg(err_status,4,16,QChar('0')).toUpper());
    }

    for(int i = 0; i < 4; i++)
    {
        QString balErrTemp = STR_HEADER_BAL_MOD_ERR(i) + ":0x" + QString("%1").arg(balerr_status_mod[i],4,16,QChar('0')).toUpper();
        if(balerr_status_mod[i]!=balAlCacheMod[i])
        {
            emit this->balAlertModInforTipsChanged(balErrTemp, can_proto_ver);
        }
    }
}

void bmuDebug::uiExpendUpdateForBMU(BMU_DATA_T* pBmuData)
{
    if(uiExFlagTPole)
    {
        ui->Tpole_1->show();
        ui->Tpole_2->show();
        ui->Tpole_3->show();
        ui->Tpole_4->show();
        ui->Tpole_1->setPrefix(tr("极柱温度1: "));
        ui->Tpole_2->setPrefix(tr("极柱温度2: "));
        ui->Tpole_3->setPrefix(tr("极柱温度3: "));
        ui->Tpole_4->setPrefix(tr("极柱温度4: "));

        ui->Tpole_3->setValue(pBmuData->Tpole[2]);
        ui->Tpole_4->setValue(pBmuData->Tpole[3]);
    }

    if(uiExFlagTPCB)
    {
        ui->PCBBalT1->show();
        ui->PCBBalT2->show();

        ui->PCBBalT1->setText(tr("PCB均衡温度1: %1℃").arg(pBmuData->Tpcb[0]));
        ui->PCBBalT2->setText(tr("PCB均衡温度2: %1℃").arg(pBmuData->Tpcb[1]));
    }

    if(uiExFlagFanFB)
    {
        ui->ld_FanFB1->show();
        ui->ld_FanFB2->show();

        if((pBmuData->u8Fan1Stat & 0xF0) == 0xA0)
        {
            if(pBmuData->u8Fan1Stat == 0xA0)
            {
                ui->ld_FanFB1->setText(tr("风机1-未开启"));
            }
            if(pBmuData->u8Fan1Stat == 0xAA)
            {
                ui->ld_FanFB1->setText(tr("风机1-异常 %1% %2Hz")
                                       .arg(pBmuData->u8Fan1Pwm)
                                       .arg(pBmuData->u8Fan1Frq));
            }
            if(pBmuData->u8Fan1Stat == 0xA5)
            {
                ui->ld_FanFB1->setText(tr("风机1-正常 %1% %2Hz")
                                       .arg(pBmuData->u8Fan1Pwm)
                                       .arg(pBmuData->u8Fan1Frq));
            }
        }

        if((pBmuData->u8Fan2Stat & 0xF0) == 0xA0)
        {
            if(pBmuData->u8Fan2Stat == 0xA0)
            {
                ui->ld_FanFB2->setText(tr("风机2-未开启"));
            }
            if(pBmuData->u8Fan2Stat == 0xAA)
            {
                ui->ld_FanFB2->setText(tr("风机2-异常 %1% %2Hz")
                                       .arg(pBmuData->u8Fan2Pwm)
                                       .arg(pBmuData->u8Fan2Frq));
            }
            if(pBmuData->u8Fan2Stat == 0xA5)
            {
                ui->ld_FanFB2->setText(tr("风机2-正常 %1% %2Hz")
                                       .arg(pBmuData->u8Fan2Pwm)
                                       .arg(pBmuData->u8Fan2Frq));
            }
        }
    }
}

void bmuDebug::uiExpendUpdateForBMU(WM_BMU_DATA_T* pBmuData)
{
    if(uiExFlagTPole)
    {
        ui->Tpole_1->show();
        ui->Tpole_2->show();
        ui->Tpole_3->show();
        ui->Tpole_4->show();
        ui->Tpole_1->setPrefix(tr("极柱温度1: "));
        ui->Tpole_2->setPrefix(tr("极柱温度2: "));
        ui->Tpole_3->setPrefix(tr("极柱温度3: "));
        ui->Tpole_4->setPrefix(tr("极柱温度4: "));

        ui->Tpole_3->setValue(pBmuData->d_Tpole[2]);
        ui->Tpole_4->setValue(pBmuData->d_Tpole[3]);
    }

    if(uiExFlagTPCB)
    {
        ui->PCBBalT1->show();
        ui->PCBBalT2->show();

        ui->PCBBalT1->setText(tr("PCB均衡温度1: %1℃").arg(pBmuData->d_PCBT1));
        ui->PCBBalT2->setText(tr("PCB均衡温度2: %1℃").arg(pBmuData->d_PCBT2));
    }

    if(uiExFlagFanFB)
    {
        ui->ld_FanFB1->show();
        ui->ld_FanFB2->show();
        if((pBmuData->u8Fan1Stat & 0xF0) == 0xA0)
        {
            if(pBmuData->u8Fan1Stat == 0xA0)
            {
                ui->ld_FanFB1->setText(tr("风机1-未开启"));
            }
            if(pBmuData->u8Fan1Stat == 0xAA)
            {
                ui->ld_FanFB1->setText(tr("风机1-异常 %1% %2Hz")
                                       .arg(pBmuData->u8Fan1Pwm)
                                       .arg(pBmuData->u8Fan1Frq));
            }
            if(pBmuData->u8Fan1Stat == 0xA5)
            {
                ui->ld_FanFB1->setText(tr("风机1-正常 %1% %2Hz")
                                       .arg(pBmuData->u8Fan1Pwm)
                                       .arg(pBmuData->u8Fan1Frq));
            }
        }

        if((pBmuData->u8Fan2Stat & 0xF0) == 0xA0)
        {
            if(pBmuData->u8Fan2Stat == 0xA0)
            {
                ui->ld_FanFB2->setText(tr("风机2-未开启"));
            }
            if(pBmuData->u8Fan2Stat == 0xAA)
            {
                ui->ld_FanFB2->setText(tr("风机2-异常 %1% %2Hz")
                                       .arg(pBmuData->u8Fan2Pwm)
                                       .arg(pBmuData->u8Fan2Frq));
            }
            if(pBmuData->u8Fan2Stat == 0xA5)
            {
                ui->ld_FanFB2->setText(tr("风机2-正常 %1% %2Hz")
                                       .arg(pBmuData->u8Fan2Pwm)
                                       .arg(pBmuData->u8Fan2Frq));
            }
        }
    }
}

void bmuDebug::uiUpdate() {   
    ui->statusCount->setText(QString("TX: %1,RX: %2").arg(m_tx_count).arg(m_rx_count));


    if (BMUPRO(PRO_AP_MOS_16)) {

        double Usum    = 0;

        int    UMaxId  = 0;
        double UMax    = 0;
        int    UMinId  = 0;
        double UMin    = 0;

        BMU_DATA_T* pBmuData = &m_bmu_data;

        for (int i = 0; i < pBmuData->NcellU; i++) {
            Usum += pBmuData->Ucell[i];
        }

        ui->UdcSUM->setValue(Usum);
        bmuModel->setBmuData(m_bmu_data);

        ui->drawVolwidget->addData(m_bmu_data.Ucell,m_bmu_data.NcellU);

        ui->Udc->setValue(pBmuData->Udc);
        ui->Tpole_1->setValue(pBmuData->Tpole[0]);
        ui->Tpole_2->setValue(pBmuData->Tpole[1]);

        UMax = pBmuData->Ucell[0];
        UMin = pBmuData->Ucell[0];
        for (int i = 0; i < pBmuData->NcellU; i++) {
            if (pBmuData->Ucell[i] > UMax) {
                UMaxId = i;
                UMax = pBmuData->Ucell[i];
            }
            if (pBmuData->Ucell[i] < UMin) {
                UMinId = i;
                UMin = pBmuData->Ucell[i];
            }
            if (pBmuData->UcellMaxHis < UMax || pBmuData->UcellMaxHis < 0.5f) {
                pBmuData->UcellMaxHis = UMax;
                pBmuData->UcellMaxHisId = UMaxId;
            }
            if (pBmuData->UcellMinHis > UMin || pBmuData->UcellMinHis < 0.5f) {
                pBmuData->UcellMinHis = UMin;
                pBmuData->UcellMinHisId = UMinId;
            }
        }
        ui->UcellMaxHis->setText(tr("历史最高电压(%1): %2V").arg(pBmuData->UcellMaxHisId + 1).arg(pBmuData->UcellMaxHis));
        ui->UcellMinHis->setText(tr("历史最低电压(%1): %2V").arg(pBmuData->UcellMinHisId + 1).arg(pBmuData->UcellMinHis));
        ui->UcellMax->setText(tr("最高电压(%1): %2V").arg(UMaxId + 1).arg(UMax));
        ui->UcellMin->setText(tr("最低电压(%1): %2V").arg(UMinId + 1).arg(UMin));
        ui->Trise->setText(tr("最大温升(%1): %2℃").arg(pBmuData->TriseID).arg(pBmuData->Trise));
        ui->BalSet->setText(GetBalanceValue(pBmuData->BalanceMode, pBmuData->BalanceIset));
        ui->BalU24->setText(tr("均衡电压: %1 V").arg(pBmuData->Balance24));
        ui->BalNchg->setText(tr("充电通道数: %1").arg(pBmuData->BalanceNchg));
        ui->BalNdischg->setText(tr("放电通道数: %1").arg(pBmuData->BalanceNdischg));
        ui->BalIa->setText(tr("均衡电流: %1 A").arg(pBmuData->BalanceIa));
        ui->BalErr->setText(tr("均衡故障/闭锁: ") + GetBalanceStatus(pBmuData->BalanceErr));
        ui->SleepStatus->setText(tr("休眠状态: %1").arg(pBmuData->Sleep == 0xAA55 ? tr("休眠") : tr("运行")));
        ui->FanStatus->setText(
            tr("风机:%1,干接点:%2").arg((pBmuData->Status & 0b1000) > 0 ? tr("开启") : tr("关闭"), (pBmuData->Status & 0b100) > 0 ? tr("开路") : tr("闭合")));

        uint16_t afeFlag = pBmuData->Err&0x0001;
        afeFlag = !afeFlag;

        pBmuData->Err = pBmuData->Err&0xfffe;
        pBmuData->Err = pBmuData->Err | afeFlag;
        statUpdate(pBmuData->Status & 0x00FF,
                   (pBmuData->Status>>8) & 0x00FF,
                   pBmuData->Err);

        uiExpendUpdateForBMU(pBmuData);

        if(statusBarMulChl == ch_BMUVersion)
        {
            QString bighv   = QString::number(pBmuData->BMUVersionInfor[0], 16).toUpper();
            QString smallhv = QString::number(pBmuData->BMUVersionInfor[1], 10).rightJustified(2,'0');
            QString bigpv   = QString::number(pBmuData->BMUVersionInfor[2], 10).rightJustified(2,'0');
            QString smallpv = QString::number(pBmuData->BMUVersionInfor[3], 10).rightJustified(2,'0');
            QString bigsv   = QString::number(pBmuData->BMUVersionInfor[4], 10).rightJustified(2,'0');
            QString smallsv = QString::number(pBmuData->BMUVersionInfor[5], 10).rightJustified(2,'0');

            statusBarText = "HW:" + bighv + smallhv + " SW:V"  + bigpv + "." + smallpv+ "." + bigsv + "." + smallsv;
        }
        else if(statusBarMulChl == ch_BootVersion)
        {
            QString bigpv   = QString::number(pBmuData->BMU_BOOTVersion[0], 10).rightJustified(2,'0');
            QString smallpv = QString::number(pBmuData->BMU_BOOTVersion[1], 10).rightJustified(2,'0');
            QString bigsv   = QString::number(pBmuData->BMU_BOOTVersion[2], 10).rightJustified(2,'0');
            QString smallsv = QString::number(pBmuData->BMU_BOOTVersion[3], 10).rightJustified(2,'0');

            statusBarText = tr("BOOT版本号：V") + bigpv + "." + smallpv + "." + bigsv + "." + smallsv;
        }
        else if(statusBarMulChl == ch_BarCode)
        {
            ParseBarCode(&(pBmuData->BarCode[0]),3);
        }
        else
        {
            statusBarText = "";
        }
        ui->statusBar->setText(statusBarText);

        if(inputBalance != nullptr)
        {
            inputBalance->updateCurrentBalMode(pBmuData->BalanceMode);
        }

    } else if (BMUPRO(PRO_A_PAR_16)) {

        double Usum    = 0;

        int    UMaxId  = 0;
        double UMax    = 0;
        int    UMinId  = 0;
        double UMin    = 0;

        WM_BMU_DATA_T* pBmuData = &m_bmu_data_WM;

        bmuModel->setBmuData(m_bmu_data_WM);

        ui->drawVolwidget->addData(m_bmu_data_WM.d_Ucell,m_bmu_data_WM.u8_NcellU);

        for (int i = 0; i < pBmuData->u8_NcellU; i++) {
            Usum += pBmuData->d_Ucell[i];
        }


        UMax = pBmuData->d_Ucell[0];
        UMin = pBmuData->d_Ucell[0];
        for (int i = 0; i < pBmuData->u8_NcellU; i++) {
            if (pBmuData->d_Ucell[i] > UMax) {
                UMaxId = i;
                UMax = pBmuData->d_Ucell[i];
            }
            if (pBmuData->d_Ucell[i] < UMin) {
                UMinId = i;
                UMin = pBmuData->d_Ucell[i];
            }
            if (pBmuData->d_UcellMaxHis < UMax || pBmuData->d_UcellMaxHis < 0.5f) {
                pBmuData->d_UcellMaxHis = UMax;
                pBmuData->u8_UcellMaxHisId = UMaxId;
            }
            if (pBmuData->d_UcellMinHis > UMin || pBmuData->d_UcellMinHis < 0.5f) {
                pBmuData->d_UcellMinHis = UMin;
                pBmuData->u8_UcellMinHisId = UMinId;
            }
        }
        ui->UcellMaxHis->setText(tr("历史最高电压(%1): %2V").arg(pBmuData->u8_UcellMaxHisId + 1).arg(pBmuData->d_UcellMaxHis));
        ui->UcellMinHis->setText(tr("历史最低电压(%1): %2V").arg(pBmuData->u8_UcellMinHisId + 1).arg(pBmuData->d_UcellMinHis));
        ui->UcellMax->setText(tr("最高电压(%1): %2V").arg(UMaxId + 1).arg(UMax));
        ui->UcellMin->setText(tr("最低电压(%1): %2V").arg(UMinId + 1).arg(UMin));

        ui->Udc->setValue(pBmuData->d_TotalVol);
        ui->UdcSUM->setValue(Usum);
        ui->Tpole_1->setValue(pBmuData->d_Tpole[0]);
        ui->Tpole_2->setValue(pBmuData->d_Tpole[1]);
        ui->Trise->setText(tr("最高极柱温度: %1℃").arg(pBmuData->d_TpoleMax));
        ui->SleepStatus->setText(QString("%1,%2").arg(GET_BIT(pBmuData->u16_Status, 0) ? tr("寻址中") : tr("寻址完成"), GET_BIT(pBmuData->u16_Status, 1) ? tr("地址锁定") : tr("地址未锁")));
        ui->FanStatus->setText(
            tr("风机:%1,干接点:%2").arg((pBmuData->u16_Status & 0b1000) > 0 ? tr("开启") : tr("关闭"), (pBmuData->u16_Status & 0b100) > 0 ? tr("开路") : tr("闭合")));

        ui->ld_BalanceBusState->setText(tr("均衡总线状态: %1").arg(GET_BIT(pBmuData->u16_Status, 4) ? tr("关闭") : tr("打开")));

        ui->BalSet->setText(GetBalanceValue(pBmuData->A_BlcInfo.u8_Mode, pBmuData->A_BlcInfo.d_TotalCur*10));
        ui->BalNchg->setText(tr("充电通道数:%1").arg(pBmuData->A_BlcInfo.u8_ChgChlN));
        ui->BalNdischg->setText(tr("放电通道数:%1").arg(pBmuData->A_BlcInfo.u8_DisChlN));
        ui->BalU24->setText(tr("均衡母线电压: %1V").arg(pBmuData->A_BlcInfo.d_Vol));
        ui->BalIa->setText(tr("均衡总电流: %1A").arg(pBmuData->A_BlcInfo.d_TotalCur));
        ui->BalErr->setText(tr("均衡断线: 0x%1").arg(pBmuData->u64_OpenLineCH,0,16).toUpper());           
        if(pBmuData->u64_OpenLineCH)
        {
            ui->BalErr->setStyleSheet("color:red");
        }
        else
        {
            ui->BalErr->setStyleSheet("color:black");
        }

        statUpdate(pBmuData->u16_Status&0x00FF,
                   pBmuData->u16_BalAlarm,
                   pBmuData->u16_BMUAlarm);

        uiExpendUpdateForBMU(pBmuData);

        if(statusBarMulChl == ch_BMUVersion)
        {
            ParseBMUVer_WM(pBmuData);
        }
        else if(statusBarMulChl == ch_BootVersion)
        {
            ParseBootVer_WM(pBmuData);
        }
        else if(statusBarMulChl == ch_BarCode)
        {
            ParseBarCode_WM(pBmuData);
        }
        else
        {
            statusBarText = "";
        }
        ui->statusBar->setText(statusBarText);

        if(inputBalance_M != nullptr)
        {
            inputBalance_M->updateCurrentBalMode(pBmuData->A_BlcInfo.u8_Mode);
        }

    }else if (BMUPRO(PRO_A_MOS_52)) {

        double Usum    = 0;

        int    UMaxId  = 0;
        double UMax    = 0;
        int    UMinId  = 0;
        double UMin    = 0;

        WM_BMU_DATA_T* pBmuData = &m_bmu_data_WM;

        bmuModel->setBmuData(m_bmu_data_WM);
        this->ReNewBalOverView(m_bmu_data_WM);
        ui->drawVolwidget->addData(m_bmu_data_WM.d_Ucell,m_bmu_data_WM.u8_NcellU);

        for (int i = 0; i < pBmuData->u8_NcellU; i++) {
            Usum += pBmuData->d_Ucell[i];
        }


        UMax = pBmuData->d_Ucell[0];
        UMin = pBmuData->d_Ucell[0];
        for (int i = 0; i < pBmuData->u8_NcellU; i++) {
            if (pBmuData->d_Ucell[i] > UMax) {
                UMaxId = i;
                UMax = pBmuData->d_Ucell[i];
            }
            if (pBmuData->d_Ucell[i] < UMin) {
                UMinId = i;
                UMin = pBmuData->d_Ucell[i];
            }
            if (pBmuData->d_UcellMaxHis < UMax || pBmuData->d_UcellMaxHis < 0.5f) {
                pBmuData->d_UcellMaxHis = UMax;
                pBmuData->u8_UcellMaxHisId = UMaxId;
            }
            if (pBmuData->d_UcellMinHis > UMin || pBmuData->d_UcellMinHis < 0.5f) {
                pBmuData->d_UcellMinHis = UMin;
                pBmuData->u8_UcellMinHisId = UMinId;
            }
        }
        ui->UcellMaxHis->setText(tr("历史最高电压(%1): %2V").arg(pBmuData->u8_UcellMaxHisId + 1).arg(pBmuData->d_UcellMaxHis));
        ui->UcellMinHis->setText(tr("历史最低电压(%1): %2V").arg(pBmuData->u8_UcellMinHisId + 1).arg(pBmuData->d_UcellMinHis));
        //ui->UcellMax->setText(tr("最高电压(%1): %2V").arg(UMaxId + 1).arg(UMax));
        //ui->UcellMin->setText(tr("最低电压(%1): %2V").arg(UMinId + 1).arg(UMin));
        ui->UcellMax->setText(tr("最高电压(%1): %2V").arg(pBmuData->u8_UMaxId + 1).arg(pBmuData->d_UMax));
        ui->UcellMin->setText(tr("最低电压(%1): %2V").arg(pBmuData->u8_UMinId + 1).arg(pBmuData->d_UMin));

        ui->Udc->setValue(pBmuData->d_TotalVol);
        ui->UdcSUM->setValue(Usum);
        ui->Tpole_1->setValue(pBmuData->d_Tpole[0]);
        ui->Tpole_2->setValue(pBmuData->d_Tpole[1]);
        ui->Trise->setText(tr("最高极柱温度: %1℃").arg(pBmuData->d_TpoleMax));
        ui->SleepStatus->setText(QString("%1,%2").arg(GET_BIT(pBmuData->u16_Status, 0) ? tr("寻址中") : tr("寻址完成"), GET_BIT(pBmuData->u16_Status, 1) ? tr("地址锁定") : tr("地址未锁")));
        ui->FanStatus->setText(
            tr("地址:%1,干接点:%2").arg((pBmuData->u16_Status & 0b1000) > 0 ? tr("H") : tr("L"), (pBmuData->u16_Status & 0b100) > 0 ? tr("开路") : tr("闭合")));

        ui->ld_BalanceBusState->setText(tr("均衡总线状态: %1").arg(GET_BIT(pBmuData->u16_Status, 4) ? tr("关闭") : tr("打开")));

        ui->BalSet->setText(GetBalanceValue(pBmuData->A_BlcInfo.u8_Mode, pBmuData->A_BlcInfo.d_TotalCur*10));
        ui->BalNchg->setText(tr("充电通道数:%1").arg(pBmuData->A_BlcInfo.u8_ChgChlN));
        ui->BalNdischg->setText(tr("放电通道数:%1").arg(pBmuData->A_BlcInfo.u8_DisChlN));
        ui->BalU24->setText(tr("均衡母线电压: %1V").arg(pBmuData->A_BlcInfo.d_Vol));
        ui->BalIa->setText(tr("均衡总电流: %1A").arg(pBmuData->A_BlcInfo.d_TotalCur));
        ui->BalErr->setText(tr("均衡断线: 0x%1").arg(pBmuData->u64_OpenLineCH,0,16).toUpper());
        if(pBmuData->u64_OpenLineCH)
        {
            ui->BalErr->setStyleSheet("color:red");
        }
        else
        {
            ui->BalErr->setStyleSheet("color:black");
        }

        statUpdate(pBmuData->u16_Status&0x00FF,
                   pBmuData->u16_BalAlarm,
                   pBmuData->u16_BMUAlarm);

        uiExpendUpdateForBMU(pBmuData);

        #if ENABLE_DEBUG_CMD
        {
//            ui->lw_BalStep_A_water->clear();
//            ui->lw_BalStep_B_water->clear();
//            ui->lw_BalStep_C_water->clear();
//            ui->lw_BalStep_D_water->clear();
            QList<QTextEdit*>lwlist;
            lwlist.append(ui->lw_BalStep_A_water);
            lwlist.append(ui->lw_BalStep_B_water);
            lwlist.append(ui->lw_BalStep_C_water);
            lwlist.append(ui->lw_BalStep_D_water);
            uint16_t tmp = 0;
            uint8_t bitLen = 16;
            for (int i = 0; i < 4; ++i) {
                tmp = pBmuData->u64_BalStep>>(i*bitLen);
                lwlist[i]->clear();
//                if(tmp != 0){
//                    lwlist[i]->clear();
//                }else{
//                    continue;
//                }
                for (int j = 0; j < bitLen; ++j) {
                    lwlist[i]->append(BalStepStr[j]);
                    if( ((tmp>>j)&0x0001) == 0x00){
                        QTextCursor tc = lwlist[i]->textCursor();
                        tc.select(QTextCursor::BlockUnderCursor);

                        QTextCharFormat tf;
                        tf.setForeground(Qt::red);
                        tc.setCharFormat(tf);
                        tc.clearSelection();
                    }
                }
                for (int j = 0; j < bitLen; ++j) {
                    if( ((tmp>>(bitLen-1-j))&0x0001) == 0x00){
                        QTextCursor tc = lwlist[i]->textCursor();
                        tc.select(QTextCursor::BlockUnderCursor);
                        tc.removeSelectedText();
                        tc.clearSelection();

                    }else
                    {
                        break;
                    }
                }
            }
        }
        {
            ui->lw_BalAlert_A_water->clear();
            ui->lw_BalAlert_B_water->clear();
            ui->lw_BalAlert_C_water->clear();
            ui->lw_BalAlert_D_water->clear();
            QList<QTextEdit*>lwlist1;
            lwlist1.append(ui->lw_BalAlert_A_water);
            lwlist1.append(ui->lw_BalAlert_B_water);
            lwlist1.append(ui->lw_BalAlert_C_water);
            lwlist1.append(ui->lw_BalAlert_D_water);
            uint16_t tmp = 0;
            for (int i = 0; i < 4; ++i) {
                tmp = (pBmuData->u64_BalAlert>>(i*16))&0x01FF;
                for (int j = 8; j > -1; --j) {
                    if( ((tmp>>j)&0x0001) == 0x01){
                        lwlist1[i]->append(BalAlertStr[j]);
                        lwlist1[i]->setTextColor(Qt::red);
                    }
                }
            }
        }
        #endif

        if(statusBarMulChl == ch_BMUVersion)
        {
            ParseBMUVer_WM(pBmuData);
        }
        else if(statusBarMulChl == ch_BootVersion)
        {
            ParseBootVer_WM(pBmuData);
        }
        else if(statusBarMulChl == ch_BarCode)
        {
            ParseBarCode_WM(pBmuData);
        }
        else
        {
            statusBarText = "";
        }
        ui->statusBar->setText(statusBarText);

        if(inputBalance_W != nullptr)
        {
            inputBalance_W->updateCurrentBalMode(pBmuData->A_BlcInfo.u8_Mode);
        }

    }else if (BMUPRO(PRO_A_PAR_64)) {
        double Usum    = 0;

        int    UMaxId  = 0;
        double UMax    = 0;
        int    UMinId  = 0;
        double UMin    = 0;

        WM_BMU_DATA_T* pBmuData = &m_bmu_data_WM;

        bmuModel->setBmuData(m_bmu_data_WM);

        ui->drawVolwidget->addData(m_bmu_data_WM.d_Ucell,m_bmu_data_WM.u8_NcellU);

        for (int i = 0; i < pBmuData->u8_NcellU; i++) {
            Usum += pBmuData->d_Ucell[i];
        }


        UMax = pBmuData->d_Ucell[0];
        UMin = pBmuData->d_Ucell[0];
        for (int i = 0; i < pBmuData->u8_NcellU; i++) {
            if (pBmuData->d_Ucell[i] > UMax) {
                UMaxId = i;
                UMax = pBmuData->d_Ucell[i];
            }
            if (pBmuData->d_Ucell[i] < UMin) {
                UMinId = i;
                UMin = pBmuData->d_Ucell[i];
            }
            if (pBmuData->d_UcellMaxHis < UMax || pBmuData->d_UcellMaxHis < 0.5f) {
                pBmuData->d_UcellMaxHis = UMax;
                pBmuData->u8_UcellMaxHisId = UMaxId;
            }
            if (pBmuData->d_UcellMinHis > UMin || pBmuData->d_UcellMinHis < 0.5f) {
                pBmuData->d_UcellMinHis = UMin;
                pBmuData->u8_UcellMinHisId = UMinId;
            }
        }
        ui->UcellMaxHis->setText(tr("历史最高电压(%1): %2V").arg(pBmuData->u8_UcellMaxHisId + 1).arg(pBmuData->d_UcellMaxHis));
        ui->UcellMinHis->setText(tr("历史最低电压(%1): %2V").arg(pBmuData->u8_UcellMinHisId + 1).arg(pBmuData->d_UcellMinHis));
        ui->UcellMax->setText(tr("最高电压(%1): %2V").arg(UMaxId + 1).arg(UMax));
        ui->UcellMin->setText(tr("最低电压(%1): %2V").arg(UMinId + 1).arg(UMin));

        ui->Udc->setValue(pBmuData->d_TotalVol);
        ui->UdcSUM->setValue(Usum);

        ui->Tpole_1->setValue(pBmuData->d_Tpole[0]);
        ui->Tpole_2->setValue(pBmuData->d_Tpole[1]);

        ui->Trise->setText(tr("最高极柱温度: %1℃").arg(pBmuData->d_TpoleMax));
        ui->SleepStatus->setText(QString("%1,%2").arg(GET_BIT(pBmuData->u16_Status, 0) ? tr("寻址中") : tr("寻址完成"), GET_BIT(pBmuData->u16_Status, 1) ? tr("地址锁定") : tr("地址未锁")));
        ui->FanStatus->setText(
            tr("地址:%1,干接点:%2").arg((pBmuData->u16_Status & 0b1000) > 0 ? tr("H") : tr("L"), (pBmuData->u16_Status & 0b100) > 0 ? tr("开路") : tr("闭合")));

        ui->ld_BalanceBusState->setText(tr("均衡总线状态: %1").arg(GET_BIT(pBmuData->u16_Status, 4) ? tr("关闭") : tr("打开")));

        ui->BalSet->setText(GetBalanceValue(pBmuData->A_BlcInfo.u8_Mode));
        ui->BalNchg->setText(tr("充电通道数:%1").arg(pBmuData->A_BlcInfo.u8_ChgChlN));
        ui->BalNdischg->setText(tr("放电通道数:%1").arg(pBmuData->A_BlcInfo.u8_DisChlN));
        ui->BalU24->setText(tr("均衡母线电压: %1V").arg(pBmuData->A_BlcInfo.d_Vol));
        ui->BalErr->setText(tr("均衡断线: 0x%1").arg(pBmuData->u64_OpenLineCH,0,16).toUpper());

        if(pBmuData->u64_OpenLineCH)
        {
            ui->BalErr->setStyleSheet("color:red");
        }
        else
        {
            ui->BalErr->setStyleSheet("color:black");
        }

        //液冷plus的均衡总览窗口
        if(balViewBlockList->count() != pBmuData->u8_NcellU)
        {
            balViewBlockListRefresh(pBmuData->u8_NcellU);
        }
        balViewBlockListCurrRefresh(pBmuData);

        statUpdate(pBmuData->u16_Status,
                   pBmuData->u16_BalAlarm,
                   pBmuData->u16_BMUAlarm);

        uiExpendUpdateForBMU(pBmuData);

        expendStatUpdate(pBmuData->u16_BalAlarm_Mod);

        //状态栏
        if(statusBarMulChl == ch_BMUVersion)
        {
            ParseBMUVer_WM(pBmuData);
        }
        else if(statusBarMulChl == ch_BootVersion)
        {
            ParseBootVer_WM(pBmuData);
        }
        else if(statusBarMulChl == ch_BarCode)
        {
            ParseBarCode_WM(pBmuData);
        }
        else
        {
            statusBarText = "";
        }
        ui->statusBar->setText(statusBarText);

        if(inputBalance_WP != nullptr)
        {
            inputBalance_WP->updateVoltData(pBmuData->d_Ucell);
        }

    }else if(BMUPRO(PRO_A_MOS_64)){

        double Usum    = 0;

        int    UMaxId  = 0;
        double UMax    = 0;
        int    UMinId  = 0;
        double UMin    = 0;

        WM_BMU_DATA_T* pBmuData = &m_bmu_data_WM;

        bmuModel->setBmuData(m_bmu_data_WM);
        this->ReNewBalOverView(m_bmu_data_WM);
        ui->drawVolwidget->addData(m_bmu_data_WM.d_Ucell,m_bmu_data_WM.u8_NcellU);

        for (int i = 0; i < pBmuData->u8_NcellU; i++) {
            Usum += pBmuData->d_Ucell[i];
        }


        UMax = pBmuData->d_Ucell[0];
        UMin = pBmuData->d_Ucell[0];
        for (int i = 0; i < pBmuData->u8_NcellU; i++) {
            if (pBmuData->d_Ucell[i] > UMax) {
                UMaxId = i;
                UMax = pBmuData->d_Ucell[i];
            }
            if (pBmuData->d_Ucell[i] < UMin) {
                UMinId = i;
                UMin = pBmuData->d_Ucell[i];
            }
            if (pBmuData->d_UcellMaxHis < UMax || pBmuData->d_UcellMaxHis < 0.5f) {
                pBmuData->d_UcellMaxHis = UMax;
                pBmuData->u8_UcellMaxHisId = UMaxId;
            }
            if (pBmuData->d_UcellMinHis > UMin || pBmuData->d_UcellMinHis < 0.5f) {
                pBmuData->d_UcellMinHis = UMin;
                pBmuData->u8_UcellMinHisId = UMinId;
            }
        }
        ui->UcellMaxHis->setText(tr("历史最高电压(%1): %2V").arg(pBmuData->u8_UcellMaxHisId + 1).arg(pBmuData->d_UcellMaxHis));
        ui->UcellMinHis->setText(tr("历史最低电压(%1): %2V").arg(pBmuData->u8_UcellMinHisId + 1).arg(pBmuData->d_UcellMinHis));
        ui->UcellMax->setText(tr("最高电压(%1): %2V").arg(pBmuData->u8_UMaxId + 1).arg(pBmuData->d_UMax));
        ui->UcellMin->setText(tr("最低电压(%1): %2V").arg(pBmuData->u8_UMinId + 1).arg(pBmuData->d_UMin));

        ui->Udc->setValue(pBmuData->d_TotalVol);
        ui->UdcSUM->setValue(Usum);
        ui->Tpole_1->setValue(pBmuData->d_Tpole[0]);
        ui->Tpole_2->setValue(pBmuData->d_Tpole[1]);

        ui->SleepStatus->setText(QString("%1,%2").arg(GET_BIT(pBmuData->u16_Status, 0) ? tr("寻址中") : tr("寻址完成"), GET_BIT(pBmuData->u16_Status, 1) ? tr("地址锁定") : tr("地址未锁")));
        ui->FanStatus->setText(
            tr("地址:%1,干接点:%2").arg((pBmuData->u16_Status & 0b1000) > 0 ? tr("H") : tr("L"), (pBmuData->u16_Status & 0b100) > 0 ? tr("开路") : tr("闭合")));

        ui->ld_BalanceBusState->setText(tr("均衡总线状态: %1").arg(GET_BIT(pBmuData->u16_Status, 4) ? tr("关闭") : tr("打开")));

        ui->BalSet->setText(GetBalanceValue(pBmuData->A_BlcInfo.u8_Mode, pBmuData->A_BlcInfo.d_TotalCur*10));
        ui->BalNchg->setText(tr("充电通道数:%1").arg(pBmuData->A_BlcInfo.u8_ChgChlN));
        ui->BalNdischg->setText(tr("放电通道数:%1").arg(pBmuData->A_BlcInfo.u8_DisChlN));
        ui->BalU24->setText(tr("均衡母线电压: %1V").arg(pBmuData->A_BlcInfo.d_Vol));
        ui->BalIa->setText(tr("均衡总电流: %1A").arg(pBmuData->A_BlcInfo.d_TotalCur));
        ui->BalErr->setText(tr("均衡断线: 0x%1").arg(pBmuData->u64_OpenLineCH,0,16).toUpper());
        if(pBmuData->u64_OpenLineCH)
        {
            ui->BalErr->setStyleSheet("color:red");
        }
        else
        {
            ui->BalErr->setStyleSheet("color:black");
        }

        statUpdate(pBmuData->u16_Status,
                   pBmuData->u16_BalAlarm,
                   pBmuData->u16_BMUAlarm);

        uiExpendUpdateForBMU(pBmuData);

        expendStatUpdate(pBmuData->u16_BalAlarm_Mod);

        #if ENABLE_DEBUG_CMD
        {
//            ui->lw_BalStep_A_water->clear();
//            ui->lw_BalStep_B_water->clear();
//            ui->lw_BalStep_C_water->clear();
//            ui->lw_BalStep_D_water->clear();
            QList<QTextEdit*>lwlist;
            lwlist.append(ui->lw_BalStep_A_water);
            lwlist.append(ui->lw_BalStep_B_water);
            lwlist.append(ui->lw_BalStep_C_water);
            lwlist.append(ui->lw_BalStep_D_water);
            uint16_t tmp = 0;
            uint8_t bitLen = 16;
            for (int i = 0; i < 4; ++i) {
                tmp = pBmuData->u64_BalStep>>(i*bitLen);
                lwlist[i]->clear();
//                if(tmp != 0){
//                    lwlist[i]->clear();
//                }else{
//                    continue;
//                }
                for (int j = 0; j < bitLen; ++j) {
                    lwlist[i]->append(BalStepStr[j]);
                    if( ((tmp>>j)&0x0001) == 0x00){
                        QTextCursor tc = lwlist[i]->textCursor();
                        tc.select(QTextCursor::BlockUnderCursor);

                        QTextCharFormat tf;
                        tf.setForeground(Qt::red);
                        tc.setCharFormat(tf);
                        tc.clearSelection();
                    }
                }
                for (int j = 0; j < bitLen; ++j) {
                    if( ((tmp>>(bitLen-1-j))&0x0001) == 0x00){
                        QTextCursor tc = lwlist[i]->textCursor();
                        tc.select(QTextCursor::BlockUnderCursor);
                        tc.removeSelectedText();
                        tc.clearSelection();

                    }else
                    {
                        break;
                    }
                }
            }
        }
        {
            ui->lw_BalAlert_A_water->clear();
            ui->lw_BalAlert_B_water->clear();
            ui->lw_BalAlert_C_water->clear();
            ui->lw_BalAlert_D_water->clear();
            QList<QTextEdit*>lwlist1;
            lwlist1.append(ui->lw_BalAlert_A_water);
            lwlist1.append(ui->lw_BalAlert_B_water);
            lwlist1.append(ui->lw_BalAlert_C_water);
            lwlist1.append(ui->lw_BalAlert_D_water);
            uint16_t tmp = 0;
            for (int i = 0; i < 4; ++i) {
                tmp = (pBmuData->u64_BalAlert>>(i*16))&0x01FF;
                for (int j = 8; j > -1; --j) {
                    if( ((tmp>>j)&0x0001) == 0x01){
                        lwlist1[i]->append(BalAlertStr[j]);
                        lwlist1[i]->setTextColor(Qt::red);
                    }
                }
            }
        }
        #endif

        if(statusBarMulChl == ch_BMUVersion)
        {
            ParseBMUVer_WM(pBmuData);
        }
        else if(statusBarMulChl == ch_BootVersion)
        {
            ParseBootVer_WM(pBmuData);
        }
        else if(statusBarMulChl == ch_BarCode)
        {
            ParseBarCode_WM(pBmuData);
        }
        else
        {
            statusBarText = "";
        }
        ui->statusBar->setText(statusBarText);

        if(inputBalance_W != nullptr)
        {
            inputBalance_W->updateCurrentBalMode(pBmuData->A_BlcInfo.u8_Mode);
        }

    }

}

void bmuDebug::Start()
{

//    if(ui->btnOpenPoll->text() == tr("打开"))
//    {
//        ui->btnOpenPoll->click();
//    }

//    if(ui->btnOpenPoll->text() == tr("关闭"))
//    {

//    }
    if(CANOpenIsoK && ui->poll->checkState() == Qt::Unchecked){
        ui->poll->setChecked(true);
    }
}

void bmuDebug::Stop()
{
    if(CANOpenIsoK && ui->poll->checkState() == Qt::Checked){
        ui->poll->setChecked(false);
    }

//    if(ui->btnOpenPoll->text() == tr("关闭"))
//    {
//        ui->btnOpenPoll->click();
//    }
}

bool bmuDebug::SendCANAskData()
{

    if (!ui->poll->isChecked()) return false;

    SendCANAskDataForOnce();

    return true;
}

bool bmuDebug::GetAutoSendState()
{
    return ui->poll->isChecked();
}

int bmuDebug::GetBmuID()
{
    return currentBMUID;
}


// 解析报文函数
bool bmuDebug::parseData(can_message_t& msg) {
    // 解压包
    Packet_Typedef CanPacket;
    dv_BMSProtocol.packet_unpack(&msg, &CanPacket);
    BMU_DATA_T* pBmuData = &m_bmu_data;

    uint16_t value_type = CanPacket.u16ValueType;
    switch (value_type) {
        case BMSP_VALUE_BUS_VOLT_POLE:  // 0x001总电压和极柱温度
            pBmuData->Udc = pu8ToU16(&CanPacket.u8Data[0]) / 1000.0;
            pBmuData->Tpole[0] = pu8ToI16(&CanPacket.u8Data[2]) / 10.0;
            pBmuData->Tpole[1] = pu8ToI16(&CanPacket.u8Data[4]) / 10.0;
            break;
        case BMSP_VALUE_TEMP1_3:  // 0x002电池包温度1-3
        case BMSP_VALUE_TEMP4_6:  // 0x003电池包温度4-6
        case BMSP_VALUE_TEMP7_9:  // 0x004电池包温度7-9
        case BMSP_VALUE_TEMP10_12:// 0x004电池包温度10-12
        {
            uint16_t offset_id = (value_type - BMSP_VALUE_TEMP1_3) * 3U;
            uint16_t loop = MIN(SYS_MAX_BMU_PackTNum - offset_id, 3);
            for (uint8_t i = 0; i < loop; i++) {
                pBmuData->Tcell[i + offset_id] = pu8ToI16(&CanPacket.u8Data[2 * i]) / 10.0;
            };
        } break;
        case BMSP_VALUE_BMU_OW_STATUS:  // 0x006断线状态和温升
            pBmuData->Ubreak = pu8ToU16(&CanPacket.u8Data[0]);
            pBmuData->Trise = pu8ToU16(&CanPacket.u8Data[2]) / 10.0;
            pBmuData->TriseID = pu8ToU16(&CanPacket.u8Data[4]);
            break;
        case BMSP_VALUE_V_CELL1_3:    // 0x007单体1-3电压
        case BMSP_VALUE_V_CELL4_6:    // 0x008单体4-6电压
        case BMSP_VALUE_V_CELL7_9:    // 0x009单体7-9电压
        case BMSP_VALUE_V_CELL10_12:  // 0x00A单体10-12电压
        case BMSP_VALUE_V_CELL13_15:  // 0x00B单体13-15电压
        case BMSP_VALUE_V_CELL16_18:  // 0x00C单体16-18电压/@SYS_MAX_BMU_CellNum
        {
            uint16_t offset_id = (value_type - BMSP_VALUE_V_CELL1_3) * 3U;
            uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 3);
            for (uint8_t i = 0; i < loop; i++) {
                if (i + offset_id >= SYS_MAX_BMU_CellNum) break;
                pBmuData->Ucell[i + offset_id] = pu8ToU16(&CanPacket.u8Data[2 * i]) / 10000.0;
            };
        } break;
        case BMSP_VALUE_CHG_CELL1_3:
        case BMSP_VALUE_CHG_CELL4_6:
        case BMSP_VALUE_CHG_CELL7_9:
        case BMSP_VALUE_CHG_CELL10_12:
        case BMSP_VALUE_CHG_CELL13_15:
        case BMSP_VALUE_CHG_CELL16_18: {
            uint16_t offset_id = (value_type - BMSP_VALUE_CHG_CELL1_3) * 3U;
            uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 3);
            for (uint8_t i = 0; i < loop; i++) {
                if (i + offset_id >= SYS_MAX_BMU_CellNum) break;
                pBmuData->Echg[i + offset_id] = pu8ToU16(&CanPacket.u8Data[2 * i]);
            };
        } break;
        case BMSP_VALUE_DISCHG_CELL1_3:
        case BMSP_VALUE_DISCHG_CELL4_6:
        case BMSP_VALUE_DISCHG_CELL7_9:
        case BMSP_VALUE_DISCHG_CELL10_12:
        case BMSP_VALUE_DISCHG_CELL13_15:
        case BMSP_VALUE_DISCHG_CELL16_18: {
            uint16_t offset_id = (value_type - BMSP_VALUE_DISCHG_CELL1_3) * 3U;
            uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 3);
            for (uint8_t i = 0; i < loop; i++) {
                if (i + offset_id >= SYS_MAX_BMU_CellNum) break;
                pBmuData->Edischg[i + offset_id] = pu8ToU16(&CanPacket.u8Data[2 * i]);
            };
        } break;

        case BMSP_VALUE_FAN_FB:
            uiExFlagFanFB = true;
            pBmuData->u8Fan1Pwm = CanPacket.u8Data[0];
            pBmuData->u8Fan2Pwm = CanPacket.u8Data[1];

            pBmuData->u8Fan1Stat = CanPacket.u8Data[2];
            pBmuData->u8Fan2Stat = CanPacket.u8Data[3];

            pBmuData->u8Fan1Frq = CanPacket.u8Data[4];
            pBmuData->u8Fan2Frq = CanPacket.u8Data[5];
            break;

        case BMSP_VALUE_PTEMP_EXPEND:
            uiExFlagTPole = true;
            pBmuData->Tpole[2] = pu8ToI16(&CanPacket.u8Data[0]) / 10.0;
            pBmuData->Tpole[3] = pu8ToI16(&CanPacket.u8Data[2]) / 10.0;
            break;

        case BMSP_VALUE_PCB_TEMP:
            uiExFlagTPCB = true;
            pBmuData->Tpcb[0] = pu8ToI16(&CanPacket.u8Data[2]) / 10.0;
            pBmuData->Tpcb[1] = pu8ToI16(&CanPacket.u8Data[4]) / 10.0;
            break;

        case BMSP_VALUE_BALANCE_STATUS:  // 0x101均衡状态
            // BMU运行状态-均衡
            pBmuData->BalanceMode = CanPacket.u8Data[0];
            pBmuData->BalanceIset = int8_t(CanPacket.u8Data[1]);
            pBmuData->BalanceNchg = CanPacket.u8Data[2];
            pBmuData->BalanceNdischg = CanPacket.u8Data[3];
            pBmuData->BalanceStatus = pu8ToU16(&CanPacket.u8Data[4]);
            break;
        case BMSP_VALUE_BMU_VERSION:  // 0x102BMU软硬件版本
        {
            pBmuData->BMUVersionInfor[0] = CanPacket.u8Data[0];
            pBmuData->BMUVersionInfor[1] = CanPacket.u8Data[1];
            pBmuData->BMUVersionInfor[2] = CanPacket.u8Data[2];
            pBmuData->BMUVersionInfor[3] = CanPacket.u8Data[3];
            pBmuData->BMUVersionInfor[4] = CanPacket.u8Data[4];
            pBmuData->BMUVersionInfor[5] = CanPacket.u8Data[5];
            break;
        }
        case BMSP_VALUE_BMU_RUN_STATE:     // 0x103BMU运行状态
            pBmuData->Err = pu8ToU16(&CanPacket.u8Data[0]);
            pBmuData->Ubreak |= ((uint64_t)pu8ToU16(&CanPacket.u8Data[2])) << 16;
            pBmuData->Status = pu8ToU16(&CanPacket.u8Data[4]);
            break;
        case BMSP_VALUE_BALANCE_INFOR:     // 0x104均衡信息
            pBmuData->BalanceIa = pu8ToI16(&CanPacket.u8Data[0]) / 1000.0;
            pBmuData->Balance24 = pu8ToU16(&CanPacket.u8Data[2]) / 1000.0;
            pBmuData->BalanceErr = pu8ToU16(&CanPacket.u8Data[4]);
            break;
        case BMSP_VALUE_BMU_BOOT_VERSION:  // 0x105BMUBoot版本
        {
            pBmuData->BMU_BOOTVersion[0] = CanPacket.u8Data[2];
            pBmuData->BMU_BOOTVersion[1] = CanPacket.u8Data[3];
            pBmuData->BMU_BOOTVersion[2] = CanPacket.u8Data[4];
            pBmuData->BMU_BOOTVersion[3] = CanPacket.u8Data[5];
            break;
        }
        case BMSP_VALUE_BMU_BARCODE:  // 读条码信息
            pBmuData->BarCode[0] = pu8ToI16(&CanPacket.u8Data[0]);
            pBmuData->BarCode[1] = pu8ToU16(&CanPacket.u8Data[2]);
            pBmuData->BarCode[2] = pu8ToU16(&CanPacket.u8Data[4]);
            break;
        case BMSP_VALUE_BMU_SLEEP_STATE:  // 休眠信息
            pBmuData->Sleep = pu8ToI16(&CanPacket.u8Data[0]);
            break;
        case 0x207:  // 单体数量
            pBmuData->NcellU = pu8ToI16(&CanPacket.u8Data[0]);
            break;
        case 0x208:  // 温度数量
            pBmuData->NcellT = pu8ToI16(&CanPacket.u8Data[0]);
            break;

        default:
            break;
    }

    return false;
}

bool bmuDebug::parseData_v2_0(can_message_t& msg) {
    // 解压包
    J1939_Packet_Typedef CanPacket;
    J1939_Unpack(&msg, &CanPacket);
    WM_BMU_DATA_T *pBmuData =&m_bmu_data_WM;

    uint16_t value_type = CanPacket.id.PF;



    switch (value_type)
    {
        case 0x00:  // 总电压,极柱温度
            if(BMUPRO(PRO_A_PAR_64))
            {
                pBmuData->d_TotalVol = pu8ToU16(&CanPacket.u8Data[0]) / 100.0;        // 总电压，单位V
                pBmuData->u16_BalAlarm = pu8ToU16(&CanPacket.u8Data[2]);              // 均衡告警信息
                pBmuData->u16_BMUAlarm = pu8ToU16(&CanPacket.u8Data[4]);              // BMU告警信息
                pBmuData->u16_Status = pu8ToU16(&CanPacket.u8Data[6]);                // BMU状态信息
            }
            else if(BMUPRO(PRO_A_MOS_64))
            {
                pBmuData->d_TotalVol = pu8ToU16(&CanPacket.u8Data[0]) / 100.0;        // 总电压，单位V
                pBmuData->u16_BalAlarm = pu8ToU16(&CanPacket.u8Data[2]);              // 均衡告警信息
                pBmuData->u16_BMUAlarm = pu8ToU16(&CanPacket.u8Data[4]);              // BMU告警信息
                pBmuData->u16_Status = pu8ToU16(&CanPacket.u8Data[6]);                // BMU状态信息
            }
            else
            {
                pBmuData->d_TotalVol = pu8ToU16(&CanPacket.u8Data[0]) / 100.0;        // 总电压，单位V
                pBmuData->d_Tpole[0] = (pu8ToU16(&CanPacket.u8Data[2])-500) / 10.0;   // 极柱温度1，单位℃
                pBmuData->d_Tpole[1] = (pu8ToU16(&CanPacket.u8Data[4])-500) / 10.0;   // 极柱温度2，单位℃
                pBmuData->d_TpoleMax = (pu8ToU16(&CanPacket.u8Data[6])-500) / 10.0;   // 最高极柱温度，单位℃
            }

            break;

        case 0x01: // 状态信息
            if(BMUPRO(PRO_A_PAR_64))
            {
                uiExFlagTPCB = true;
                pBmuData->d_Tpole[0] = (pu8ToU16(&CanPacket.u8Data[0])-500) / 10.0;   // 极柱温度max，单位℃
                pBmuData->d_Tpole[1] = (pu8ToU16(&CanPacket.u8Data[2])-500) / 10.0;   // 极柱温度min，单位℃
                pBmuData->d_PCBT1 = (pu8ToU16(&CanPacket.u8Data[4])-500) / 10.0;   // pcb1，单位℃
                pBmuData->d_PCBT2 = (pu8ToU16(&CanPacket.u8Data[6])-500) / 10.0;   // pcb2，单位℃
            }
            else if(BMUPRO(PRO_A_MOS_64))
            {
                uiExFlagTPCB = true;
                pBmuData->d_Tpole[0] = (pu8ToU16(&CanPacket.u8Data[0])-500) / 10.0;   // 极柱温度max，单位℃
                pBmuData->d_Tpole[1] = (pu8ToU16(&CanPacket.u8Data[2])-500) / 10.0;   // 极柱温度min，单位℃
                pBmuData->d_PCBT1 = (pu8ToU16(&CanPacket.u8Data[4])-500) / 10.0;   // pcb1，单位℃
                pBmuData->d_PCBT2 = (pu8ToU16(&CanPacket.u8Data[6])-500) / 10.0;   // pcb2，单位℃
            }
            else
            {
                uiExFlagTPCB = true;
                pBmuData->u16_Status = pu8ToU16(&CanPacket.u8Data[0]);              // 状态信息
                pBmuData->u16_BMUAlarm = pu8ToU16(&CanPacket.u8Data[2]);            // 告警信息
                pBmuData->d_PCBT1 = (pu8ToU16(&CanPacket.u8Data[4])-500) / 10.0;    // PCB均衡温度1，单位℃
                pBmuData->d_PCBT2 = (pu8ToU16(&CanPacket.u8Data[6])-500) / 10.0;    // PCB均衡温度2，单位℃
                pBmuData->u16_BalAlarm = (pBmuData->u16_Status&0xFF00)>>8; //均衡告警信息
            }
            break;
        case 0x02:  // 单体概要信息
            pBmuData->u8_UMaxId = CanPacket.u8Data[0];                   //最高单体编号
            pBmuData->d_UMax = pu8ToU16(&CanPacket.u8Data[1]) / 1000.0;  //最高单体电压值 V
            pBmuData->u8_UMinId = CanPacket.u8Data[3];                   //最低单体编号
            pBmuData->d_UMin = pu8ToU16(&CanPacket.u8Data[4]) / 1000.0;  //最低单体电压值 V
            pBmuData->u8_NcellU = CanPacket.u8Data[6];                   //电池pack单体数量            
            if(BMUPRO(PRO_A_MOS_64) || BMUPRO(PRO_A_PAR_64)){
                pBmuData->u8_OpenLineCH = CanPacket.u8Data[7]& 0xFF00000000000000;
            }else{
                pBmuData->u64_OpenLineCH |= CanPacket.u8Data[7]& 0xFF00000000000000;
            }
            break;
        case 0x03:  // 温度概要信息
            pBmuData->u8_TMaxId = CanPacket.u8Data[0];                       //最高温度编号
            pBmuData->d_TMax = (pu8ToU16(&CanPacket.u8Data[1])-500) / 10.0;  //最高电池包温度值
            pBmuData->u8_TMinId = CanPacket.u8Data[3];                       //最低温度编号
            pBmuData->d_TMin = (pu8ToU16(&CanPacket.u8Data[4])-500) / 10.0;  //最低温度值
            pBmuData->u8_NcellT = CanPacket.u8Data[6];                       //电池包温度数量
            break;

        case 0x04:
            if(BMUPRO(PRO_A_PAR_64))
            {
                pBmuData->u16_BalAlarm_Mod[3] = pu8ToU16(&CanPacket.u8Data[0]);
                pBmuData->u16_BalAlarm_Mod[2] = pu8ToU16(&CanPacket.u8Data[2]);
                pBmuData->u16_BalAlarm_Mod[1] = pu8ToU16(&CanPacket.u8Data[4]);
                pBmuData->u16_BalAlarm_Mod[0] = pu8ToU16(&CanPacket.u8Data[6]);
            }
            else if(BMUPRO(PRO_A_MOS_64))
            {
                pBmuData->u16_BalAlarm_Mod[3] = pu8ToU16(&CanPacket.u8Data[0]);
                pBmuData->u16_BalAlarm_Mod[2] = pu8ToU16(&CanPacket.u8Data[2]);
                pBmuData->u16_BalAlarm_Mod[1] = pu8ToU16(&CanPacket.u8Data[4]);
                pBmuData->u16_BalAlarm_Mod[0] = pu8ToU16(&CanPacket.u8Data[6]);
            }
            break;

        case 0x07:  // 被动均衡概要信息
            pBmuData->P_BlcInfo.u8_Mode      = CanPacket.u8Data[0];                         //均衡模式
            pBmuData->P_BlcInfo.u8_MaxTPose  = CanPacket.u8Data[1];                         //最高均衡温度位置
            pBmuData->P_BlcInfo.d_MaxTValue = (pu8ToU16(&CanPacket.u8Data[2])-500) / 10.0;  //最高均衡温度值
            pBmuData->P_BlcInfo.u8_TNum      = CanPacket.u8Data[4];                         //均衡温度数量
            pBmuData->P_BlcInfo.u8_ChlNum    = CanPacket.u8Data[5];                         //均衡通道开启数量
            pBmuData->P_BlcInfo.u16_Alarm    = pu8ToU16(&CanPacket.u8Data[6]);              //均衡告警信息
            break;
        case 0x08:  // 主动均衡概要信息1
            if(BMUPRO(PRO_A_PAR_64))
            {
                pBmuData->A_BlcInfo.u8_Mode     = CanPacket.u8Data[0];                         //均衡模式
                pBmuData->A_BlcInfo.d_Vol       = pu8ToU16(&CanPacket.u8Data[1]) / 1000.0;     //均衡电压V
                pBmuData->chgModuleInfo[0].stat   = (CanPacket.u8Data[3] >> 0) & 0x3;            //A模块外均衡状态
                pBmuData->chgModuleInfo[1].stat   = (CanPacket.u8Data[3] >> 2) & 0x3;            //B模块外均衡状态
                pBmuData->chgModuleInfo[2].stat   = (CanPacket.u8Data[3] >> 4) & 0x3;            //C模块外均衡状态
                pBmuData->chgModuleInfo[3].stat   = (CanPacket.u8Data[3] >> 6) & 0x3;            //D模块外均衡状态
                pBmuData->chgModuleInfo[3].curr   = (CanPacket.u8Data[4]-100) / 10.0;            //A模块外均衡电流
                pBmuData->chgModuleInfo[2].curr   = (CanPacket.u8Data[5]-100) / 10.0;            //B模块外均衡电流
                pBmuData->chgModuleInfo[1].curr   = (CanPacket.u8Data[6]-100) / 10.0;            //C模块外均衡电流
                pBmuData->chgModuleInfo[0].curr   = (CanPacket.u8Data[7]-100) / 10.0;            //D模块外均衡电流
            }
            else if(BMUPRO(PRO_A_MOS_64))
            {
                pBmuData->A_BlcInfo.u8_Mode     = CanPacket.u8Data[0];                         //均衡模式
                pBmuData->A_BlcInfo.d_Vol       = pu8ToU16(&CanPacket.u8Data[1]) / 1000.0;     //均衡电压V
                pBmuData->A_BlcInfo.d_TotalCur  = (CanPacket.u8Data[3]-100) / 10.0;            //均衡电流A
                pBmuData->d_BalanceCurWater[3]   = (CanPacket.u8Data[4]-100) / 10.0;            //A模块外均衡电流
                pBmuData->d_BalanceCurWater[2]   = (CanPacket.u8Data[5]-100) / 10.0;            //B模块外均衡电流
                pBmuData->d_BalanceCurWater[1]   = (CanPacket.u8Data[6]-100) / 10.0;            //C模块外均衡电流
                pBmuData->d_BalanceCurWater[0]   = (CanPacket.u8Data[7]-100) / 10.0;            //D模块外均衡电流
                pBmuData->bl_isWaterVersion = true;
            }
            else
            {
                pBmuData->A_BlcInfo.u8_Mode     = CanPacket.u8Data[0];                         //均衡模式
                pBmuData->A_BlcInfo.d_TotalCur  = (CanPacket.u8Data[1]-100) / 10.0;            //均衡电流A
                pBmuData->A_BlcInfo.d_Vol       = pu8ToU16(&CanPacket.u8Data[2]) / 1000.0;     //均衡电压V
                pBmuData->A_BlcInfo.u8_DisChlN  = CanPacket.u8Data[4];                         //放电通道数
                pBmuData->A_BlcInfo.u8_ChgChlN  = CanPacket.u8Data[5];                         //充电通道数
            }
            break;
        case 0x09:  // 主动均衡概要信息2
           pBmuData->u64_ChlLockStatus = pu8ToU64(&CanPacket.u8Data[0]);                     //通道56-1故障/闭锁状态
           break;
        case 0x0A:  // 主动均衡概要信息3
            if(BMUPRO(PRO_A_PAR_16)){
                pBmuData->d_BalanceCur[0] = (CanPacket.u8Data[0]-100) / 10.0;                      //通道1均衡电流
                pBmuData->d_BalanceCur[1] = (CanPacket.u8Data[1]-100) / 10.0;                      //通道2均衡电流
                pBmuData->d_BalanceCur[2] = (CanPacket.u8Data[2]-100) / 10.0;                      //通道3均衡电流
                pBmuData->d_BalanceCur[3] = (CanPacket.u8Data[3]-100) / 10.0;                      //通道4均衡电流
                pBmuData->d_BalanceCur[4] = (CanPacket.u8Data[4]-100) / 10.0;                      //通道5均衡电流
                pBmuData->d_BalanceCur[5] = (CanPacket.u8Data[5]-100) / 10.0;                      //通道6均衡电流
                pBmuData->d_BalanceCur[6] = (CanPacket.u8Data[6]-100) / 10.0;                      //通道7均衡电流
                pBmuData->d_BalanceCur[7] = (CanPacket.u8Data[7]-100) / 10.0;                      //通道8均衡电流
                pBmuData->bl_isWaterVersion = false;
            }else if(BMUPRO(PRO_A_MOS_52)){
                pBmuData->d_BalanceCurWater[0] = (CanPacket.u8Data[0]-100) / 10.0;  //模块A均衡电流
                pBmuData->d_BalanceCurWater[1] = (CanPacket.u8Data[1]-100) / 10.0;  //模块B均衡电流
                pBmuData->d_BalanceCurWater[2] = (CanPacket.u8Data[2]-100) / 10.0;  //模块C均衡电流
                pBmuData->d_BalanceCurWater[3] = (CanPacket.u8Data[3]-100) / 10.0;  //模块D均衡电流
                pBmuData->bl_isWaterVersion = true;
            }else if(BMUPRO(PRO_A_PAR_64)){
                pBmuData->A_BlcInfo.u8_DisChlN  = CanPacket.u8Data[0];                         //放电通道数
                pBmuData->A_BlcInfo.u8_ChgChlN  = CanPacket.u8Data[1];                         //充电通道数
            }else if(BMUPRO(PRO_A_MOS_64)){
                pBmuData->A_BlcInfo.u8_DisChlN  = CanPacket.u8Data[0];                         //放电通道数
                pBmuData->A_BlcInfo.u8_ChgChlN  = CanPacket.u8Data[1];                         //充电通道数
            }
            break;
        case 0x0B:  // 主动均衡概要信息4
            if(BMUPRO(PRO_A_PAR_16)){
                pBmuData->d_BalanceCur[8]  = (CanPacket.u8Data[0]-100) / 10.0;                     //通道9均衡电流
                pBmuData->d_BalanceCur[9]  = (CanPacket.u8Data[1]-100) / 10.0;                     //通道10均衡电流
                pBmuData->d_BalanceCur[10] = (CanPacket.u8Data[2]-100) / 10.0;                     //通道11均衡电流
                pBmuData->d_BalanceCur[11] = (CanPacket.u8Data[3]-100) / 10.0;                     //通道12均衡电流
                pBmuData->d_BalanceCur[12] = (CanPacket.u8Data[4]-100) / 10.0;                     //通道13均衡电流
                pBmuData->d_BalanceCur[13] = (CanPacket.u8Data[5]-100) / 10.0;                     //通道14均衡电流
                pBmuData->d_BalanceCur[14] = (CanPacket.u8Data[6]-100) / 10.0;                     //通道15均衡电流
                pBmuData->d_BalanceCur[15] = (CanPacket.u8Data[7]-100) / 10.0;                     //通道16均衡电流
                pBmuData->bl_isWaterVersion = false;
            }else if(BMUPRO(PRO_A_MOS_52)){
                pBmuData->bl_isWaterVersion = true;
            }else

            break;

        case 0x10: // 单体电压信息
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x1F:{
            uint16_t offset_id = (value_type - 0x10) * 4U;
            uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 4);
            for (uint8_t i = 0; i < loop; i++) {
                if (i + offset_id >= SYS_MAX_BMU_CellNum) break;
                pBmuData->d_Ucell[i + offset_id] = pu8ToU16(&CanPacket.u8Data[2 * i]) / 1000.0;
            };
        } break;
        case 0x28: // 电池包温度信息
        case 0x29:
        case 0x2A:
        case 0x2B:
        case 0x2C:
        case 0x2D:
        case 0x2E:
        case 0x2F:
        case 0x30:
        case 0x31:
        case 0x32:
        case 0x33:
        case 0x34:
        case 0x35:
        case 0x36:
        case 0x37: {
            uint16_t offset_id = (value_type - 0x28) * 4U;
            uint16_t loop = MIN(SYS_MAX_BMU_PackTNum - offset_id, 4);
                for (uint8_t i = 0; i < loop; i++) {
                    pBmuData->d_Tcell[i + offset_id] = (pu8ToU16(&CanPacket.u8Data[2*i])-500) / 10.0;
                };
            } break;
        case 0x40:  // 单体均衡状态
            pBmuData->u64_BalanceStatus = pu8ToU64(CanPacket.u8Data);
            if(BMUPRO(PRO_A_PAR_64))
            {
                pBmuData->A_BlcInfo.u8_DisChlN = 0;
                int chgSum = 0;
                for(int idx = 0; idx < 64; idx++)
                {
                    chgSum += (pBmuData->u64_BalanceStatus>>idx)&0x01;
                }
                pBmuData->A_BlcInfo.u8_ChgChlN = chgSum;
            }
            break;
        case 0x41: {  // 电压采样线束状态
            uint64_t status = pu8ToU64(CanPacket.u8Data);           
            if(BMUPRO(PRO_A_MOS_64) || BMUPRO(PRO_A_PAR_64)){
                pBmuData->u64_OpenLineCH = status & 0xFFFFFFFFFFFFFFFF;
            }else{
                pBmuData->u64_OpenLineCH = status & 0x00FFFFFFFFFFFFFF;
                pBmuData->u8_OpenLineCH = CanPacket.u8Data[0];
            }
        } break;
        case 0x42:  // BMU 版本号
            memcpy(&pBmuData->u8_BMUVerInfor[0],&CanPacket.u8Data[0],8);
            break;
        case 0x43:  // BMU 条码信息
            memcpy(&pBmuData->u8_BMU_BarCode[0],&CanPacket.u8Data[0],8);
            break;
        case 0x44:  // BMU Boot版本信息
            memcpy(&pBmuData->u8_BMU_BOOTVer[0],&CanPacket.u8Data[0],8);
            break;
        case 0x50: // 电池充电容量信息
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0x56:
        case 0x57:
        case 0x58:
        case 0x59:
        case 0x5A:
        case 0x5B:
        case 0x5C:
        case 0x5D:
        case 0x5E:
        case 0x5F: {
            uint16_t offset_id = (value_type - 0x50) * 4U;
            uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 4);
                for (uint8_t i = 0; i < loop; i++) {
                    pBmuData->u16_ChgCcell[i + offset_id] = pu8ToU16(&CanPacket.u8Data[2*i]);
                };
            } break;
        case 0x70: // 电池放电容量信息
        case 0x71:
        case 0x72:
        case 0x73:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x7D:
        case 0x7E:
        case 0x7F: {
            uint16_t offset_id = (value_type - 0x70) * 4U;
            uint16_t loop = MIN(SYS_MAX_BMU_CellNum - offset_id, 4);
                for (uint8_t i = 0; i < loop; i++) {
                    pBmuData->u16_DisCcell[i + offset_id] = pu8ToU16(&CanPacket.u8Data[2*i]);
                };
            } break;
        case 0x80:
        case 0x81:
        case 0x82:
        case 0x83:
        case 0x84:
        case 0x85:
        case 0x86:
        case 0x87:
            if(BMUPRO(PRO_A_PAR_64))
            {
                uint8_t group = value_type - 0x80;
                for(int i = 0; i < 8 && group*8 + i < pBmuData->u8_NcellU; i++)
                {
                    pBmuData->d_BalanceCur[group*8 + i] = (CanPacket.u8Data[i]-100) / 10.0;                     //通道16均衡电流
                }
                pBmuData->bl_isWaterVersion = false;
            }
            break;

        #if ENABLE_DEBUG_CMD
        case 0xA0: {  //
            //调试信息 均衡阶段信息
            if(BMUPRO(PRO_A_MOS_52)){
                uint64_t status = pu8ToU64(CanPacket.u8Data);
                pBmuData->u64_BalStep = status;
            }
        }break;
        case 0xA1:{
            //调试信息 均衡告警信息
            if(BMUPRO(PRO_A_MOS_52)){
                uint64_t status = pu8ToU64(CanPacket.u8Data);
                pBmuData->u64_BalAlert = status;
            }
        }break;
        #endif
        default:
            break;
    }

    if((value_type & 0xF8) == 0xE0)//E0 E1 E2 E3 E4 E5 E6 E7
    {
        debugRWWidget->dealReceiveMsg(value_type,msg.data);
    }
    return false;
}

void bmuDebug::ReNewBalOverView(WM_BMU_DATA_T &bmu_data)
{

    QMap<int,QStringList> balInfor;
    //bmu_data.u64_BalAlert = 0x0004000400040004;
    //bmu_data.u64_BalanceStatus = 0x0004000400040004;
    for (int row = 0; row < bmu_data.u8_NcellU; ++row) {
        int index = -1;
        // 显示状态
        QStringList status;

        // 显示均衡电流
        if ((bmu_data.u64_BalanceStatus >> row) & 0x01) {
            if(bmu_data.bl_isWaterVersion){
                index = row;
                status<<tr("均衡")+QString::number(bmu_data.d_BalanceCurWater[row/(bmu_data.u8_NcellU/SYS_Modules_WATER)],'f',1)+" A" ;
            }else{
                index = -1;
                status<<tr("均衡")+QString::number(bmu_data.d_BalanceCur[row],'f',1) + " A" ;
            }

        }

        if(index != -1){
            QStringList row_data;
            QString str = "";
            // 显示单体序号
            switch (index/(bmu_data.u8_NcellU/SYS_Modules_WATER)) {
            case 0:
                str = " A_" + QString::number(index%(bmu_data.u8_NcellU/SYS_Modules_WATER)+1);
                break;
            case 1:
                str = " B_" + QString::number(index%(bmu_data.u8_NcellU/SYS_Modules_WATER)+1);
                break;
            case 2:
                str = " C_" + QString::number(index%(bmu_data.u8_NcellU/SYS_Modules_WATER)+1);
                break;
            case 3:
                str = " D_" + QString::number(index%(bmu_data.u8_NcellU/SYS_Modules_WATER)+1);
                break;
            default:
                break;
            }
            row_data << QString::number(index+1).rightJustified(2,'0') + str;
            // 显示单体电压
            row_data << QString::number(bmu_data.d_Ucell[index],'f',3);
            // 显示单体极差
            row_data << QString::number(bmu_data.UcellDiff[index]);
            // 显示均衡告警
            row_data << "";
            // 显示放电容量，充电容量
            row_data << QString::number(bmu_data.u16_DisCcell[index]);
            row_data << QString::number(bmu_data.u16_ChgCcell[index]);
            // 显示均衡状态
            row_data << status.join(",");
            balInfor.insert(index,row_data);
        }
    }

    if(this->bl_ReNewBalOverViewPause == FALSE){

        ui->tw_BalOverView->clearContents();
        for (int r = 0; r < balInfor.count(); ++r) {
            for (int c = 0; c < ui->tw_BalOverView->columnCount(); ++c) {
                QTableWidgetItem *wItem = new QTableWidgetItem(balInfor.values()[r][c]);
                ui->tw_BalOverView->setItem(balInfor.keys().at(r)/(bmu_data.u8_NcellU/SYS_Modules_WATER),c,wItem);
            }
            BalAlarmChlLog[r] = balInfor.keys().at(r);

        }

        for (int r = 0; r < 4; ++r) {
            uint8_t alert = (uint8_t)((bmu_data.u64_BalAlert>>(r*16))&0x00FF);
            QString alert_data;
            if( alert != 0){
                alert_data = "0x"+QString::number(alert,16).rightJustified(2,'0');
            }else{
                alert_data = "";
            }
            QTableWidgetItem *wItem = new QTableWidgetItem(alert_data);
            wItem->setForeground(QBrush(Qt::red));
            ui->tw_BalOverView->setItem(r,3,wItem);
        }
    }

    // 如果有告警则不刷新后面来的数据,除非手动清除
    if(bmu_data.u64_BalAlert != 0)
    {
        qWarning()<<tr("均衡发生故障时间-------------：{%1}").arg(QTime::currentTime().toString());
        qWarning()<<"bmu_data.u64_BalAlert"<<QString::number(bmu_data.u64_BalAlert,16);
        qWarning()<<"bmu_data.u64_BalStep"<<QString::number(bmu_data.u64_BalStep,16);
    }
    for (int k = 0; k < 4; ++k) {
        uint16_t alert = (bmu_data.u64_BalAlert>>(k*16))&0x01FF;
        if(alert == 0)continue;
        switch (k) {
        case 0:
            qWarning()<<tr("当前正在均衡的通道为%1_A%2：").arg(BalAlarmChlLog[0]+1).arg(BalAlarmChlLog[0]%(bmu_data.u8_NcellU/SYS_Modules_WATER)+1);
            qWarning()<<tr("模块A产生了以下告警信息：")<<ConverBitToInfortring_WM(BalAlertStr,bmu_data.u64_BalAlert,0,9,true);
            qWarning()<<tr("模块A未执行以下过程：")<<ConverBitToInfortring_WM(BalStepStr,bmu_data.u64_BalStep,0,16,false);
            break;
        case 1:
            qWarning()<<tr("当前正在均衡的通道为%1_B%2：").arg(BalAlarmChlLog[1]+1).arg(BalAlarmChlLog[1]%(bmu_data.u8_NcellU/SYS_Modules_WATER)+1);
            qWarning()<<tr("模块B产生了以下告警信息：")<<ConverBitToInfortring_WM(BalAlertStr,bmu_data.u64_BalAlert,16,9,true);
            qWarning()<<tr("模块B未执行以下过程：")<<ConverBitToInfortring_WM(BalStepStr,bmu_data.u64_BalStep,16,16,false);
            break;
        case 2:
            qWarning()<<tr("当前正在均衡的通道为%1_C%2：").arg(BalAlarmChlLog[2]+1).arg(BalAlarmChlLog[2]%(bmu_data.u8_NcellU/SYS_Modules_WATER)+1);
            qWarning()<<tr("模块C产生了以下告警信息：")<<ConverBitToInfortring_WM(BalAlertStr,bmu_data.u64_BalAlert,32,9,true);
            qWarning()<<tr("模块C未执行以下过程：")<<ConverBitToInfortring_WM(BalStepStr,bmu_data.u64_BalStep,32,16,false);
            break;
        case 3:
            qWarning()<<tr("当前正在均衡的通道为%1_D%2：").arg(BalAlarmChlLog[3]+1).arg(BalAlarmChlLog[3]%(bmu_data.u8_NcellU/SYS_Modules_WATER)+1);
            qWarning()<<tr("模块D产生了以下告警信息：")<<ConverBitToInfortring_WM(BalAlertStr,bmu_data.u64_BalAlert,48,9,true);
            qWarning()<<tr("模块D未执行以下过程：")<<ConverBitToInfortring_WM(BalStepStr,bmu_data.u64_BalStep,48,16,false);
            break;
        default:
            break;
        }
    }
//    if(bmu_data.u64_BalAlert != 0){
//        //this->bl_ReNewBalOverViewPause = TRUE;
//        //qWarning()<< tr("出现均衡告警，暂停刷新均衡告警信息，bmu_data.u64_BalAlert = 0x%1").arg(bmu_data.u64_BalAlert,16,16,QChar('0'));
//        qWarning()<<tr("均衡发生故障时间-------------：{%1}").arg(QTime::currentTime().toString());
//        qWarning()<<tr("当前正在均衡的通道为：")<<balInfor.values();
//        qWarning()<<"bmu_data.u64_BalAlert"<<QString::number(bmu_data.u64_BalAlert,16);
//        qWarning()<<tr("模块A产生了以下告警信息：")<<ConverBitToInfortring_WM(BalAlertStr,bmu_data.u64_BalAlert,0,8,true);
//        qWarning()<<tr("模块B产生了以下告警信息：")<<ConverBitToInfortring_WM(BalAlertStr,bmu_data.u64_BalAlert,16,8,true);
//        qWarning()<<tr("模块C产生了以下告警信息：")<<ConverBitToInfortring_WM(BalAlertStr,bmu_data.u64_BalAlert,32,8,true);
//        qWarning()<<tr("模块D产生了以下告警信息：")<<ConverBitToInfortring_WM(BalAlertStr,bmu_data.u64_BalAlert,48,8,true);
//        qWarning()<<tr("此均衡过程中：");
//        qWarning()<<"bmu_data.u64_BalStep"<<QString::number(bmu_data.u64_BalStep,16);
//        qWarning()<<tr("模块A未执行以下过程：")<<ConverBitToInfortring_WM(BalStepStr,bmu_data.u64_BalStep,0,16,false);
//        qWarning()<<tr("模块B未执行以下过程：")<<ConverBitToInfortring_WM(BalStepStr,bmu_data.u64_BalStep,16,16,false);
//        qWarning()<<tr("模块C未执行以下过程：")<<ConverBitToInfortring_WM(BalStepStr,bmu_data.u64_BalStep,32,16,false);
//        qWarning()<<tr("模块D未执行以下过程：")<<ConverBitToInfortring_WM(BalStepStr,bmu_data.u64_BalStep,48,16,false);
//    }
}


/**
 * @brief 广播获取拨码及地址
 * @param addrs
 * @return
 */
int bmuDebug::get_all_addr() {

    emit AskClearAddrMap();

    BmuInfor.GetALLAddrFlag = true;
    can_message_t msg;
    msg.id = gen_request(0, 0);
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = 0x3F;
    msg.data[1] = 0xE0;
    qDebug() << "get all addr";
    m_mutex.lock();
    WriteCANMes(msg);
    m_mutex.unlock();
    return 0;
}
/**
 * @brief 获取目标板 版本号字串
 * @param addr
 * @return
 */
//QString bmuDebug::sendGetVersionAsk(uint8_t addr) {
//    QString version;
//    uint16_t command = (BMSP_MSGTYPE_BYTE_READ << 12) | BMSP_VALUE_BMU_VERSION;
//    can_message_t msg;
//    msg.id = gen_request(addr, 1);
//    msg.dlc = 8;
//    msg.RTR = 0;
//    msg.IDE = 1;
//    memset(msg.data, 0, msg.dlc);
//    msg.data[0] = (command >> 8) & 0xFF;
//    msg.data[1] = command & 0xFF;

//    m_mutex.lock();
//    if (m_can->Write(msg) == STATUS_OK) {
//#if 0
//        do {
//            // 读数据，直到失败才返回
//            if (m_can->Read(msg, 500) == 1) {
//                Packet_Typedef CanPacket;
//                dv_BMSProtocol.packet_unpack(&msg, &CanPacket);
//                if (CanPacket.u16ValueType == BMSP_VALUE_BMU_VERSION) {
//                    uint32_t ver = pu8ToU32(&CanPacket.u8Data[2]);

//                    version =
//                        QString("%1,%2").arg(QString::number(pu8ToU16(&CanPacket.u8Data[0]), 16).toUpper()).arg(myHelper::IntegerToHexString(ver).toUpper());
//                }
//            }
//            if (m_can->GetBufferLen() > 0) continue;
//            break;  // 处理完毕退出循环
//        } while (1);
//#endif
//    }
//    m_mutex.unlock();
//    return version;
//}

void bmuDebug::SetCurrentBoardID(QString id)
{
    ui->canDstAddr->setCurrentText(id);
}

void bmuDebug::EnableAutoSend(bool arg)
{
    ui->poll->setChecked(arg);
}

/**
 * @brief 发送按字节读操作命令
 * @param addr:目标地址 ValueType：值类型 ptp:是否点对点，默认1点对点
 * @return 0：发送失败 1：发送成功
 */
bool bmuDebug::sendReadForByteCMD(uint8_t addr,uint16_t ValueType,bool ptp)
{
    bool result = false;
    uint16_t command = (BMSP_MSGTYPE_BYTE_READ << 12) | ValueType;
    can_message_t msg;
    msg.id = gen_request(addr, ptp);
    msg.dlc = 8;
    msg.RTR = 0;
    msg.IDE = 1;
    memset(msg.data, 0, msg.dlc);
    msg.data[0] = (command >> 8) & 0xFF;
    msg.data[1] = command & 0xFF;

    m_mutex.lock();

    result = (WriteCANMes(msg) == STATUS_OK)?(true):(false);
    m_mutex.unlock();
    return result;
}

/**
 * @brief 收到条形码信息后，进行解析
 * @param arg[]:条形码2字节参数数组，len:数组长度
 * @return
 */
void bmuDebug::ParseBarCode(uint16_t arg[],uint16_t len)
{
    if(len>3)return;

    uint16_t num = arg[0];
    uint16_t date = arg[1];
    uint16_t year = (uint16_t)((date>>12)&0x000F);
    if(year == 10)
    {
        year = 2019;
    }
    else
    {
        year += 2020;
    }
    uint8_t mon = (uint8_t)((date>>8)&0x000F);
    uint8_t day = (uint8_t)(date&0x00FF);
    uint16_t serial = arg[2];


    statusBarText =
            tr("编码:03.02.%1 日期:%2.%3.%4 生产序号:%5").arg(QString::number(num).rightJustified(4,'0'))
                                                           .arg(QString::number(year).rightJustified(4,'0'))
                                                            .arg(QString::number(mon).rightJustified(2,'0'))
                                                            .arg(QString::number(day).rightJustified(2,'0'))
                                                            .arg(QString::number(serial).rightJustified(5,'0'));
}


void bmuDebug::menuClicked() {
    QAction* act = (QAction*)sender();
    qDebug() << act->objectName();
    if (act->text() == tr("重置配置参数")) {
        if (myHelper::ShowMessageBoxQuesion(tr("是否")+ act->text()) == QDialog::Accepted)
        {
            if (BMUPRO_IS_V2()) {
                uint16_t value[4] = {0xAA55, 0, 0, 0};
                doCommandV2_0(value, 0xB4, PTPFlag,0xD0);
            } else if (BMUPRO_IS_V1()) {
                uint16_t value[4] = {0x2308, 0xAA55, 0, 0};
                doCommand(value, 1);
            }
        }
    }else if (act->text() == tr("重置均衡参数")) {
        if (myHelper::ShowMessageBoxQuesion(tr("是否")+ act->text()) == QDialog::Accepted)
        {
            if (BMUPRO_IS_V2()) {
                uint16_t value[4] = {0xAA55, 0, 0, 0};
                doCommandV2_0(value, 0xB6, PTPFlag,0xD0);
            } else if (BMUPRO_IS_V1()) {
                uint16_t value[4] = {0x2309, 0xAA55, 0, 0};
                doCommand(value, 1);
            }
        }

    }else if (act->text() == tr("重置校准参数")) {
        if (myHelper::ShowMessageBoxQuesion(tr("是否")+ act->text()) == QDialog::Accepted) {
            if (BMUPRO_IS_V2()) {
                uint16_t value[4] = {0xAA55, 0, 0, 0};
                doCommandV2_0(value, 0xB5, PTPFlag,0xD0);
            } else if (BMUPRO_IS_V1()) {
                uint16_t value[4] = {0x230A, 0xAA55, 0, 0};
                doCommand(value, PTPFlag);
            }
        }
    }else if (act->text() == tr("重置运行参数")) {
        if (myHelper::ShowMessageBoxQuesion(tr("是否") + act->text()) == QDialog::Accepted)
        {
            if (BMUPRO_IS_V1()) {

                uint16_t value[4] = {0x230B, 0xAA55, 0, 0};
                doCommand(value, PTPFlag);

            } else if(BMUPRO_IS_V2())
            {
                uint16_t value[4] = {0xAA55, 0, 0, 0};
                doCommandV2_0(value, 0xC0, PTPFlag,0xD0);
            }
        }
    }else if (act->objectName() == "fan_on") {
        if(BMUPRO(PRO_AP_MOS_16)){
            bool ok;
            QString v = myHelper::showInputBox(tr("设置风扇PWM波值(0-100)"), ok);
            if (ok) {
                bool result;
                uint16_t value[4] = {0x0000, 0, 0x55, 0};
                uint16_t Iset = qRound(ui->dISet->value() * 10);
                value[1] = Iset;
                value[3] = v.toInt(&result);
                if(result == false || value[3]<0 || value[3] >100){
                    myHelper::ShowMessageBoxError(tr("风扇PWM波值设置异常"),tr("错误"));
                }else{
                    doCommand(value, 1);
                }
            }
        }else if(BMUPRO(PRO_A_PAR_16)){
            bool ok;
            QString v = myHelper::showInputBox(tr("设置风扇PWM波值(0-100)"), ok);
            if (ok) {
                bool result;
                int temp;
                temp = v.toInt(&result);
                if(result == false || temp<0 || temp >100){
                    myHelper::ShowMessageBoxError(tr("风扇PWM波值设置异常"),tr("错误"));
                }else{
                    fanStatus.status = 0x55;
                    fanStatus.pwmValue = (uint8_t)temp;
                    SendCANAskDataForOnce();
                }
            }
        }
    }else if (act->objectName() == "fan_off") {
        if(BMUPRO(PRO_AP_MOS_16)){
            if (myHelper::ShowMessageBoxQuesion(tr("是否") + act->text()) == QDialog::Accepted) {
                uint16_t value[4] = {0x0000, 0, 0x44, 0};
                uint16_t Iset = qRound(ui->dISet->value() * 10);
                value[1] = Iset;
                doCommand(value, 1);
            }
        }else if(BMUPRO(PRO_A_PAR_16)){
            fanStatus.status = 0x44;
            SendCANAskDataForOnce();
        }
    }else if (act->objectName() == "fan_noAction") {
        if(BMUPRO(PRO_A_PAR_16)){
            fanStatus.status = 0x00;
            SendCANAskDataForOnce();
        }
    }else if (act->objectName() == "BalanceAuto") {
        uint16_t value[4] = {0, 0, 0, 0};
        doCommandV2_0(value, 0xAA, PTPFlag, 0xD1);
    }else if (act->objectName() == "BalanceStop") {
        uint16_t value[4] = {0, 0, 0, 0};
        doCommandV2_0(value, 0x00, PTPFlag, 0xD1);
    } else if (act->objectName() == "BalanceForce") {
        uint64_t mode = this->bmuModel->getChecked();
        uint16_t value[4] = {(uint16_t)(mode >> 40 & 0xFFFF), (uint16_t)(mode >> 24 & 0xFFFF), (uint16_t)(mode >> 8 & 0xFFFF), (uint16_t)(mode & 0xFF)};
        doCommandV2_0(value, 0x55, PTPFlag, 0xD1);
    }else if(act->objectName() == "sleep")
    {      
        if (BMUPRO_IS_V1()) {
            uint16_t value[4] = {0x2204, 0xAA55, 0, 0};
            doCommand(value, 1);
        }
        else if (BMUPRO_IS_V2()) {
            uint16_t value[4] = {0xAA55, 0, 0, 0};
            //仅广播写
            doCommandV2_0(value, 0xA2, 0,0xD0);
        }
    }else if(act->objectName() == "wakeUp")
    {       
        if (BMUPRO_IS_V1())
        {
            uint16_t value[4] = {0x2204, 0x55AA, 0, 0};
            doCommand(value, 1);
        }
        else if (BMUPRO_IS_V2())
        {
            uint16_t value[4] = {0x55AA, 0, 0, 0};
            // 仅广播写
            doCommandV2_0(value, 0xA2, 0,0xD0);
        }
    }else if(act->objectName() == "reboot")
    {       
        if (BMUPRO_IS_V1())
        {
            uint16_t value[4] = {0x2FAA, 0xAA55, 0, 0};
            doCommand(value, 1);
        }
        else if (BMUPRO_IS_V2())
        {
            uint16_t value[4] = {0xAA55, 0, 0, 0};
            // 仅广播写
            doCommandV2_0(value, 0xA3, 0,0xD0);
        }
    }else if(act->objectName() == "boma_locok")
    {
        if (BMUPRO(PRO_AP_MOS_16))
        {
            uint16_t value[4] = {0x2205, 0xEEAA, 0, 0};
            doCommand(value, 0);
        }
        else if(BMUPRO(PRO_A_PAR_16))
        {
            uint16_t value[4] = {0xEEAA, 0, 0, 0};
            // 仅广播写
            doCommandV2_0(value, 0xA6, 0,0xD0);
        }
    }else if(act->objectName() == "boma_unlocok")
    {
        if (BMUPRO(PRO_AP_MOS_16))
        {
            uint16_t value[4] = {0x2205, 0xEE55, 0, 0};
            doCommand(value, 0);
        }
        else if(BMUPRO(PRO_A_PAR_16))
        {
            uint16_t value[4] = {0xEE55, 0, 0, 0};
            // 仅广播写
            doCommandV2_0(value, 0xA6, 0,0xD0);
        }
    }else if( act->objectName() == "adj_Ucell" )
    {
        if(BMUPRO_IS_V1())
        {
            bool ok;
            QString v = myHelper::showInputBox(tr("设置标准电压值0.0V"), ok);
            if (ok)
            {
                uint16_t cmd = v.toDouble(&ok) * 1000;
                if (ok)
                {
                    uint16_t value[4] = {0x2306, cmd, 0, 0};
                    doCommand(value, 1);
                }
            }
        }
        else if(BMUPRO_IS_V2())
        {
            bool ok;
            QString v = myHelper::showInputBox(tr("设置标准电压值0.0V"), ok);
            if (ok)
            {
                uint16_t cmd = v.toDouble(&ok) * 1000;
                if (ok)
                {
                    uint16_t value[4] = {0xAA55, cmd, 0, 0};
                    // 仅点对点
                    doCommandV2_0(value, 0xB2, 1,0xD0);
                }
            }
        }
    }
    else if(act->objectName() == "adj_PackTemp")
    {
        if(BMUPRO_IS_V1())
        {
            bool ok;
            QString v = myHelper::showInputBox(tr("设置标准温度值0.0℃"), ok);
            if (ok) {
                uint16_t cmd = v.toDouble(&ok)*10 + 500;
                if (ok) {
                    uint16_t value[4] = {0x2307, cmd, 0, 0};
                    doCommand(value, 1);
                }
            }
        }
        else if(BMUPRO_IS_V2())
        {
            bool ok;
            QString v = myHelper::showInputBox(tr("设置标准温度值0.0℃"), ok);
            if (ok) {
                uint16_t cmd = v.toDouble(&ok)*10 + 500;
                if (ok) {
                    uint16_t value[4] = {0xAA55, cmd, 0, 0};
                    // 仅点对点
                    doCommandV2_0(value, 0xB3, 1,0xD0);
                }
            }
        }
    }
    else if(act->objectName() == "adj_24V_Volt")
    {
        if(BMUPRO_IS_V1())
        {
            bool ok;
            QString v = myHelper::showInputBox(tr("设置母线电压值(mV)"), ok);
            if (ok)
            {
                uint16_t cmd = v.toUInt(&ok);
                if (ok)
                {
                    uint16_t value[4] = {0x2300, cmd, 0, 0};
                    doCommand(value, 1);
                }
            }
        }
        else if(BMUPRO_IS_V2())
        {
            bool ok;
            QString v = myHelper::showInputBox(tr("设置24V母线电压值(mV)(18000-30000mV)48V母线电压值(mV)(42000-54000mV)"), ok);
            if (ok)
            {
                uint16_t cmd = v.toUInt(&ok);
                if (ok)
                {
                    uint16_t value[4] = {cmd,0, 0, 0};
                    // 仅点对点
                    doCommandV2_0(value, 0xC2, 1,0xD0);
                }
            }
        }
    }
    else if(act->objectName() == "adj_24V_IZero")
    {
        if(BMUPRO_IS_V1())
        {
            bool ok;
            QString v = myHelper::showInputBox(tr("设置母线电流零点值"), ok);
            if (ok) {
                uint16_t cmd = v.toUInt(&ok);
                if (ok) {
                    uint16_t value[4] = {0x2302, cmd, 0, 0};
                    doCommand(value, 1);
                }
            }
        }
        else if(BMUPRO_IS_V2())
        {
            bool ok;
            //QString v = myHelper::showInputBox(tr("设置母线电流零点值"), ok);
            QString v = "1250";// 协议里固定为1250
            ok = true;
            if (ok) {
                uint16_t cmd = v.toUInt(&ok);
                if (ok)
                {
                    uint16_t value[4] = {cmd,0, 0, 0};
                    // 仅点对点
                    doCommandV2_0(value, 0xC4, 1,0xD0);
                }
            }
        }
    }
    else if(act->objectName() == "adj_24V_IPlus")
    {
        if(BMUPRO_IS_V1())
        {
            bool ok;
            QString v = myHelper::showInputBox(tr("设置母线电流正向值"), ok);
            if (ok) {
                uint16_t cmd = v.toUInt(&ok);
                if (ok) {
                    uint16_t value[4] = {0x2303, cmd, 0, 0};
                    doCommand(value, 1);
                }
            }
        }
        else if(BMUPRO_IS_V2())
        {
            bool ok;
            QString v = myHelper::showInputBox(tr("设置母线电流正向值(1250-2000)"), ok);
            if (ok) {
                uint16_t cmd = v.toUInt(&ok);
                if (ok)
                {
                    uint16_t value[4] = {cmd,0, 0, 0};
                    // 仅点对点
                    doCommandV2_0(value, 0xC5, 1,0xD0);
                }
            }
        }
    }
    else if(act->objectName() == "adj_24V_IMinus")
    {
        if(BMUPRO_IS_V1())
        {
            bool ok;
            QString v = myHelper::showInputBox(tr("设置母线电流负向值"), ok);
            if (ok) {
                uint16_t cmd = v.toUInt(&ok);
                if (ok) {
                    uint16_t value[4] = {0x2304, cmd, 0, 0};
                    doCommand(value, 1);
                }
            }
        }
        else if(BMUPRO_IS_V2())
        {
            bool ok;
            QString v = myHelper::showInputBox(tr("设置母线电流负向值(500-1250)"), ok);
            if (ok) {
                uint16_t cmd = v.toUInt(&ok);
                if (ok)
                {
                    uint16_t value[4] = {cmd,0, 0, 0};
                    // 仅点对点
                    doCommandV2_0(value, 0xC6, 1,0xD0);
                }
            }
        }
    }
    else if (act->objectName() == "adj_DC_DC_Volt")
    {
        if(BMUPRO_IS_V1())
        {
            bool ok;
            QString v = myHelper::showInputBox(tr("设置DCDC电压值(mV)"), ok);
            if (ok)
            {
                uint16_t cmd = v.toUInt(&ok);
                if (ok)
                {
                    uint16_t value[4] = {0x2301, cmd, 0, 0};
                    doCommand(value, 1);
                }
            }
        }
        else if(BMUPRO_IS_V2())
        {
            bool ok;
            QString v = myHelper::showInputBox(tr("校准DCDC电压值(mV)"), ok);
            if (ok)
            {
                uint16_t cmd = v.toUInt(&ok);
                if (ok)
                {
                    uint16_t value[4] = {cmd,0, 0, 0};
                    // 仅点对点
                    doCommandV2_0(value, 0xC3, 1,0xD0);
                }
            }
        }
    }
    else if (act->objectName() == "adj_DC_DC_I")
    {
        if(BMUPRO_IS_V1())
        {
            bool ok;
            QString v = myHelper::showInputBox(tr("设置DC电流零点值"), ok);
            if (ok) {
                uint16_t cmd = v.toUInt(&ok);
                if (ok) {
                    uint16_t value[4] = {0x2305, cmd, 0, 0};
                    doCommand(value, 1);
                }
            }
        }
        else if(BMUPRO_IS_V2())
        {
            bool ok;
            //QString v = myHelper::showInputBox(tr("设置DC电流零点值"), ok);
            ok = true;
            QString v = "0";
            if (ok)
            {
                uint16_t cmd = v.toUInt(&ok);
                if (ok)
                {
                    uint16_t value[4] = {cmd,0, 0, 0};
                    // 仅点对点
                    doCommandV2_0(value, 0xC7, 1,0xD0);
                }
            }
        }
    }
    else if(act->objectName() == "read_BarCode")
    {
        if(BMUPRO_IS_V1())
        {
            ui->statusBar->setText("");
            sendReadForByteCMD(ui->canDstAddr->currentData().toUInt(),BMSP_VALUE_BMU_BARCODE,0x01);
            statusBarMulChl = ch_BarCode;
        }
        else if(BMUPRO_IS_V2())
        {
            memset(m_bmu_data_WM.u8_BMU_BarCode,0,sizeof(m_bmu_data_WM.u8_BMU_BarCode));
            bmu_REQ_flag.barCodeFlag = true;
            statusBarMulChl = ch_BarCode;
            SendCANAskDataForOnce();
        }
    }
    else if(act->objectName() == "write_BarCode")
    {
        bool ok;
        QString v = myHelper::showInputBox(tr("输入条形码"), ok);

        if(BMUPRO_IS_V1())
        {
            if (ok)
            {
                if(v.isEmpty() == true || v.length() != 21)
                {
                    myHelper::ShowMessageBoxQuesion(tr("协议不支持当前条形码格式"));
                    return;
                }
                else
                {
                    writeBarCode(v);
                }
            }
        }
        else if(BMUPRO_IS_V2())
        {
            if (ok)
            {
                if(v.isEmpty() == true || v.length() != 21)
                {
                    myHelper::ShowMessageBoxQuesion(tr("协议不支持当前条形码格式"));
                    return;
                }
                else
                {
                    writeBarCode_WM(v);
                }
            }
        }
    }
}

void bmuDebug::pushButton_clicked() {
    QPushButton* btn = (QPushButton*)sender();

    if (btn->objectName() == "readID")
    {
        ui->statusBar->setText("");

        if (BMUPRO_IS_V1())
        {                      
            get_all_addr();
            statusBarMulChl = ch_Addr;
        }
        else if (BMUPRO_IS_V2())
        {
            //            uint16_t value[4] = {0, 0, 0, 0};
            //            doCommandV2_0(value, 0xC1, 0x0,0xFE);
            this->deal_msg("get_addr");
            statusBarMulChl = ch_Addr;
        }
    }
    else if (btn->objectName() == "readVer")
    {
        if(BMUPRO_IS_V1())
        {
            ui->statusBar->setText("");
            sendReadForByteCMD(ui->canDstAddr->currentData().toUInt(),BMSP_VALUE_BMU_VERSION,0x01);
            statusBarMulChl = ch_BMUVersion;
        }
        else if(BMUPRO_IS_V2())
        {
            memset(m_bmu_data_WM.u8_BMUVerInfor,0,sizeof(m_bmu_data_WM.u8_BMUVerInfor));
            statusBarMulChl = ch_BMUVersion;
            bmu_REQ_flag.bmuVersionFlag = true;
            SendCANAskDataForOnce();
        }
    }
    else if (btn->objectName() == "clearBalErr")
    {
        if(BMUPRO_IS_V1())
        {
            uint16_t value[4] = {0x2201, 0xAA55, 0, 0};
            doCommand(value, 1);
        }
        else if(BMUPRO_IS_V2())
        {
            uint16_t value[4] = {0xAA55, 0, 0, 0};
            doCommandV2_0(value, 0xC1, PTPFlag,0xD0);
        }
    }
    else if (btn->objectName() == "setNUcell") {
        bool ok;
        QString v = myHelper::showInputBox(tr("设置单体采样数量"), ok);
        if (ok)
        {
            uint16_t cmd = v.toUInt(&ok);
            if (ok) {

                if(BMUPRO(PRO_AP_MOS_16)){
                    uint16_t value[4] = {0x2207, cmd, 0, 0};
                    myHelper::SetAppValue("num_of_cell", cmd);
                    BMU_DATA_T* pBmuData = &m_bmu_data;
                    pBmuData->NcellU = cmd;
                    doCommand(value, 1);
                }
                else if(BMUPRO(PRO_A_MOS_52)){
                    if(cmd == 48 || cmd == 52){
                        uint8_t value[8] = {0xC9, 0x01, (uint8_t)cmd, 0, 0, 0, 0, 0};
                        doCommandV2_0(value, PTPFlag,0xD0);
                    }
                    else{
                        myHelper::ShowMessageBoxError(tr("只支持48串与52串"),tr("参数配置错误"));
                    }
                }
                else if(BMUPRO(PRO_A_PAR_64)){
                    if(cmd == 48 || cmd == 52|| cmd == 64){
                        uint8_t value[8] = {0xC9, 0x01, (uint8_t)cmd, 0, 0, 0, 0, 0};
                        doCommandV2_0(value, PTPFlag,0xD0);
                    }
                    else{
                        myHelper::ShowMessageBoxError(tr("只支持48串，52串，64串"),tr("参数配置错误"));
                    }
                }
                else if(BMUPRO(PRO_A_MOS_64))
                {
                    if(cmd == 48 || cmd == 52 || cmd == 64){
                        uint8_t value[8] = {0xC9, 0x01, (uint8_t)cmd, 0, 0, 0, 0, 0};
                        doCommandV2_0(value, PTPFlag,0xD0);
                    }
                    else{
                        myHelper::ShowMessageBoxError(tr("只支持48串，52串，64串"),tr("参数配置错误"));
                    }
                }
            }
        }
    }
    else if (btn->objectName() == "setNTcell") {
        bool ok;
        QString v = myHelper::showInputBox(tr("设置电池包温度数量"), ok);
        if (ok)
        {
            uint16_t cmd = v.toUInt(&ok);
            if (ok)
            {
                uint16_t value[4] = {0x2208, cmd, 0, 0};
                myHelper::SetAppValue("num_of_temp", cmd);
                BMU_DATA_T* pBmuData = &m_bmu_data;
                pBmuData->NcellT = cmd;
                doCommand(value, 1);
            }
        }
    }
    else if (btn->objectName() == "setBalance")
    {
        if(BMUPRO_IS_V1())
        {
            myHelper::ShowMessageBoxInfo(tr("此协议不支持此操作"));
        }
        else if(BMUPRO_IS_V2())
        {
            myHelper::ShowMessageBoxInfo(tr("此协议不支持此操作"));
            //uint16_t value[4] = {(uint16_t)(ui->dSetBanlanceU->value() * 1000), (uint16_t)(ui->dSetBanlanceUdiff->value()), (uint16_t)(ui->dSetBanlanceT->value()), 0};
            //doCommandV2_0(value, 0xB1, PTPFlag,0xD0);
        }
    }
    else if (btn->objectName() == "setAddr")
    {
        // 写地址 需点对点
        bool ok;

        QString v = myHelper::showInputBox(tr("设置当前连接BMU 地址(以右下显示识别码)"), ok);

        if (ok) {
            uint16_t cmd = v.toInt(&ok);
            if (ok)
            {
                uint8_t bmu_id = ui->canDstAddr->currentData().toUInt();
                uint16_t mcu_id = 0;
                emit AskMCUID(bmu_id,mcu_id);

                if(mcu_id)
                {
                    uint16_t value[4] = {mcu_id, (uint16_t)(cmd << 8), 0,0};
                    doCommandV2_0(value, 0xB7, 1,0xD0);
                }
                else
                {
                    myHelper::ShowMessageBoxInfo(tr("MCU_ID等于0，当前还未接收到此板卡主动上传的MCU_ID"));
                    qDebug()<<"bmu_id:"<<bmu_id;
                }
            }
        }
    }
    else if (btn->objectName() == "resetCal")
    {
        qDebug() << "clear max min diff ...";
        if(BMUPRO_IS_V1())
        {
            for (int i = 0; i < SYS_MAX_BMU_CellNum; i++) {
                m_bmu_data.UcellMax[i] = 0;
                m_bmu_data.UcellMin[i] = 0;
                m_bmu_data.UcellDiff[i] = 0;
            }
        }
        else if(BMUPRO_IS_V2())
        {
            for (int i = 0; i < SYS_MAX_BMU_CellNum; i++) {                          
                m_bmu_data_WM.UcellMax[i] = 0;
                m_bmu_data_WM.UcellMin[i] = 0;
                m_bmu_data_WM.UcellDiff[i] = 0;
            }
        }
        qDebug() << "clear balance alarm ...";
        balerr_status = 0;
        err_status = 0;
        err_status = 0;
        balerr_status = 0;
        bl_ReNewBalOverViewPause = FALSE;
    }
    else if (btn->objectName() == "readBootVer")
    {
        if(BMUPRO_IS_V1())
        {
            ui->statusBar->setText("");
            sendReadForByteCMD(ui->canDstAddr->currentData().toUInt(),BMSP_VALUE_BMU_BOOT_VERSION,0x01);
            statusBarMulChl = ch_BootVersion;
        }
        else if(BMUPRO_IS_V2())
        {
            memset(m_bmu_data_WM.u8_BMU_BOOTVer,0,sizeof(m_bmu_data_WM.u8_BMU_BOOTVer));
            bmu_REQ_flag.bmuBootVersionFlag = true;
            statusBarMulChl = ch_BootVersion;
            SendCANAskDataForOnce();
        }
    }
    else if(btn->objectName() == "pb_localIDSet")
    {
        localIDSetForm.setWindowTitle(tr("本机地址设定"));
        localIDSetForm.show();
    }
    else if(btn->objectName() == "pb_StartPBalance")
    {
        inputBalance->setWindowTitle(tr("主动/被动板卡均衡 -id:%1").arg(currentBMUID));
        inputBalance->setId(currentBMUID);
        inputBalance->setNcellU(16);
        inputBalance->open();
        inputBalance->activateWindow();
    }
    else if(btn->objectName() == "pb_StartPBalance_merge")
    {
        inputBalance_M->setWindowTitle(tr("并充板卡均衡 -id:%1").arg(currentBMUID));
        inputBalance_M->setNcellU(16);
        inputBalance_M->open();
        inputBalance_M->activateWindow();
    }
    else if(btn->objectName() == "pb_StartPBalance_water")
    {
        inputBalance_W->setWindowTitle(tr("液冷板卡均衡 -id:%1").arg(currentBMUID));
        inputBalance_W->setNcellU(m_bmu_data_WM.u8_NcellU);
        inputBalance_W->open();
        inputBalance_W->activateWindow();
    }
    else if(btn->objectName() == "pb_StartPBalance_waterPlus")
    {
        inputBalance_WP->setWindowTitle(tr("液冷PLUS板卡均衡 -id:%1").arg(currentBMUID));
        if(inputBalance_WP->setNcellU(m_bmu_data_WM.u8_NcellU))
        {
            inputBalance_WP->open();
            inputBalance_WP->activateWindow();
        }
        else
        {
            inputBalance_WP->close();
            myHelper::ShowMessageBoxError(tr("液冷并充的均衡逻辑较为特殊\n在接收到来自BMU的正确信息前无法开启均衡选择卡"));
        }

    }
    else if(btn->objectName() == "pb_debugRW")
    {
        debugRWWidget->setWindowTitle(tr("读写数据"));
        debugRWWidget->setWindowFlags(debugRWWidget->windowFlags() |Qt::Dialog);
        debugRWWidget->activateWindow();
        debugRWWidget->show();
    }
    else if(btn->objectName() == "pb_resolveStat")
    {
        resoveForm->setWindowTitle(tr("故障状态解析"));
        resoveForm->setWindowFlags(resoveForm->windowFlags() |Qt::Dialog);
        resoveForm->activateWindow();
        resoveForm->show();
    }
    #if ENABLE_DEBUG_CMD
    else if(btn->objectName() == "pb_ModuleA_CH_EN")
    {
        if(BMUPRO(PRO_A_MOS_52)||BMUPRO(PRO_A_MOS_64))
        {
            uint8_t value[8] = {0xC8,0x01};
            value[2] = 0x00;
            value[3] = (uint8_t)ui->sb_moduleA_balCH->value()-1;
            if(ui->pb_ModuleA_CH_EN->text() == tr("闭合"))
            {
                value[4] = 0x01;
                ui->pb_ModuleA_CH_EN->setText(tr("断开"));
                ui->pb_ModuleA_CH_EN->setStyleSheet("background-color:green");
                ui->sb_moduleA_balCH->setEnabled(false);
            }
            else
            {
                value[4] = 0x02;
                ui->pb_ModuleA_CH_EN->setText(tr("闭合"));
                ui->pb_ModuleA_CH_EN->setStyleSheet("background-color:white");
                ui->sb_moduleA_balCH->setEnabled(true);
            }
            doCommandV2_0(value, true,0xD0);
        }
    }
    else if(btn->objectName() == "pb_ModuleB_CH_EN")
    {
        if(BMUPRO(PRO_A_MOS_52)||BMUPRO(PRO_A_MOS_64))
        {
            uint8_t value[8] = {0xC8,0x01};
            value[2] = 0x01;
            value[3] = (uint8_t)ui->sb_moduleB_balCH->value()-1;
            if(ui->pb_ModuleB_CH_EN->text() == tr("闭合"))
            {
                value[4] = 0x01;
                ui->pb_ModuleB_CH_EN->setText(tr("断开"));
                ui->pb_ModuleB_CH_EN->setStyleSheet("background-color:green");
                ui->sb_moduleB_balCH->setEnabled(false);
            }
            else
            {
                value[4] = 0x02;
                ui->pb_ModuleB_CH_EN->setText(tr("闭合"));
                ui->pb_ModuleB_CH_EN->setStyleSheet("background-color:white");
                ui->sb_moduleB_balCH->setEnabled(true);
            }
            doCommandV2_0(value, true,0xD0);
        }
    }
    else if(btn->objectName() == "pb_ModuleC_CH_EN")
    {
        uint8_t value[8] = {0xC8,0x01};
        value[2] = 0x02;
        value[3] = (uint8_t)ui->sb_moduleC_balCH->value()-1;
        if(ui->pb_ModuleC_CH_EN->text() == tr("闭合"))
        {
            value[4] = 0x01;
            ui->pb_ModuleC_CH_EN->setText(tr("断开"));
            ui->pb_ModuleC_CH_EN->setStyleSheet("background-color:green");
            ui->sb_moduleC_balCH->setEnabled(false);
        }
        else
        {
            value[4] = 0x02;
            ui->pb_ModuleC_CH_EN->setText(tr("闭合"));
            ui->pb_ModuleC_CH_EN->setStyleSheet("background-color:white");
            ui->sb_moduleC_balCH->setEnabled(true);
        }
        doCommandV2_0(value, true,0xD0);
    }
    else if(btn->objectName() == "pb_ModuleD_CH_EN")
    {
        uint8_t value[8] = {0xC8,0x01};
        value[2] = 0x03;
        value[3] = (uint8_t)ui->sb_moduleD_balCH->value()-1;
        if(ui->pb_ModuleD_CH_EN->text() == tr("闭合"))
        {
            value[4] = 0x01;
            ui->pb_ModuleD_CH_EN->setText(tr("断开"));
            ui->pb_ModuleD_CH_EN->setStyleSheet("background-color:green");
            ui->sb_moduleD_balCH->setEnabled(false);
        }
        else
        {
            value[4] = 0x02;
            ui->pb_ModuleD_CH_EN->setText(tr("闭合"));
            ui->pb_ModuleD_CH_EN->setStyleSheet("background-color:white");
            ui->sb_moduleD_balCH->setEnabled(true);
        }
        doCommandV2_0(value, true,0xD0);
    }
    else if(btn->objectName() == "pb_ADDR_OUT")
    {
        uint8_t value[8] = {0xC8,0x02};
        if(ui->pb_ADDR_OUT->text() == tr("SET"))
        {
            value[2] = 0x01;
            ui->pb_ADDR_OUT->setText(tr("CLR"));
            ui->pb_ADDR_OUT->setStyleSheet("background-color:green");
        }
        else
        {
            value[2] = 0x02;
            ui->pb_ADDR_OUT->setText(tr("SET"));
            ui->pb_ADDR_OUT->setStyleSheet("background-color:white");
        }
        doCommandV2_0(value, true,0xD0);
    }
    else if(btn->objectName() == "pb_12V_HV")
    {
        uint8_t value[8] = {0xC8,0x03};
        if(ui->pb_12V_HV->text() == tr("SET"))
        {
            value[2] = 0x01;
            ui->pb_12V_HV->setText(tr("CLR"));
            ui->pb_12V_HV->setStyleSheet("background-color:green");
        }
        else
        {
            value[2] = 0x02;
            ui->pb_12V_HV->setText(tr("SET"));
            ui->pb_12V_HV->setStyleSheet("background-color:white");
        }
        doCommandV2_0(value, true,0xD0);
    }
    else if(btn->objectName() == "pb_5V_CAN")
    {
        uint8_t value[8] = {0xC8,0x04};
        if(ui->pb_5V_CAN->text() == tr("SET"))
        {
            value[2] = 0x01;
            ui->pb_5V_CAN->setText(tr("CLR"));
            ui->pb_5V_CAN->setStyleSheet("background-color:green");
        }
        else
        {
            value[2] = 0x02;
            ui->pb_5V_CAN->setText(tr("SET"));
            ui->pb_5V_CAN->setStyleSheet("background-color:white");
        }
        doCommandV2_0(value, true,0xD0);
    }
    else if(btn->objectName() == "pb_Extremum")
    {
        if(extremunmform==NULL)
        {
            extremunmform=new ExtremumForm(this);
            extremunmform->setWindowFlags(Qt::Window); // 设置窗口标志
            connect(extremunmform,&ExtremumForm::getData,this,&bmuDebug::sendData);
        }
        extremunmform->show();
    }
    #endif
}
void bmuDebug::writeBarCode(QString v)
{
    bool ok;
    // B03020077 22081600005
    uint16_t num = v.midRef(5,4).toUInt(&ok);
    uint16_t year = v.midRef(10,2).toUInt(&ok)+2000;
    uint16_t mon = v.midRef(12,2).toUInt(&ok);
    uint16_t day = v.midRef(14,2).toUInt(&ok);
    uint16_t serial = v.midRef(16,5).toUInt(&ok);
    //qDebug()<<"num:"<<v.mid(5,4)<<"year:"<<v.mid(10,2)<<"mon:"<<v.mid(12,2)<<"day:"<<v.mid(14,2)<<"serial:"<<v.mid(16,5);
    //qDebug()<<"num:"<<num<<"year:"<<year<<"mon:"<<mon<<"day:"<<day<<"serial:"<<serial;
    if (ok) {
        uint16_t value[4];

        if(num<1 || num > 9999)
        {
            myHelper::ShowMessageBoxQuesion(tr("编码流水号不在1-9999范围内"));
            return;
        }
        if(year<2019 || year > 2025)
        {
            myHelper::ShowMessageBoxQuesion(tr("年份不在2019-2025范围内"));
            return;
        }
        if(mon<1 || mon > 12)
        {
            myHelper::ShowMessageBoxQuesion(tr("月份不在1-12范围内"));
            return;
        }
        if(day<1 || day > 31)
        {
            myHelper::ShowMessageBoxQuesion(tr("年号不在1-31范围内"));
            return;
        }

        value[0] = 0x2160;

        value[1] = num;

        year = (year == 2019)?(0x0A):(year-2020);
        value[2] = (year<<12)|(mon<<8)|day;

        value[3] = serial;
        doCommand(value, 1);
    }
}

void bmuDebug::writeBarCode_WM(QString v)
{
    bool ok;
    // B03020077 22081600005
    uint16_t bigHv   = v.midRef(0,1).toUInt(&ok,16);    // 硬件大版本
    uint16_t smallHv = v.midRef(1,2).toUInt(&ok,10);    // 硬件小版本
    uint16_t pcbN  = v.midRef(3,2).toUInt(&ok,10);      // pcb编号
    uint16_t pcbn  = v.midRef(5,4).toUInt(&ok,10);      // pcb流水号
    uint16_t year = v.midRef(10,2).toUInt(&ok,10)+2000; // 年
    uint16_t mon = v.midRef(12,2).toUInt(&ok,10);       // 月
    uint16_t day = v.midRef(14,2).toUInt(&ok,10);       // 日
    uint16_t serial = v.midRef(16,5).toUInt(&ok);       // 生产流水号
    //qDebug()<<"num:"<<v.mid(5,4)<<"year:"<<v.mid(10,2)<<"mon:"<<v.mid(12,2)<<"day:"<<v.mid(14,2)<<"serial:"<<v.mid(16,5);
    //qDebug()<<"num:"<<num<<"year:"<<year<<"mon:"<<mon<<"day:"<<day<<"serial:"<<serial;
    if (ok) {
        uint16_t value[4];

        if(pcbN<1 || pcbN > 3)
        {
            myHelper::ShowMessageBoxQuesion(tr("编码大类不在1-3范围内"));
            return;
        }
        if(pcbn<1 || pcbn > 9999)
        {
            myHelper::ShowMessageBoxQuesion(tr("编码流水号不在1-9999范围内"));
            return;
        }
        if(year<2019 || year > 2025)
        {
            myHelper::ShowMessageBoxQuesion(tr("年份不在2019-2025范围内"));
            return;
        }
        if(mon<1 || mon > 12)
        {
            myHelper::ShowMessageBoxQuesion(tr("月份不在1-12范围内"));
            return;
        }
        if(day<1 || day > 31)
        {
            myHelper::ShowMessageBoxQuesion(tr("年号不在1-31范围内"));
            return;
        }

        value[0] = ((bigHv<<12)&0xF000)  |
                   ((smallHv<<4)&0x0FF0) |
                   ((pcbN)&0x000F)       ;

        value[1] = pcbn;

        year = (year == 2019)?(0x0A):(year-2020);
        value[2] = (year<<12)|(mon<<8)|day;

        value[3] = serial;
        // 仅点对点
        doCommandV2_0(value,1,0xD8);
    }
    else
    {
        myHelper::ShowMessageBoxError(tr("条码解析出错"),tr("条码异常"));
    }
}

void bmuDebug::on_tableView_customContextMenuRequested(const QPoint &pos)
{
    QMenu menu;
    QAction *import = menu.addAction(tr("导出"));
    connect(import, &QAction::triggered, [=](){
        tab_Export();
    });
    QAction *clear = menu.addAction(tr("刷新"));
    connect(clear, &QAction::triggered, [=](){
       memset(&m_bmu_data,0,sizeof(m_bmu_data));
       uint16_t val = myHelper::GetAppValue("num_of_cell", 16).toUInt();
       m_bmu_data.NcellU = val;
       val = myHelper::GetAppValue("num_of_temp", 6).toUInt();
       m_bmu_data.NcellT = val;
       memset(&m_bmu_data_WM,0,sizeof(m_bmu_data_WM));
    });
    can_proto_ver = ui->cbProtoVer->currentIndex();
    //液冷进行校准
    if(BMUPRO(PRO_A_MOS_52))
    {
        QAction *adjust = menu.addAction(tr("单体校准"));
        connect(adjust,&QAction::triggered,[=](){
            QModelIndex index;
            //将鼠标点击的位置转换为索引
            index=ui->tableView->indexAt(pos);
            index=ui->tableView->model()->index(index.row(),0);
            //获取第一列数据
            QVariant number;
            number=ui->tableView->model()->data(index);
            uint16_t data;
            data=(0xAA <<8 ) | (number.toUInt()-1);
            bool ok;
            QString v = myHelper::showInputBox(tr("设置%1号标准电压值0.0V").arg(number.toUInt()), ok);
            if (ok)
            {
                uint16_t cmd = v.toDouble(&ok) * 1000;
                uint16_t value[4] = {data, cmd, 0, 0};
                doCommandV2_0(value, 0xB2, 1,0xD0);
            }
        });
    }
    menu.addSeparator();
    menu.exec(QCursor::pos());
}

void bmuDebug::SendCANAskDataForOnce()
{
    can_message_t msg;

    if (BMUPRO(PRO_AP_MOS_16)) {
        msg.id = gen_id(0x60, 0xF0, ui->canDstAddr->currentData().toUInt(), 0, 0, 1);
        msg.dlc = 8;
        msg.RTR = 0;
        msg.IDE = 1;
        memset(msg.data, 0, msg.dlc);
        switch (SynthesizeCmdIndex) {
            case 0: {
                uint16_t Iset = qRound(ui->dISet->value() * 10);
                msg.data[2] = Iset >> 8;
                msg.data[3] = Iset & 0xFF;
            } break;
            case 1: {
                uint16_t Iset = qRound(ui->dISet->value() * 10);
                msg.data[2] = Iset >> 8;
                msg.data[3] = Iset & 0xFF;
                msg.data[4] = 0x00;
                msg.data[5] = 0xBB;
            } break;
            case 2:  // 休眠状态
                msg.data[0] = 0x32;
                msg.data[1] = 0x04;
                break;
        }
        SynthesizeCmdIndex = SynthesizeCmdIndex % 3;

        WriteCANMes(msg);

    } else if (BMUPRO_IS_V2()) {
        uint8_t bmu_id = ui->canDstAddr->currentData().toUInt();
        msg.id = 0x18D0F100 | bmu_id;
        msg.dlc = 8;
        msg.RTR = 0;
        msg.IDE = 1;
        memset(msg.data, 0, msg.dlc);

        uint16_t Iset = qRound(ui->dISet->value() * 10) + 32000;
        msg.data[0] = 0xA1;
        msg.data[1] = (Iset >> 8) & 0xFF;        // 簇电流
        msg.data[2] = Iset & 0xFF;
        msg.data[3] = 0;                                 // 概要信息 仅获取
        msg.data[3] |= (1<<0);                           // bit0:簇电压以及电池概要信息
        msg.data[3] |= (1<<1);                           // bit1:单体电压概要信息
        msg.data[3] |= (1<<2);                           // bit2:电池PACK温度概要信息
        msg.data[3] |= (1<<3);                           // bit3:均衡概要状态信息
        msg.data[3] |= (bmu_REQ_flag.bmuVersionFlag<<4); // bit4:读BMU版本信息使能
        msg.data[3] |= (bmu_REQ_flag.barCodeFlag<<5);    // bit5:读BMU条码信息使能
        msg.data[3] |= (bmu_REQ_flag.bmuBootVersionFlag<<6); // bit6:读BMUBoot版本信息使能

        bmu_REQ_flag.bmuVersionFlag = false;             // 版本信息不能一直请求,按需使能
        bmu_REQ_flag.barCodeFlag = false;                // 条码信息不能一直请求,按需使能
        bmu_REQ_flag.bmuBootVersionFlag = false;         // Boot版本信息不能一直请求,按需使能

        msg.data[4] = 0x0F;                      // 详细帧信息
        msg.data[5] = fanStatus.status;          // 风机控制
        msg.data[6] = fanStatus.pwmValue;        // 风机pwm值
        msg.data[7] = 0x1F;                      // 均衡统计信息帧命令
        WriteCANMes(msg);
    }
    SynthesizeCmdIndex++;
}


void bmuDebug::tab_Export(void)
{
    //获取系统时间
    QDateTime dateTime = QDateTime::currentDateTime();
    QString tabName = dateTime.toString("yyyy-MM-dd hh mm ss");
    tabName = tr("采样数据")+tabName;
    tabName.append(".csv");

    QFile *csvfile = nullptr;
    if (csvfile) csvfile->close();
    csvfile = new QFile(tabName);
    if (!csvfile->open(QIODevice::WriteOnly | QIODevice::Text)) {
        delete csvfile;
        csvfile = nullptr;
        qDebug() << "Cannot open file for writing: " << qPrintable(csvfile->errorString());
        return;
    }
    QTextStream data_buf(csvfile);
    //QTextCodec *code = QTextCodec::codecForName("UTF-8");
    //data_buf.setGenerateByteOrderMark(true);
    //data_buf.setCodec(code);
    // 写入UTF-BOM头部
    data_buf << QChar(0xfeff);

    for(int i=1;i<ui->tableView->model()->columnCount()+1;i++)
    {
        data_buf << ui->tableView->model()->headerData(i-1,Qt::Horizontal).toString() << ",";
    }

    data_buf << "\n";

    //设置表格数据
    for(int i = 1;i<ui->tableView->model()->rowCount()+1;i++)
    {
        for(int j = 1;j<ui->tableView->model()->columnCount()+1;j++)
        {
           QModelIndex index = ui->tableView->model()->index(i-1,j-1);
           data_buf << ui->tableView->model()->data(index).toString()<< ",";
        }
        data_buf << "\n";
    }

    data_buf << "\n";
    csvfile->close();
    delete csvfile;
    csvfile = nullptr;
}

void bmuDebug::UpdataBmuReciveState(bool state)
{
    if (state) {
        ui->com->setStyleSheet(green_Style);
    } else {
        ui->com->setStyleSheet(red_Style);
        memset(&m_bmu_data.Ucell,0,sizeof(m_bmu_data.Ucell));
        memset(&m_bmu_data_WM.d_Ucell,0,sizeof(m_bmu_data_WM.d_Ucell));
    }
}

void bmuDebug::setPoll(bool flag)
{
    ui->poll->setChecked(flag);
}

void bmuDebug::resizeEvent(QResizeEvent *event)
{
    static QFont font("Microsoft Yahei UI");
    int tempFontPt = this->height()/30 - 10;

    if(tempFontPt > 12)
    {
        tempFontPt = 12;
    }
    if(tempFontPt < 9)
    {
        tempFontPt = 9;
    }

    if(tempFontPt == fontPt)
    {
        return;
    }
    else
    {
        fontPt = tempFontPt;
    }
    int h = fontPt*2 + 2;
    int bh = fontPt*2 + 4;
    qDebug()<< tempFontPt << h;
    font.setPixelSize(tempFontPt);

    QList<QGroupBox*> groupList;
    groupList.append(ui->gSys);
    groupList.append(ui->gCommand);
    foreach(QGroupBox* gb, groupList)
    {
        foreach(QLabel* var,gb->findChildren<QLabel*>())
        {
            var->setFont(font);
            var->setFixedHeight(h);
        }
        foreach(QDoubleSpinBox* var,gb->findChildren<QDoubleSpinBox*>())
        {
            var->setFont(font);
            var->setFixedHeight(h);
        }
        foreach(QSpinBox* var,gb->findChildren<QSpinBox*>())
        {
            var->setFont(font);
            var->setFixedHeight(h);
        }
        foreach(QPushButton* var,gb->findChildren<QPushButton*>())
        {
            var->setFont(font);
            var->setFixedHeight(bh);
        }
        foreach(QToolButton* var,gb->findChildren<QToolButton*>())
        {
            var->setFont(font);
            var->setFixedHeight(bh);
        }
        foreach(QLineEdit* var,gb->findChildren<QLineEdit*>())
        {
            var->setFont(font);
            var->setFixedHeight(h);
        }
        foreach(QCheckBox* var,gb->findChildren<QCheckBox*>())
        {
            var->setFont(font);
            var->setFixedHeight(h);
        }
    }


    this->update();
}
