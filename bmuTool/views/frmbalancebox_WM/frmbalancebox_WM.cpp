#include "ui_frmbalancebox_WM.h"
#include "frmbalancebox_WM.h"
//#include "iconhelper.h"
#include "myhelper.h"

#pragma warning(disable:4100)

//判断值范围
#define CHECK(v, l, h, msg)                                                   \
    if (!(v > l && v <= h)) {                                                 \
        myHelper::ShowMessageBoxError(QString(msg) + tr("参数不合法！请检查。")); \
        return;                                                               \
    }

frmBalanceBox_WM::frmBalanceBox_WM(QWidget *parent) : QDialog(parent), ui(new Ui::frmBalanceBox_WM) {
    ui->setupUi(this);
    this->initStyle();
    this->setAttribute(Qt::WA_QuitOnClose,false);
}

frmBalanceBox_WM::~frmBalanceBox_WM() {
    delete m_timer;
    delete ui;
}
enum BALANCE_MODE {
    BALANCE_STOP = 0x0,
    BALANCE_FORCE = 0x55,
    BALANCE_MANUAL = 0x88,
    BALANCE_AUTO = 0xAA,
};
void frmBalanceBox_WM::initStyle() {
    this->setWindowTitle(tr("均衡控制"));
    loadValue();
    //设置窗体标题栏隐藏
    //    this->setWindowFlags(Qt::FramelessWindowHint | Qt::WindowSystemMenuHint | Qt::WindowMinimizeButtonHint);
    this->setWindowFlags(Qt::WindowCloseButtonHint);
    //设置图形字体
    //    IconHelper::Instance()->setIcon(ui->lab_Ico, QChar(0xf015));
    //    IconHelper::Instance()->setIcon(ui->btnMenu_Close, QChar(0xf00d));
    //    //关联关闭按钮
    //    connect(ui->btnMenu_Close, SIGNAL(clicked()), this, SLOT(close()));
    //    connect(ui->btnManually, SIGNAL(clicked()), this, SLOT(close()));
    //    connect(ui->btnForce, SIGNAL(clicked()), this, SLOT(close()));

    connect(ui->cb_auto_AllSelect,&QCheckBox::stateChanged,this,&frmBalanceBox_WM::cb_AllCheckStateChange);
    connect(ui->cb_loop_AllSelect,&QCheckBox::stateChanged,this,&frmBalanceBox_WM::cb_AllCheckStateChange);
    connect(ui->cb_manual_AllSelect,&QCheckBox::stateChanged,this,&frmBalanceBox_WM::cb_AllCheckStateChange);
    connect(ui->cb_Even_Odd_Manual,&QCheckBox::stateChanged,this,&frmBalanceBox_WM::cb_AllCheckStateChange);
    connect(ui->cb_Even_Odd_Auto,&QCheckBox::stateChanged,this,&frmBalanceBox_WM::cb_AllCheckStateChange);
    connect(ui->cb_Parity_Enabled,&QCheckBox::stateChanged,this,[=](){
        if(ui->cb_Even_Odd_Manual->checkState() == Qt::Checked)
        {
            ui->cb_Even_Odd_Manual->setCheckState(Qt::Unchecked);
            ui->cb_Even_Odd_Auto->setCheckState(Qt::Unchecked);
        }else{
            ui->cb_Even_Odd_Manual->setCheckState(Qt::Checked);
            ui->cb_Even_Odd_Auto->setCheckState(Qt::Checked);
        }
    });
    connect(ui->pB_StartDoCmd,&QPushButton::clicked,this,&frmBalanceBox_WM::ScriptpBClicked);

    connect(ui->cb_man_timeA_water,SIGNAL(valueChanged(int)),this,SLOT(sPinBox_valueChangedSlot()));
    connect(ui->cb_man_timeB_water,SIGNAL(valueChanged(int)),this,SLOT(sPinBox_valueChangedSlot()));
    connect(ui->cb_man_timeC_water,SIGNAL(valueChanged(int)),this,SLOT(sPinBox_valueChangedSlot()));
    connect(ui->cb_man_timeD_water,SIGNAL(valueChanged(int)),this,SLOT(sPinBox_valueChangedSlot()));

    connect(ui->dsp_man_moduleA_Cur,SIGNAL(valueChanged(double)),this,SLOT(sPinBox_valueChangedSlot()));
    connect(ui->dsp_man_moduleB_Cur,SIGNAL(valueChanged(double)),this,SLOT(sPinBox_valueChangedSlot()));
    connect(ui->dsp_man_moduleC_Cur,SIGNAL(valueChanged(double)),this,SLOT(sPinBox_valueChangedSlot()));
    connect(ui->dsp_man_moduleD_Cur,SIGNAL(valueChanged(double)),this,SLOT(sPinBox_valueChangedSlot()));

    m_scriptTimer = new QTimer();
    connect(m_scriptTimer,&QTimer::timeout,this,&frmBalanceBox_WM::ScriptTimerOut);

    ui->cbMode->addItem(tr("停止均衡"), BALANCE_STOP);
    ui->cbMode->addItem(tr("强制均衡"), BALANCE_FORCE);
    ui->cbMode->addItem(tr("自动均衡"), BALANCE_AUTO);
    ui->cbMode->addItem(tr("手动均衡"), BALANCE_MANUAL);
    //ui->cbMode->addItem(tr("轮询均衡"), 0xFF);//液冷与并充协议暂时不提供轮询均衡的功能

    ui->gManual->hide();
    ui->gForce->hide();
    ui->gAuto->hide();
    ui->gManual_Loop->hide();
    ui->gb_DoScriptCmd->hide();

    connect(ui->cbMode, &QComboBox::currentTextChanged, this, [=]() {
        curMode = ui->cbMode->currentData().toUInt();
        switch (curMode) {
            case BALANCE_FORCE:
                ui->gManual->hide();
                ui->gAuto->hide();
                ui->gForce->show();
                ui->gManual_Loop->hide();
                ui->gb_DoScriptCmd->hide();
                break;
            case BALANCE_MANUAL:
                ui->gManual->show();
                ui->gAuto->hide();
                ui->gForce->hide();
                ui->gManual_Loop->hide();
                ui->gb_DoScriptCmd->show();
                break;
            case BALANCE_AUTO:
                ui->gAuto->show();
                ui->gManual->hide();
                ui->gForce->hide();
                ui->gManual_Loop->hide();
                ui->gb_DoScriptCmd->show();
                break;
            case 0xFF:
                ui->gAuto->hide();
                ui->gManual->hide();
                ui->gForce->hide();
                ui->gManual_Loop->show();
                ui->gb_DoScriptCmd->hide();
                if(m_timer == NULL)
                {
                    m_timer = new QTimer(this);
                    connect(m_timer, &QTimer::timeout, this, &frmBalanceBox_WM::timerUpdate);
                }
                break;
            default:
                ui->gAuto->hide();
                ui->gManual->hide();
                ui->gForce->hide();
                ui->gManual_Loop->hide();
                ui->gb_DoScriptCmd->hide();
                break;
        }
        this->adjustSize();
//       ui->horizontalLayout->setSizeConstraint(QLayout::SetFixedSize);
    });
}
void frmBalanceBox_WM::saveValue() {
    QSettings *settings = new QSettings("config.ini", QSettings::IniFormat);
    settings->value("balance/BMUID", "1").toInt();
    settings->setValue("balance/cellId", ui->CellID->value());
    settings->setValue("balance/chg", ui->cbDirection->currentIndex());
    settings->setValue("balance/Icell", ui->doubleI->value());
    settings->setValue("balance/delay", ui->time->value());

    settings->setValue("balance/BMU_ID_loop", ui->BmuID_Loop->value());
    settings->setValue("balance/BMU_loop_Interval", ui->le_loopInterval->text());
    settings->setValue("balance/BMU_loop_chls", loop_ch_List);
    settings->setValue("balance/BMU_loop_Charge", ui->cbDirection_loop->currentIndex());
    settings->setValue("balance/BMU_loop_ISet", ui->cb_curLoop->value());
    settings->setValue("balance/BMU_loop_time", ui->cbtime_loop->value());
    settings->setValue("balance/BMU_loop_Cnt", ui->Sb_LoopCount->value());

    delete settings;
}

