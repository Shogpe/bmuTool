#include "ui_frmbalancebox_M.h"
#include "frmbalanceBox_M.h"
#include "myhelper.h"

#pragma warning(disable:4100)

#define TIMER_INTERVAL_MS            500
#define TIMER_AUTOSCAN_INTERVAL_MS   50

#define LEST_AUTO_GAP_MS             2000

frmBalanceBox_M::frmBalanceBox_M(QWidget *parent) : QDialog(parent), ui(new Ui::frmBalanceBox_M) {
    ui->setupUi(this);
    this->initStyle();
    this->setAttribute(Qt::WA_QuitOnClose,false);

    ui->chk_balCfgManu->setCheckState(Qt::Unchecked);
    ui->chk_balCfgAuto->setCheckState(Qt::Unchecked);
    ui->chk_balCfgLoop->setCheckState(Qt::Unchecked);
    ui->gp_balCfgManu->hide();
    ui->gp_balCfgAuto->hide();
    ui->gp_balCfgLoop->hide();

    ui->btn_expend->setText(">");
    ui->cmdOutput->hide();

    ui->gp_loopChange->hide();

    ui->btn_BalStart->setEnabled(false);

    ui->sp_gapTime->setSingleStep(double(TIMER_INTERVAL_MS)/1000);

    timer = new QTimer();
    timer->setInterval(TIMER_INTERVAL_MS);
    connect(timer,&QTimer::timeout,this,&frmBalanceBox_M::timerTimeOutHandle);

    timerAutoScan = new QTimer();
    timerAutoScan->setInterval(TIMER_AUTOSCAN_INTERVAL_MS);
    connect(timerAutoScan,&QTimer::timeout,this,&frmBalanceBox_M::timerTimeOutHandle);
    connect(this, &frmBalanceBox_M::valueChange, this, [this](){save_config();});

}

frmBalanceBox_M::~frmBalanceBox_M() {
    // delete m_timer;
    delete ui;
}

void frmBalanceBox_M::initStyle() {
    this->setWindowTitle(tr("均衡控制"));
    this->setWindowFlags(Qt::WindowCloseButtonHint);

}


void frmBalanceBox_M::open()
{
    this->layout()->setSizeConstraint(QLayout::SetFixedSize);
    QDialog::open();
}


bool frmBalanceBox_M::setNcellU(uint8_t u8_NcellU)
{
    if(u8_NcellU == 16)
    {
        ui->chchker16->setCellNum(u8_NcellU);
        cellNum = u8_NcellU;

        reloadTimeLeft();

        ui->sp_chInc->setMaximum(u8_NcellU/2 - 1);
        ui->sp_chInc->setMinimum(-u8_NcellU/2 + 1);

        return true;
    }
    else
    {
        return false;
    }

}

void frmBalanceBox_M::updateVoltData(double* cellV)
{
    if(cellNum > 64)
    {
        return;
    }

    memcpy(cellVolt,cellV,sizeof(double)*cellNum);

    for(int idx = 0; idx < 4; idx++)
    {
        double tempSum = 0;
        for(int i = 0; i < cellNum/4; i++)
        {
            tempSum += cellVolt[idx*(cellNum/4) + i];
        }
        modVolt[idx] = tempSum;
    }
}

void frmBalanceBox_M::selAllConfigEnable(bool set)
{
    ui->gp_ch->setEnabled(set);

    ui->gp_balCfgManu->setEnabled(set);
    ui->gp_balCfgAuto->setEnabled(set);
    ui->gp_balCfgLoop->setEnabled(set);

    ui->chk_balCfgManu->setEnabled(set);
    ui->chk_balCfgAuto->setEnabled(set);
    ui->chk_balCfgLoop->setEnabled(set);
}

void frmBalanceBox_M::cmdLogOut(QString cmd)
{
    ui->cmdOutput->setTextColor(Qt::black);
    QDateTime dateTime= QDateTime::currentDateTime();
    QString outStr = dateTime .toString("hh:mm:ss-zzz");
    outStr = outStr + " >>>> " + cmd;
    ui->cmdOutput->append(outStr);
    ui->cmdOutput->setTextColor(Qt::black);
}