void frmBalanceBox_WM::open()
{
    if(m_board == BalanceBoard::WaterCold)
    {
        // 液冷手动均衡UI处理
        ui->splitter_2->hide();

        ui->gb_man_waterA->show();
        ui->gb_man_waterB->show();
        ui->gb_man_waterC->show();
        ui->gb_man_waterD->show();
        ui->cb_CHInc->show();
        ui->cb_CHDec->show();
        ui->label->hide();
        ui->CellID->hide();
        ui->cbDirection->hide();
        ui->doubleI->hide();
        ui->time->hide();
        ui->cb_Parity_Enabled->hide();

        // 液冷自动均衡UI处理
        ui->auto_1->show();
        ui->auto_2->hide();
        ui->auto_3->hide();
        ui->auto_4->hide();
        ui->auto_5->hide();
        for (int i = 0; i < ui->Layout_Auto_M->count(); ++i)
        {
            QWidget* w = ui->Layout_Auto_M->itemAt(i)->widget();
            if (w != NULL)
                w->hide();
        }
        ui->splitter_Auto_ChlSeclect_M->hide();

        // 液冷强制均衡UI处理
        if(ui->cbMode->itemData(1) == BALANCE_AUTO)
        {
            ui->cbMode->insertItem(1,tr("强制均衡"), BALANCE_FORCE);
        }

    }
    else if(m_board == BalanceBoard::MergeCharge)
    {
        // 并充手动均衡UI处理
        ui->splitter_2->show();

        ui->gb_man_waterA->hide();
        ui->gb_man_waterB->hide();
        ui->gb_man_waterC->hide();
        ui->gb_man_waterD->hide();
        ui->label->hide();
        ui->CellID->hide();
        ui->cb_CHInc->hide();
        ui->cb_CHDec->hide();
        ui->cbDirection->show();
        ui->doubleI->show();
        ui->time->show();
        ui->cb_Parity_Enabled->show();

        // 并充自动均衡UI处理
        ui->auto_1->hide();
        ui->auto_2->hide();
        ui->auto_3->hide();
        ui->auto_4->hide();
        ui->auto_5->hide();
        for (int i = 0; i < ui->Layout_Auto_M->count(); ++i)
        {
            QWidget* w = ui->Layout_Auto_M->itemAt(i)->widget();
            if (w != NULL)
                w->show();
        }
        ui->splitter_Auto_ChlSeclect_M->show();

        // 并充强制均衡UI处理
        if(ui->cbMode->itemData(1) == BALANCE_FORCE)
        {
            ui->cbMode->removeItem(1);
        }

    }
    //this->setWindowFlag(Qt::WindowStaysOnTopHint, true);
    this->layout()->setSizeConstraint(QLayout::SetFixedSize);
    QDialog::open();
    //QDialog::exec();
}
void frmBalanceBox_WM::loadValue() {
    QSettings *settings = new QSettings("config.ini", QSettings::IniFormat);
    ui->CellID->setValue(settings->value("balance/cellId", "0").toInt());
    ui->cbDirection->setCurrentIndex(settings->value("balance/chg", "1").toInt());
    ui->doubleI->setValue(settings->value("balance/Icell", "2").toDouble());
    ui->time->setValue(settings->value("balance/delay", "10").toInt());

    ui->BmuID_Loop->setValue(settings->value("balance/BMU_ID_loop","1").toInt());
    ui->le_loopInterval->setText(settings->value("balance/BMU_loop_Interval","100").toString());
    ui->cbDirection_loop->setCurrentIndex(settings->value("balance/BMU_loop_Charge","1").toInt());
    ui->cb_curLoop->setValue(settings->value("balance/BMU_loop_ISet","2").toInt());
    ui->cbtime_loop->setValue(settings->value("balance/BMU_loop_time","2000").toInt());
    ui->Sb_LoopCount->setValue(settings->value("balance/BMU_loop_Cnt","1").toInt());

    loop_ch_List.clear();
    this->loop_ch_List = settings->value("balance/BMU_loop_chls").toList();
    QList<QCheckBox*> cblist = ui->groupBox_loopChl->findChildren<QCheckBox *>();
    foreach (QCheckBox *item, cblist)
    {
        item->setCheckState(Qt::Unchecked);
        if(loop_ch_List.contains(item->text()))
        {
            item->setCheckState(Qt::Checked);
        }
    }

    delete settings;
}
void frmBalanceBox_WM::on_btnManually_clicked() {
    uint8_t val[8] = {0};
    uint8_t temp = 0;

    if(m_board == BalanceBoard::WaterCold)
    {  
        val[0] = curMode;              // Byte[0]:均衡模式
        temp  = ((uint8_t)ui->dsp_man_moduleC_Chl->value()-1)&0x0F;
        temp |= (((uint8_t)ui->dsp_man_moduleD_Chl->value()-1)&0x0F)<<4;
        val[1] = temp;                 // Byte[1]:模块D和C通道

        temp  = ((uint8_t)ui->dsp_man_moduleA_Chl->value()-1)&0x0F;
        temp |= (((uint8_t)ui->dsp_man_moduleB_Chl->value()-1)&0x0F)<<4;
        val[2] = temp;                 // Byte[2]:模块B和A通道

        temp  = (ui->cb_man_moduleA_dir->currentIndex()+1)&0x03;
        temp |= ((ui->cb_man_moduleB_dir->currentIndex()+1)&0x03)<<2;
        temp |= ((ui->cb_man_moduleC_dir->currentIndex()+1)&0x03)<<4;
        temp |= ((ui->cb_man_moduleD_dir->currentIndex()+1)&0x03)<<6;
        val[3] = temp;                 // Byte[3]:ABCD通道电流方向0x01放电，0x02充电

        temp  = ((uint8_t)ui->dsp_man_moduleC_Cur->value())&0x0F;
        temp |= (((uint8_t)ui->dsp_man_moduleD_Cur->value())&0x0F)<<4;
        val[4] =temp;                  // Byte[4]:模块D和C通道电流

        temp  = ((uint8_t)ui->dsp_man_moduleA_Cur->value())&0x0F;
        temp |= (((uint8_t)ui->dsp_man_moduleB_Cur->value())&0x0F)<<4;
        val[5] =temp;                  // Byte[5]:模块B和A通道电流

        temp  = ((uint8_t)ui->cb_man_timeC_water->value())&0x0F;
        temp |= (((uint8_t)ui->cb_man_timeD_water->value())&0x0F)<<4;
        val[6] =temp;                  // Byte[6]:模块D和C均衡时间

        temp  = ((uint8_t)ui->cb_man_timeA_water->value())&0x0F;
        temp |= (((uint8_t)ui->cb_man_timeB_water->value())&0x0F)<<4;
        val[7] =temp;                  // Byte[7]:模块B和A均衡时间
    }
    else if(m_board == BalanceBoard::MergeCharge)
    {
        uint16_t chl = 0;
        QList<QCheckBox*> cblist = ui->gb_Manual_Channel->findChildren<QCheckBox *>();
        foreach (QCheckBox *item, cblist)
        {
            if(item->checkState() == Qt::Checked)
            {
                chl |= (1 << (item->text().toInt()-1));
            }
        }

        val[0] = curMode;                              // Byte[0]:均衡模式
        val[1] = ui->cbDirection->currentIndex()+1;    // Byte[1]:方向
        val[2] = ui->doubleI->value();                 // Byte[2]:均衡电流A
        val[3] = chl >> 8;                             // Byte[3]:均衡通道高字节
        val[4] = chl;                                  // Byte[4]:均衡通道低字节
        val[5] = ui->time->value();                    // Byte[5]:均衡时间s
        val[6] = 0;                                    // Byte[6]:预留
        val[7] = 0;                                    // Byte[7]:预留
    }

    Value.clear();
    Value.append(reinterpret_cast<char *>(&val), sizeof(val));
    this->saveValue();
    emit valueChange(Value);
}
bool frmBalanceBox_WM::setMode(uint8_t mode) {
    //ui->cbMode->blockSignals(true);
    curMode = mode;
    switch (curMode) {
        case BALANCE_FORCE:
            ui->cbMode->setCurrentText(tr("强制均衡"));
            ui->gForce->show();
            break;
        case BALANCE_AUTO:
            ui->cbMode->setCurrentText(tr("自动均衡"));
            ui->gAuto->show();
            break;
        case BALANCE_MANUAL:
            ui->cbMode->setCurrentText(tr("手动均衡"));
            ui->gManual->show();
            break;
        default:
            curMode = 0;
            ui->cbMode->setCurrentText(tr("停止均衡"));
            break;
    }
    //ui->cbMode->blockSignals(false);
    return true;
}

bool frmBalanceBox_WM::setNcellU(uint8_t u8_NcellU)
{
    if(u8_NcellU == 48)
    {
        ui->dsp_man_moduleA_Chl->setMaximum(12.000000000000000);
        ui->dsp_man_moduleB_Chl->setMaximum(12.000000000000000);
        ui->dsp_man_moduleC_Chl->setMaximum(12.000000000000000);
        ui->dsp_man_moduleD_Chl->setMaximum(12.000000000000000);

        ui->chgCID_1->setMaximum(48.000000000000000);
        ui->dischgCID_1->setMaximum(48.000000000000000);
    }else if(u8_NcellU == 52){
        ui->dsp_man_moduleA_Chl->setMaximum(13.000000000000000);
        ui->dsp_man_moduleB_Chl->setMaximum(13.000000000000000);
        ui->dsp_man_moduleC_Chl->setMaximum(13.000000000000000);
        ui->dsp_man_moduleD_Chl->setMaximum(13.000000000000000);

        ui->chgCID_1->setMaximum(52.000000000000000);
        ui->dischgCID_1->setMaximum(52.000000000000000);
    }
    return true;
}
void frmBalanceBox_WM::on_btnForce_clicked() {
//    uint16_t val[4] = {0};

//    if(m_board == BalanceBoard::WaterCold)
//    {
//        val[0] = ((((uint16_t)curMode)<<8)&0xFF00)                    |               // Byte[0]:均衡模式
//                 (((uint16_t)(ui->sb_Force_ID_WM->value()-1))&0x00FF) ;               // Byte[1]:bmu id

//        val[1] = ((((uint16_t)ui->sb_Force_IValue_WM->value())<<8) & 0xFF00)|         // Byte[2]:均衡电流A
//                 (((uint16_t)(ui->dsb_Force_TargetVolt_WM->value()*1000)>>8)&0x00FF); // Byte[3]:均衡目标电压mv高字节

//        val[2] = (((uint16_t)(ui->dsb_Force_TargetVolt_WM->value()*1000)<<8)&0xFF00); // Byte[4]:均衡目标电压mv低字节
//                                                                                      // Byte[5]:预留
//        val[3] = 0;                                                                   // Byte[6]:预留
//                                                                                      // Byte[7]:预留
//    }
//    else if(m_board == BalanceBoard::MergeCharge)
//    {
//        val[0] = ((((uint16_t)curMode)<<8)&0xFF00)                    |               // Byte[0]:均衡模式
//                 (((uint16_t)(ui->sb_Force_ID_WM->value()-1))&0x00FF) ;               // Byte[1]:bmu id

//        val[1] = 0;                                                                   // Byte[2]:预留
//                                                                                      // Byte[3]:预留

//                                                                                      // Byte[4]:预留
//        val[2] = (((uint16_t)ui->sb_Force_IValue_WM->value()) & 0x00FF);              // Byte[5]:均衡电流A

//        val[3] = (uint16_t)(ui->dsb_Force_TargetVolt_WM->value()*1000);               // Byte[6，7]:均衡目标电压mv
//    }

//    Value.clear();
//    Value.append(reinterpret_cast<char *>(&val), sizeof(val));
//    this->saveValue();
//    emit valueChange(Value);
}