void frmBalanceBox_M::cmdLogOut(QString cmd, QColor c)
{
    ui->cmdOutput->setTextColor(c);
    QDateTime dateTime= QDateTime::currentDateTime();
    QString outStr = dateTime .toString("hh:mm:ss-zzz");
    outStr = outStr + " >>>> " + cmd;
    ui->cmdOutput->append(outStr);
    ui->cmdOutput->setTextColor(Qt::black);
}

QString frmBalanceBox_M::cmdDataToFrame(QByteArray data)
{
    QString res = "";
    res += tr("---> 指令报文数据域内容:");
    if(data.size() == 0)
    {
        res += tr("空");
        return res;
    }
    else
    {
        for(int i = 0; i < data.size(); i++)
        {
            res += QString(" %1").arg(uint8_t(data[i]),2,16,QLatin1Char('0')).toUpper();
        }
    }

    for(int i = data.size(); i < 8; i++)
    {
        res += " 00";
    }

    return res;

}

QString frmBalanceBox_M::manuBalValueToString(QByteArray data)
{
    QString res = "";
    union{
        uint16_t u16;
        uint8_t  u8[2];
    }u16Temp;

    u16Temp.u8[1] = Value[3];
    u16Temp.u8[0] = Value[4];

    res += tr("开启通道：") + selBitToString(u16Temp.u16) + '\n';
    res += ((data[1]>>0)&0x3-1)?tr("充电"):("放电");
    res += tr(" 电流%1A").arg(uint8_t(Value[2]));
    res += tr(" 时间%1秒").arg(uint8_t(Value[5]));

    return res;
}

QString frmBalanceBox_M::autoBalValueToString(QByteArray data)
{
    QString res = "";
    union{
        uint16_t u16;
        uint8_t  u8[2];
    }u16Temp;

    u16Temp.u8[1] = Value[3];
    u16Temp.u8[0] = Value[4];

    res += tr("开启通道：") + selBitToString(u16Temp.u16) + '\n';
    res += ((data[1]>>0)&0x3-1)?tr("充电"):("放电");
    res += tr(" 电流%1A").arg(uint8_t(Value[2]));

    u16Temp.u8[1] = Value[5];
    u16Temp.u8[0] = Value[6];
    double dbTemp = double(u16Temp.u16)/1000;
    res += tr(" 目标电压%1V").arg(QString::number(dbTemp,'f',3));
    res += tr(" 冷却时间%1秒").arg(uint8_t(Value[5]));
    return res;
}

QString frmBalanceBox_M::selBitToString(uint16_t bit)
{
    QString res = "";
    for(int i = 0; i < 16; i++)
    {
        if(bit>>i & 0x01)
        {
            res += QString::number(i+1) + " ";
        }
    }
    if(res == "")
    {
        res = "none";
    }
    return res;
}


void frmBalanceBox_M::loadSendManuCmd()
{
    Value.clear();
    Value.append(char(0x88));

    union{
        uint16_t u16;
        uint8_t  u8[2];
    }u16Temp;

    Value.append(ui->cb_dirManu->currentIndex() + 1);
    Value.append(ui->sp_currManu->value());

    u16Temp.u16 = ui->chchker16->value();
    Value.append(u16Temp.u8[1]);
    Value.append(u16Temp.u8[0]);

    Value.append(ui->sp_timeManu->value());

    cmdLogOut(tr(" 指令发送 手动均衡 \n")
              + manuBalValueToString(Value) + "\n"
              + cmdDataToFrame(Value) + "\n"
              + "------------------------------",
              Qt::darkMagenta);
    emit valueChange(Value);
}

void frmBalanceBox_M::balCmdChange()
{
    //初次不切换
    if(firstStartFlag)
    {
        firstStartFlag = false;
        return;
    }

    //指令切换
    QString type = "";
    if(ui->chk_loopChange->isChecked())
    {
        //通道号自增
        if(ui->chk_chInc->isChecked())
        {
            ui->chchker16->setIncrease(ui->sp_chInc->value());
            type += tr("[通道号自增") + QString::number(ui->sp_chInc->value())+tr("]");
        }

        if(ui->chk_chReverse->isChecked())
        {
            ui->chchker16->setReverse();
            type += tr(" [通道反转") + tr("]");
        }
    }

    if(type != "")
    {
        cmdLogOut(tr(" 预选通道变化 \n") + type);
    }

    chBitCache  = ui->chchker16->value();
}

void frmBalanceBox_M::loadSendAutoCmd()
{
    Value.clear();
    Value.append(char(0xAA));

    union{
        uint16_t u16;
        uint8_t  u8[2];
    }u16Temp;

    Value.append(ui->cb_dirAuto->currentIndex() + 1);
    Value.append(ui->sp_currAuto->value());

    u16Temp.u16 = ui->chchker16->value();
    Value.append(u16Temp.u8[1]);
    Value.append(u16Temp.u8[0]);

    u16Temp.u16 = ui->sp_voltAuto->value() * 1000;
    Value.append(u16Temp.u8[1]);
    Value.append(u16Temp.u8[0]);

    Value.append(ui->sp_timeAuto->value());

    cmdLogOut(tr(" 指令发送 自动均衡 \n")
              + autoBalValueToString(Value) + "\n"
              + cmdDataToFrame(Value) + "\n"
              + "------------------------------",
              Qt::darkYellow);
    emit valueChange(Value);
}

void frmBalanceBox_M::reloadTimeLeft(void)
{
    leftCnt = ui->sp_loopCnt->value();
    singleGapMs = int64_t(ui->sp_gapTime->value()*1000)/TIMER_INTERVAL_MS*TIMER_INTERVAL_MS;//清double引入的小数

    double setGapTime = double(singleGapMs)/1000;

    ui->sp_gapTime->setValue(setGapTime);

    leftTimeMs = leftCnt*singleGapMs;

    updateTimeLeft(0);
}

void frmBalanceBox_M::updateTimeLeft(int msChange)
{
    leftTimeMs += msChange;
    // qDebug()<< leftTimeMs  << leftTimeMs%singleGapMs;
    int s = leftTimeMs/1000%60;
    int m = leftTimeMs/1000/60%60;
    int h = leftTimeMs/1000/60/60;

    QString timeStr = "";
    if(h != 0)
    {
        timeStr += QString(" %1H").arg(h);
    }
    if(m != 0)
    {
        timeStr += QString(" %1m").arg(m);
    }
    timeStr += QString(" %1s").arg(s);

    ui->lb_stopTime->setText(tr("剩余") + timeStr);
}

//----------------------------------------------------------------------timer槽----------------------------------------------------------------------
void frmBalanceBox_M::timerTimeOutHandle()
{
    if(((QTimer* )sender()) == timer)
    {
        /*== 正常的计时均衡循环 ==*/
        bool newCmdFlag = false;

        //---第一次进入---
        if(leftTimeMs == singleGapMs * leftCnt)
        {
            chBitCache  = ui->chchker16->value();
            newCmdFlag = true;
        }

        //---不循环的情况，实际上是让他无限循环不停止---
        if(!ui->chk_balCfgLoop->isChecked())
        {
            leftTimeMs  = 9090909090909;
            singleGapMs = 500;
        }

        //---停止条件---
        if(leftTimeMs <= 0)
        {
            if(ui->chk_balCfgLoop->isChecked())
            {
                ui->btn_BalStop->click();
                return;
            }
        }

        //---预组指令的通道号模组号确认---
        if(leftTimeMs%singleGapMs == 0)
        {
            balCmdChange();
            newCmdFlag = true;
        }

        //---指令发送--
        if(newCmdFlag != 0)
        {
            //手动均衡
            if(ui->chk_balCfgManu->isChecked())
            {
                loadSendManuCmd();
            }

            //自动均衡
            if(ui->chk_balCfgAuto->isChecked())
            {
                loadSendAutoCmd();
            }
        }

        if(ui->chk_balCfgLoop->isChecked())
        {
            updateTimeLeft(-TIMER_INTERVAL_MS);
        }
    }
    else if(((QTimer* )sender()) == timerAutoScan)
    {
        /*== 自动检测模式的均衡循环 ==*/
        if((lestAutoGap >= LEST_AUTO_GAP_MS)&&(currentBalMode == 0x00))
        {
            chBitCache  = ui->chchker16->value();
            lestAutoGap = 0;

            balCmdChange();

            //手动均衡
            if(ui->chk_balCfgManu->isChecked())
            {
                loadSendManuCmd();
            }

            //自动均衡
            if(ui->chk_balCfgAuto->isChecked())
            {
                loadSendAutoCmd();
            }
        }

        lestAutoGap += TIMER_AUTOSCAN_INTERVAL_MS;
    }

}