// 停止均衡
void frmBalanceBox_WM::on_btnMode_clicked() {

    Value.clear();
    this->saveValue();
    if(m_timer != NULL)
    {
        m_timer->stop();
    }
    ui->gManual_Loop->setEnabled(true);
    btn_AlternateLoop_clickFlag = false;

    if(m_scriptTimer != NULL && m_scriptTimer->isActive())
    {
        m_scriptTimer->stop();
    }
    ui->gb_DoScriptCmd->setEnabled(true);

    emit valueChange(Value);
}
#define V_SAVE(WIDGET)   QSettings("config.ini", QSettings::IniFormat).setValue("balance/" + WIDGET->objectName(), WIDGET->value());
#define V_LOAD(WIDGET)   WIDGET->setValue(QSettings("config.ini", QSettings::IniFormat).Value("balance/" + WIDGET->objectName()));
#define CHK_SAVE(WIDGET) QSettings("config.ini", QSettings::IniFormat).setValue("balance/" + WIDGET->objectName(), WIDGET->isChecked());
#define CHK_LOAD(WIDGET) WIDGET->setChecked(QSettings("config.ini", QSettings::IniFormat).Value("balance/" + WIDGET->objectName()));

#define AUTO_CHK(i)                                                                                                                                           \
    CHK_SAVE(ui->auto_##i);                                                                                                                                   \
    if (ui->auto_##i->isChecked()) {                                                                                                                          \
        uint16_t val[4] = {0};                                                                                                                                \
        val[0] = ((((uint16_t)curMode)<<8)&0xFF00);                                                                                                           \
        CHECK(ui->chgUID_##i->value(), -1, 60, tr("BMU序号"));                                                                                                \
        CHECK(ui->chgCID_##i->value(), 0, 64, tr("BMU序号"));                                                                                                 \
        CHECK(ui->dischgUID_##i->value(), -1, 60, tr("BMU序号"));                                                                                             \
        CHECK(ui->dischgCID_##i->value(), 0, 64, tr("BMU序号"));                                                                                              \
        uint16_t uid_chg = ui->chgUID_##i->value();                                                                                                           \
        uint16_t uid_dischg = ui->dischgUID_##i->value();                                                                                                     \
        val[1] = (BALANCE_AUTO << 8) | ((uid_chg - 1) & 0xFF);                                                                                                \
        val[2] =                                                                                                                                              \
            (((uid_dischg - 1) & 0xFF) << 8) | ((((uint16_t)ui->chgCID_##i->value() - 1) & 0xF) << 4) | ((((uint16_t)ui->dischgCID_##i->value() - 1) & 0xF)); \
        val[3] = (((uint16_t)(ui->setI_##i->value()) & 0xFF) << 8) | (((uint16_t)ui->setTime_##i->value() & 0xFF));                                           \
        Value.clear();                                                                                                                                        \
        Value.append(reinterpret_cast<char *>(&val), sizeof(val));                                                                                            \
        V_SAVE(ui->chgUID_##i);                                                                                                                               \
        V_SAVE(ui->chgCID_##i);                                                                                                                               \
        V_SAVE(ui->dischgUID_##i);                                                                                                                            \
        V_SAVE(ui->dischgCID_##i);                                                                                                                            \
        V_SAVE(ui->setI_##i);                                                                                                                                 \
        V_SAVE(ui->setTime_##i);                                                                                                                              \
        emit valueChange(Value);                                                                                                                              \
    }
void frmBalanceBox_WM::on_btnAuto_clicked() {
    if(m_board == BalanceBoard::WaterCold)
    {
        uint8_t val[8] = {0};
//        uint16_t chl = 0;

//        QList<QCheckBox*> cblist = ui->gb_Auto_ChannelSelect_M->findChildren<QCheckBox *>();
//        foreach (QCheckBox *item, cblist)
//        {
//            if(item->checkState() == Qt::Checked)
//            {
//                chl |= (1 << (item->text().toInt()-1));
//            }
//        }

        val[0] = curMode;                       // Byte[0]:均衡模式
        val[1] = ui->chgUID_1->value();         // Byte[1]:充电BMUID
        val[2] = ui->chgCID_1->value()-1;       // Byte[2]:充电通道
        val[3] = ui->setI_1_CHg->value();       // Byte[3]:充电电流
        val[4] = ui->dischgUID_1->value();      // Byte[4]:放电BMUID
        val[5] = ui->dischgCID_1->value()-1;    // Byte[5]:放电通道
        val[6] = ui->setI_1_DisCHg->value();    // Byte[6]:放电电流
        val[7] = ui->setTime_1->value();        // Byte[7]:均衡时间

        Value.clear();
        Value.append(reinterpret_cast<char *>(&val), sizeof(val));
        this->saveValue();
        emit valueChange(Value);
    }
    else if(m_board == BalanceBoard::MergeCharge)
    {
        uint8_t val[8] = {0};
        uint16_t chl = 0;

        QList<QCheckBox*> cblist = ui->gb_Auto_ChannelSelect_M->findChildren<QCheckBox *>();
        foreach (QCheckBox *item, cblist)
        {
            if(item->checkState() == Qt::Checked)
            {
                chl |= (1 << (item->text().toInt()-1));
            }
        }

        val[0] = curMode;                                                // Byte[0]:均衡模式
        val[1] = ui->cb_auto_dir_M->currentIndex()+1;                    // Byte[1]:方向
        val[2] = ui->sb_Auto_IValue_M->value();                          // Byte[2]:均衡电流
        val[3] = chl >> 8;                                               // Byte[3]:均衡通道高字节
        val[4] = chl;                                                    // Byte[4]:均衡通道低字节
        val[5] = (uint16_t)(ui->dsb_Auto_TargetVolt_M->value()*1000) >>8;// Byte[5]:均衡目标电压mv高字节
        val[6] = (uint16_t)(ui->dsb_Auto_TargetVolt_M->value()*1000);    // Byte[6]:均衡目标电压mv低字节
        val[7] = ui->sb_auto_coldtime_M->value();                        // Byte[7]:冷却时间

        Value.clear();
        Value.append(reinterpret_cast<char *>(&val), sizeof(val));
        this->saveValue();
        emit valueChange(Value);
    }
}

// 轮询均衡
void frmBalanceBox_WM::on_btnManually_loop_clicked()
{

    bool ok;
    int time_interval = 0;

    loop_ch_List.clear();

    QList<QCheckBox*> cblist = ui->groupBox_loopChl->findChildren<QCheckBox *>();
    foreach (QCheckBox *item, cblist)
    {
        if(item->checkState() == Qt::Checked)
        {
            loop_ch_List<< item->text().toInt();           
        }
    }

    loop_send_list.clear();
    foreach (QCheckBox* var, cblist) {
        if(var->checkState() == Qt::Checked)
        {
            loop_send_list.append(var->text().toInt());
            if(btn_AlternateLoop_clickFlag)
            {
                loop_send_list.append(var->text().toInt());
            }
        }
    }
    std::sort(loop_send_list.begin(),loop_send_list.end());


    QList<int>loopListTemp;
    loopListTemp.clear();
    loopListTemp.append(loop_send_list);
    if(ui->Sb_LoopCount->value()>1)
    {
        for (int i = 0; i < (ui->Sb_LoopCount->value()-1); ++i)
        {

            loop_send_list.append(loopListTemp);
        }
    }
    else if(ui->Sb_LoopCount->value() == 0)
    {
        myHelper::ShowMessageBoxError(tr("轮询次数不能为0"),tr("轮询次数错误"));
        return;
    }

    qInfo()<<"待发送通道号"<<loop_send_list;

    if(loop_ch_List.count() == 0)
    {
        myHelper::ShowMessageBoxError(tr("通道数不能为0"),tr("通道选择错误"));
        return;
    }   

    time_interval = ui->le_loopInterval->text().toInt(&ok,10);
    if(ok)
    {
        m_timer->setInterval(time_interval);
        this->saveValue();
        m_timer->start();

//        ui->btnManually_loop->setStyleSheet("background-color:rgb(240, 135, 132)");
//        ui->btnManually_loop->setEnabled(false);
        ui->gManual_Loop->setEnabled(false);
        this->timerUpdate();
    }
    else
    {
        myHelper::ShowMessageBoxQuesion(tr("轮询间隔时间设置错误"));
    }
}

void frmBalanceBox_WM::timerUpdate()
{
    uint16_t val[4] = {0};
    uint8_t clleID = loop_send_list.takeFirst();

    CHECK(ui->BmuID_Loop->value(), 0, 60, tr("BMU序号"));

    val[0] = 0x1200;
    val[1] = (0x88 << 8) | (((uint16_t)ui->BmuID_Loop->value() - 1) & 0xFF);
    val[2] = ((((uint16_t)clleID - 1) & 0xFF) << 8) | (((uint16_t)(ui->cbDirection_loop->currentIndex() + 1) & 0xFF));
    val[3] = (((uint16_t)(ui->cb_curLoop->value()) & 0xFF) << 8) | (((uint16_t)ui->cbtime_loop->value() & 0xFF));
    Value.clear();
    Value.append(reinterpret_cast<char *>(&val), sizeof(val));
    this->saveValue();

    qInfo()<<tr("通道%1开始%2").arg(clleID).arg((ui->cbDirection_loop->currentIndex() == 0)?("放电"):("充电"));
    emit valueChange(Value);

    if(btn_AlternateLoop_clickFlag)
    {

        if(ui->cbDirection_loop->currentIndex() == 0)
        {
            ui->cbDirection_loop->setCurrentIndex(1);// 充电
        }
        else
        {
            ui->cbDirection_loop->setCurrentIndex(0);// 放电
        }
    }

    if(loop_send_list.count() == 0)
    {
        m_timer->stop();

//        ui->btnManually_loop->setStyleSheet(ui->btnAuto->styleSheet());
//        ui->btnManually_loop->setEnabled(true);
        ui->gManual_Loop->setEnabled(true);
        btn_AlternateLoop_clickFlag = false;
    }
}

// 交替轮询 针对每个通道充放电状态交替均衡
void frmBalanceBox_WM::on_btnManually_AlternateLoop_clicked()
{
    btn_AlternateLoop_clickFlag = true;
    emit ui->btnManually_loop->click();
}

void frmBalanceBox_WM::cb_AllCheckStateChange()
{
    QCheckBox *cbox = (QCheckBox*)sender();
    bool check_flag = false;
    QList<QCheckBox*> cblist;

    if(cbox->objectName() == "cb_manual_AllSelect"){
        cblist = ui->gb_Manual_Channel->findChildren<QCheckBox *>();
    }else if(cbox->objectName() == "cb_auto_AllSelect"){
        cblist = ui->gb_Auto_ChannelSelect_M->findChildren<QCheckBox *>();
    }else if(cbox->objectName() == "cb_loop_AllSelect"){
        cblist = ui->groupBox_loopChl->findChildren<QCheckBox *>();
    }else if(cbox->objectName() == "cb_Even_Odd_Manual"){
        cblist = ui->gb_Manual_Channel->findChildren<QCheckBox *>();
    }else if(cbox->objectName() == "cb_Even_Odd_Auto"){
        cblist = ui->gb_Auto_ChannelSelect_M->findChildren<QCheckBox *>();
    }else{
        return;
    }

    if(cbox->checkState() == Qt::Checked){
        check_flag = true;
    }else{
        check_flag = false;
    }

    if(cbox->objectName() == "cb_Even_Odd_Manual" || cbox->objectName() == "cb_Even_Odd_Auto")
    {
        foreach (QCheckBox *item, cblist){
            if(check_flag){
                if(item->checkState() == Qt::Unchecked && (item->text().toInt()%2==1)){
                    item->setCheckState(Qt::Checked);
                }
                if(item->checkState() == Qt::Checked && (item->text().toInt()%2==0)){
                    item->setCheckState(Qt::Unchecked);
                }
            }else{
                if(item->checkState() == Qt::Checked && (item->text().toInt()%2==1)){
                    item->setCheckState(Qt::Unchecked);
                }
                if(item->checkState() == Qt::Unchecked && (item->text().toInt()%2==0)){
                    item->setCheckState(Qt::Checked);
                }
            }
        }
        return;
    }
    if(!cblist.empty()){
        foreach (QCheckBox *item, cblist){
            if(check_flag){
                if(item->checkState() == Qt::Unchecked){
                    item->setCheckState(Qt::Checked);
                }
            }else{
                if(item->checkState() == Qt::Checked){
                    item->setCheckState(Qt::Unchecked);
                }
            }
        }
    }

}

void frmBalanceBox_WM::ScriptpBClicked()
{
    if(ui->pB_StartDoCmd->text() == tr("执行脚本")){
        ui->pB_StartDoCmd->setText(tr("停止脚本"));

        bool  ok;
        int cmdInterval;

        cmdCount = ui->spb_CmdDoCount->text().toUInt(&ok);
        if(!ok){
            myHelper::ShowMessageBoxError(tr("脚本执行次数解析异常"));
            return;
        }

        cmdInterval = ui->le_DoCmdInterval->text().toDouble(&ok)*1000;
        if(!ok){
            myHelper::ShowMessageBoxError(tr("脚本执行间隔解析异常"));
            return;
        }

        m_scriptTimer->setInterval(cmdInterval);

        switch (curMode) {
            case BALANCE_FORCE:
                emit ui->btnForce->clicked();
                break;
            case BALANCE_MANUAL:
                emit ui->btnManually->clicked();
                break;
            case BALANCE_AUTO:
                emit ui->btnAuto->clicked();
                break;
            default:
                break;
        }
        m_scriptTimer->start();

        ui->spb_CmdDoCount->setEnabled(false);
        ui->le_DoCmdInterval->setEnabled(false);
        ui->cb_CHInc->setEnabled(false);
        ui->cb_CHDec->setEnabled(false);
        ui->cb_Parity_Enabled->setEnabled(false);

    }else if(ui->pB_StartDoCmd->text() == tr("停止脚本")){
        ui->pB_StartDoCmd->setText(tr("执行脚本"));
        if(m_scriptTimer != NULL && m_scriptTimer->isActive())
        {
            m_scriptTimer->stop();
        }
        ui->spb_CmdDoCount->setEnabled(true);
        ui->le_DoCmdInterval->setEnabled(true);
        ui->cb_CHInc->setEnabled(true);
        ui->cb_CHDec->setEnabled(true);
        ui->cb_Parity_Enabled->setEnabled(true);
    }
}

void frmBalanceBox_WM::ScriptTimerOut()
{
    cmdCount--;
    ui->spb_CmdDoCount->setValue(cmdCount);
    if(cmdCount){
        switch (curMode) {
            case BALANCE_FORCE:
                emit ui->btnForce->clicked();
                break;
            case BALANCE_MANUAL:{
                    if(m_board == BalanceBoard::WaterCold){
                        if(ui->cb_CHInc->checkState() == Qt::Checked){
                            if(ui->dsp_man_moduleA_Chl->value() == ui->dsp_man_moduleA_Chl->maximum()){
                                ui->dsp_man_moduleA_Chl->setValue(ui->dsp_man_moduleA_Chl->minimum());
                            }else{
                                ui->dsp_man_moduleA_Chl->stepUp();
                            }

                            if(ui->dsp_man_moduleB_Chl->value() == ui->dsp_man_moduleB_Chl->maximum()){
                                ui->dsp_man_moduleB_Chl->setValue(ui->dsp_man_moduleB_Chl->minimum());
                            }else{
                                ui->dsp_man_moduleB_Chl->stepUp();
                            }

                            if(ui->dsp_man_moduleC_Chl->value() == ui->dsp_man_moduleC_Chl->maximum()){
                                ui->dsp_man_moduleC_Chl->setValue(ui->dsp_man_moduleC_Chl->minimum());
                            }else{
                                ui->dsp_man_moduleC_Chl->stepUp();
                            }

                            if(ui->dsp_man_moduleD_Chl->value() == ui->dsp_man_moduleD_Chl->maximum()){
                                ui->dsp_man_moduleD_Chl->setValue(ui->dsp_man_moduleD_Chl->minimum());
                            }else{
                                ui->dsp_man_moduleD_Chl->stepUp();
                            }
                        }else if(ui->cb_CHDec->checkState() == Qt::Checked){
                            if(ui->dsp_man_moduleA_Chl->value() == ui->dsp_man_moduleA_Chl->minimum()){
                                ui->dsp_man_moduleA_Chl->setValue(ui->dsp_man_moduleA_Chl->maximum());
                            }else{
                                ui->dsp_man_moduleA_Chl->stepDown();
                            }

                            if(ui->dsp_man_moduleB_Chl->value() == ui->dsp_man_moduleB_Chl->minimum()){
                                ui->dsp_man_moduleB_Chl->setValue(ui->dsp_man_moduleB_Chl->maximum());
                            }else{
                                ui->dsp_man_moduleB_Chl->stepDown();
                            }

                            if(ui->dsp_man_moduleC_Chl->value() == ui->dsp_man_moduleC_Chl->minimum()){
                                ui->dsp_man_moduleC_Chl->setValue(ui->dsp_man_moduleC_Chl->maximum());
                            }else{
                                ui->dsp_man_moduleC_Chl->stepDown();
                            }

                            if(ui->dsp_man_moduleD_Chl->value() == ui->dsp_man_moduleD_Chl->minimum()){
                                ui->dsp_man_moduleD_Chl->setValue(ui->dsp_man_moduleD_Chl->maximum());
                            }else{
                                ui->dsp_man_moduleD_Chl->stepDown();
                            }
                        }
                    }
                    else if(m_board == BalanceBoard::MergeCharge)
                    {
                        if(ui->cb_Parity_Enabled->checkState() == Qt::Checked)
                        {
                            if(ui->cb_Even_Odd_Manual->checkState() == Qt::Unchecked)
                            {
                                ui->cb_Even_Odd_Manual->setCheckState(Qt::Checked);
                            }else{
                                ui->cb_Even_Odd_Manual->setCheckState(Qt::Unchecked);
                            }
                        }
                    }
                    emit ui->btnManually->clicked();
                }

                break;
            case BALANCE_AUTO: {
                    if(m_board == BalanceBoard::MergeCharge)
                    {
                    if (ui->cb_Parity_Enabled->checkState() == Qt::Checked) {
                        if (ui->cb_Even_Odd_Auto->checkState() == Qt::Unchecked) {
                            ui->cb_Even_Odd_Auto->setCheckState(Qt::Checked);
                        } else {
                            ui->cb_Even_Odd_Auto->setCheckState(Qt::Unchecked);
                        }
                    }
                    }else if(m_board == BalanceBoard::WaterCold){
                    if(ui->cb_CHInc->checkState() == Qt::Checked) {
                        if(ui->chgCID_1->value() == ui->chgCID_1->maximum()) {
                            ui->chgCID_1->setValue(ui->chgCID_1->minimum());
                        }else{
                            ui->chgCID_1->stepUp();
                        }
                        if(ui->dischgCID_1->value() == ui->dischgCID_1->maximum()) {
                            ui->dischgCID_1->setValue(ui->dischgCID_1->minimum());
                        }else{
                            ui->dischgCID_1->stepUp();
                        }
                    }else if(ui->cb_CHDec->checkState() == Qt::Checked) {
                        if(ui->chgCID_1->value() == ui->chgCID_1->minimum()) {
                            ui->chgCID_1->setValue(ui->chgCID_1->maximum());
                        }else{
                            ui->chgCID_1->stepDown();
                        }
                        if(ui->dischgCID_1->value() == ui->dischgCID_1->minimum()) {
                            ui->dischgCID_1->setValue(ui->dischgCID_1->maximum());
                        }else{
                            ui->dischgCID_1->stepDown();
                        }
                    }
                    }
                    emit ui->btnAuto->clicked();
                }
                break;
            default:
                break;
        }
    }else{
        m_scriptTimer->stop();
        ui->gb_DoScriptCmd->setEnabled(true);
    }
}

void frmBalanceBox_WM::sPinBox_valueChangedSlot()
{
    uint32_t max{0};
    uint32_t temp[4]{0};
    double   interval{0.0};
    QSpinBox* btn = (QSpinBox*)sender();
    if (btn->objectName() == "cb_man_timeA_water" ||
        btn->objectName() == "cb_man_timeB_water" ||
        btn->objectName() == "cb_man_timeC_water" ||
        btn->objectName() == "cb_man_timeD_water" ||
        btn->objectName() == "dsp_man_moduleA_Cur" ||
        btn->objectName() == "dsp_man_moduleB_Cur" ||
        btn->objectName() == "dsp_man_moduleC_Cur" ||
        btn->objectName() == "dsp_man_moduleD_Cur" ){
        if(ui->dsp_man_moduleA_Cur->value() != 0){
            temp[0] = ui->cb_man_timeA_water->value();
        }
        if(ui->dsp_man_moduleB_Cur->value() != 0){
            temp[1] = ui->cb_man_timeB_water->value();
        }
        if(ui->dsp_man_moduleC_Cur->value() != 0){
            temp[2] = ui->cb_man_timeC_water->value();
        }
        if(ui->dsp_man_moduleD_Cur->value() != 0){
            temp[3] = ui->cb_man_timeD_water->value();
        }
        for (int i = 0; i < 4; ++i) {
            if(temp[i]>max){
                max = temp[i];
            }
        }
        interval = (max/2 + max%2 + 1) *2.8;
        ui->le_DoCmdInterval->setText(tr("%1").arg(interval));
    }
}

void frmBalanceBox_WM::on_chk_keepTop_stateChanged(int arg1)
{
    if(ui->chk_keepTop->isChecked())
    {
        this->setWindowFlags(this->windowFlags() | Qt::WindowStaysOnTopHint);
        this->open();
    }
    else
    {
        this->setWindowFlags(this->windowFlags() &(~Qt::WindowStaysOnTopHint));
        this->open();
    }
}