//----------------------------------------------------------------------控件槽函数----------------------------------------------------------------------

void frmBalanceBox_M::on_btn_BalStop_clicked()
{
    if(ui->chk_balCfgManu->isChecked()||ui->chk_balCfgAuto->isChecked())
    {
        ui->btn_BalStart->setEnabled(true);
    }
    selAllConfigEnable(true);
    cmdLogOut(tr("均衡结束"));
    timerAutoScan->stop();
    timer->stop();
    reloadTimeLeft();

    Value.clear();
    Value.append(char(0x00));
    Value.append(char(0x00));
    Value.append(char(0x00));
    Value.append(char(0x00));
    Value.append(char(0x00));
    Value.append(char(0x00));
    Value.append(char(0x00));
    Value.append(char(0x00));
    emit valueChange(Value);
}


void frmBalanceBox_M::on_btn_BalStart_clicked()
{
    if(ui->chk_balCfgManu->isChecked()||ui->chk_balCfgAuto->isChecked())
    {
        ui->btn_BalStart->setEnabled(false);
        ui->cmdOutput->clear();
        cmdLogOut(tr("均衡启动"));
        firstStartFlag = true;
        if(ui->chk_AutoLoop->isChecked())
        {
            lestAutoGap = LEST_AUTO_GAP_MS;
            timerAutoScan->start();
        }
        else
        {
            timer->start();
        }
    }
    selAllConfigEnable(false);
    save_config();

}

void frmBalanceBox_M::on_chk_balCfgManu_stateChanged(int arg1)
{
    if(ui->chk_balCfgManu->isChecked())
    {
        ui->chk_balCfgAuto->setChecked(false);
        ui->gp_balCfgManu->show();
    }
    else
    {
        ui->gp_balCfgManu->hide();
    }

    if(ui->chk_balCfgManu->isChecked()||ui->chk_balCfgAuto->isChecked())
    {
        ui->btn_BalStart->setEnabled(true);
    }
    else
    {
        ui->btn_BalStart->setEnabled(false);
    }
}


void frmBalanceBox_M::on_chk_balCfgAuto_stateChanged(int arg1)
{
    if(ui->chk_balCfgAuto->isChecked())
    {
        ui->chk_balCfgManu->setChecked(false);
        ui->gp_balCfgAuto->show();
    }
    else
    {
        ui->gp_balCfgAuto->hide();
    }

    if(ui->chk_balCfgManu->isChecked()||ui->chk_balCfgAuto->isChecked())
    {
        ui->btn_BalStart->setEnabled(true);
    }
    else
    {
        ui->btn_BalStart->setEnabled(false);
    }
}



void frmBalanceBox_M::on_chk_balCfgLoop_stateChanged(int arg1)
{
    if(ui->chk_balCfgLoop->isChecked())
    {
        ui->gp_balCfgLoop->show();
        reloadTimeLeft();
    }
    else
    {
        ui->gp_balCfgLoop->hide();
    }
}

void frmBalanceBox_M::on_btn_expend_clicked()
{
    if(ui->btn_expend->text() == ">")
    {
        ui->btn_expend->setText("<");
        ui->cmdOutput->show();
    }
    else
    {
        ui->btn_expend->setText(">");
        ui->cmdOutput->hide();
    }
}


void frmBalanceBox_M::on_sp_gapTime_textChanged(const QString &arg1)
{
    reloadTimeLeft();
}


void frmBalanceBox_M::on_sp_loopCnt_textChanged(const QString &arg1)
{
    reloadTimeLeft();
}

void frmBalanceBox_M::on_btn_setMaxCnt_clicked()
{
    ui->sp_loopCnt->setValue(ui->sp_loopCnt->maximum());
}


void frmBalanceBox_M::on_chk_loopChange_stateChanged(int arg1)
{
    if(ui->chk_loopChange->isChecked())
    {
        ui->gp_loopChange->show();
    }
    else
    {
        ui->gp_loopChange->hide();
    }
}


void frmBalanceBox_M::on_chk_keepTop_stateChanged(int arg1)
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


void frmBalanceBox_M::on_chk_AutoLoop_stateChanged(int arg1)
{
    if(ui->chk_AutoLoop->isChecked())
    {
        ui->gp_loopTime->setEnabled(false);
    }
    else
    {
        ui->gp_loopTime->setEnabled(true);
    }
}


void frmBalanceBox_M::on_chk_chReverse_stateChanged(int arg1)
{
    if(ui->chk_chReverse->isChecked())
    {
        ui->chk_chInc->setChecked(false);
    }
}


void frmBalanceBox_M::on_chk_chInc_stateChanged(int arg1)
{
    if(ui->chk_chInc->isChecked())
    {
        ui->chk_chReverse->setChecked(false);
    }
}

int frmBalanceBox_M::save_config() {
    QSettings* settings = new QSettings("balConfig.ini", QSettings::IniFormat);

    foreach(QCheckBox* chk, this->findChildren<QCheckBox* >())
    {
        if((!chk->objectName().isEmpty())&&(!chk->objectName().contains("chk_keepTop")))
        {
            settings->setValue(iniGroupStr + chk->objectName(), chk->isChecked());
        }
    }

    foreach(QSpinBox* sp, this->findChildren<QSpinBox* >())
    {
        if(!sp->objectName().isEmpty())
        {
            settings->setValue(iniGroupStr + sp->objectName(), sp->value());
        }
    }

    foreach(QDoubleSpinBox* dsp, this->findChildren<QDoubleSpinBox* >())
    {
        if(!dsp->objectName().isEmpty())
        {
            settings->setValue(iniGroupStr + dsp->objectName(), dsp->value());
        }
    }

    foreach(QComboBox* cb, this->findChildren<QComboBox* >())
    {
        if(!cb->objectName().isEmpty())
        {
            settings->setValue(iniGroupStr + cb->objectName(), cb->currentIndex());
        }
    }

    qDebug() << "save_config" << iniGroupStr;
    settings->deleteLater();
    return 0;
}
int frmBalanceBox_M::load_ui() {
    if(isLoadedUi)
    {
        return 0;
    }
    isLoadedUi = true;
    QSettings* settings = new QSettings("balConfig.ini", QSettings::IniFormat);

    foreach(QCheckBox* chk, this->findChildren<QCheckBox* >())
    {
        if((!chk->objectName().isEmpty())&&(!chk->objectName().contains("chk_keepTop")))
        {
            chk->setChecked(settings->value(iniGroupStr + chk->objectName(),"false").toBool());
        }
    }

    foreach(QSpinBox* sp, this->findChildren<QSpinBox* >())
    {
        if(!sp->objectName().isEmpty())
        {
            sp->setValue(settings->value(iniGroupStr + sp->objectName(),"0").toInt());
        }
    }

    foreach(QDoubleSpinBox* dsp, this->findChildren<QDoubleSpinBox* >())
    {
        if(!dsp->objectName().isEmpty())
        {
            dsp->setValue(settings->value(iniGroupStr + dsp->objectName(),"0").toDouble());
        }
    }

    foreach(QComboBox* cb, this->findChildren<QComboBox* >())
    {
        if(!cb->objectName().isEmpty())
        {
            cb->setCurrentIndex(settings->value(iniGroupStr + cb->objectName(),"0").toInt());
        }
    }

    qDebug() << "load_ui" << iniGroupStr;
    return 0;
}
