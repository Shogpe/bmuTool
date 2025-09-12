#include "ui_frmbalancebox_WP.h"
#include "frmbalancebox_WP.h"
//#include "iconhelper.h"
#include "myhelper.h"

#pragma warning(disable:4100)

#define TIMER_INTERVAL_MS   500

#define BAL_STOP      0xE1
#define BAL_MOD   0xE2
#define BAL_CH(m) (0xE3+m)
frmBalanceBox_WP::frmBalanceBox_WP(QWidget *parent) : QDialog(parent), ui(new Ui::frmBalanceBox_WP) {
    ui->setupUi(this);
    this->initStyle();
    this->setAttribute(Qt::WA_QuitOnClose,false);

    ui->chk_balCfgInside->setCheckState(Qt::Unchecked);
    ui->chk_balCfgOutside->setCheckState(Qt::Unchecked);
    ui->chk_balCfgLoop->setCheckState(Qt::Unchecked);
    ui->gp_balCfgInside->hide();
    ui->gp_balCfgOutside->hide();
    ui->gp_balCfgLoop->hide();

    ui->btn_expend->setText(">");
    ui->cmdOutput->hide();

    ui->gp_loopVolt->hide();
    ui->gp_loopInside->hide();
    ui->gp_loopOutside->hide();

    ui->btn_BalStart->setEnabled(false);

    ui->sp_gapTime->setSingleStep(double(TIMER_INTERVAL_MS)/1000);

    timer = new QTimer();
    timer->setInterval(TIMER_INTERVAL_MS);
    connect(timer,&QTimer::timeout,this,&frmBalanceBox_WP::timerTimeOutHandle);
    connect(this, &frmBalanceBox_WP::valueChange, this, [this](){save_config();});

}

frmBalanceBox_WP::~frmBalanceBox_WP() {
    // delete m_timer;
    delete ui;
}

enum BALANCE_MODE_WP {
    BALANCE_ALL_STOP        = 0x0,
    BALANCE_MODULE_ONLY     = 0x55,
    BALANCE_MULTIPLE        = 0xFF,
    BALANCE_CHANNELS_ONLY   = 0xAA,
};

void frmBalanceBox_WP::initStyle() {
    this->setWindowTitle(tr("均衡控制"));
    this->setWindowFlags(Qt::WindowCloseButtonHint);

}


void frmBalanceBox_WP::open()
{
    this->layout()->setSizeConstraint(QLayout::SetFixedSize);
    QDialog::open();
}


bool frmBalanceBox_WP::setNcellU(uint8_t u8_NcellU)
{
    if(u8_NcellU > 4 && u8_NcellU%4 == 0)
    {
        ui->chchker->setCellNum(u8_NcellU);
        cellNum = u8_NcellU;

        calVoltInfor();
        reloadTimeLeft();

        ui->sp_chInc->setMaximum(u8_NcellU/4 - 1);
        ui->sp_chInc->setMinimum(-u8_NcellU/4 + 1);

    }
    else
    {
        return false;
    }

}

void frmBalanceBox_WP::updateVoltData(double* cellV)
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

void frmBalanceBox_WP::selAllConfigEnable(bool set)
{
    ui->gp_balCfgInside->setEnabled(set);
    ui->gp_balCfgOutside->setEnabled(set);
    ui->gp_balCfgLoop->setEnabled(set);

    ui->chk_balCfgInside->setEnabled(set);
    ui->chk_balCfgOutside->setEnabled(set);
    ui->chk_balCfgLoop->setEnabled(set);
}

void frmBalanceBox_WP::cmdLogOut(QString cmd)
{
    ui->cmdOutput->setTextColor(Qt::black);
    QDateTime dateTime= QDateTime::currentDateTime();
    QString outStr = dateTime .toString("hh:mm:ss-zzz");
    outStr = outStr + " >>>> " + cmd;
    ui->cmdOutput->append(outStr);
    ui->cmdOutput->setTextColor(Qt::black);
}

void frmBalanceBox_WP::cmdLogOut(QString cmd, QColor c)
{
    ui->cmdOutput->setTextColor(c);
    QDateTime dateTime= QDateTime::currentDateTime();
    QString outStr = dateTime .toString("hh:mm:ss-zzz");
    outStr = outStr + " >>>> " + cmd;
    ui->cmdOutput->append(outStr);
    ui->cmdOutput->setTextColor(Qt::black);
}

QString frmBalanceBox_WP::cmdDataToFrame(QByteArray data)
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

QString frmBalanceBox_WP::selBitToString(uint64_t bit)
{
    QString res = "";
    for(int i = 0; i < 64; i++)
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

QString frmBalanceBox_WP::selBitToString(uint8_t bit)
{
    QString res = "";
    for(int i = 0; i < 4; i++)
    {
        if(bit>>i & 0x01)
        {
            res += QString(i+'A') + " ";
        }
    }
    if(res == "")
    {
        res = "none";
    }
    return res;
}

void frmBalanceBox_WP::calVoltInfor(void)
{
    double refCellVolt = ui->sp_modVolt->value() / cellNum * 4;
    double refModVolt = ui->sp_cellVolt->value() * cellNum / 4;
    ui->lb_cellVolt->setText(tr("(参考单体平均电压%1V)").arg(QString::number(refCellVolt,'f',2)));
    ui->lb_modVolt->setText(tr("(参考模组总压%1V)").arg(QString::number(refModVolt,'f',2)));
}

void frmBalanceBox_WP::reloadTimeLeft(void)
{
    leftCnt = ui->sp_loopCnt->value();
    singleGapMs = int64_t(ui->sp_gapTime->value()*1000)/TIMER_INTERVAL_MS*TIMER_INTERVAL_MS;//清double引入的小数

    double setGapTime = double(singleGapMs)/1000;

    ui->sp_gapTime->setValue(setGapTime);

    leftTimeMs = leftCnt*singleGapMs;

    updateTimeLeft(0);
}

void frmBalanceBox_WP::updateTimeLeft(int msChange)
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


void frmBalanceBox_WP::getChVoltProtectBit(bool newCmdFlag)
{
    uint64_t res = 0x0000000000000000;

    QString protectList = "";

    if(newCmdFlag)
    {
        protectList += "已保护的通道: 开启前关闭\n";
        chBitProtect = 0;
        double voltMin = ui->sp_cellVolt->value() - ui->sp_cellVolt_diff->value();
        //新指令关心开启条件 voltMin
        for(int idx = 0; idx < cellNum; idx++)
        {
            if( cellVolt[idx] >= voltMin )
            {
                res |= (uint64_t(0x01)<<idx) & chBitCache;
            }
        }
    }
    else
    {
        protectList += "已保护的通道: 均衡中关闭\n";
        double voltMax = ui->sp_cellVolt->value() + ui->sp_cellVolt_diff->value();
        //平时的检测关心关闭条件 voltMax
        for(int idx = 0; idx < cellNum; idx++)
        {
            if( cellVolt[idx] >= voltMax)
            {
                res |= (uint64_t(0x01)<<idx) & chBitCache;
            }
        }
    }

    if(res!=0 && chBitProtect != res)
    {
        chBitProtect = res;
        protectList += selBitToString(res);
        cmdLogOut(protectList,Qt::darkRed);

    }
}

void frmBalanceBox_WP::getModVoltProtectBit(bool newCmdFlag)
{
    uint8_t res = 0x00;
    QString protectList = "";
    if(newCmdFlag)
    {
        protectList += "已保护的模组: 开启前关闭\n";
        modBitProtect = 0;
        double voltMin = ui->sp_modVolt->value() - ui->sp_modVolt_diff->value();
        //新指令关心开启条件 voltMin
        for(int idx = 0; idx < 4; idx++)
        {
            if( modVolt[idx] >= voltMin)
            {
                res |= (0x01<<idx) & modBitCache;
            }
        }
    }
    else
    {
        protectList += "已保护的模组: 均衡中关闭\n";
        double voltMax = ui->sp_modVolt->value() + ui->sp_modVolt_diff->value();
        //平时的检测关心关闭条件 voltMax
        for(int idx = 0; idx < 4; idx++)
        {
            if( modVolt[idx] >= voltMax )
            {
                res |= (0x01<<idx) & modBitCache;
            }
        }
    }

    if(res!=0 && modBitProtect != res)
    {
        modBitProtect = res;
        protectList += selBitToString(res);
        cmdLogOut(protectList,Qt::darkRed);
        cmdLogOut(tr("当前总压信息:\n")
                  + QString("A:%1V  ").arg(QString::number(modVolt[0],'f',2))
                  + QString("B:%1V  ").arg(QString::number(modVolt[1],'f',2))
                  + QString("C:%1V  ").arg(QString::number(modVolt[2],'f',2))
                  + QString("D:%1V  ").arg(QString::number(modVolt[3],'f',2)));
    }
}

void frmBalanceBox_WP::loadSendModCmd()
{
    Value.clear();

    uint8_t data = 0x00;
    for(int i = 0; i < 4; i++)
    {
        if(((modBitCache >> i)&0x01) == 0x01)
        {
            data |= 0x02 << 2*i;
        }
    }
    Value.append(data);
    Value.append(char(0x00));
    Value.append(char(0x00));
    Value.append(char(0x00));
    Value.append(char(0x00));
    Value.append(char(0x00));

    cmdLogOut(" 指令发送 整模组均衡:\n"
              + modBalValueToString(Value,BAL_MOD) + "\n"
              + cmdDataToFrame(Value) + "\n"
              + "------------------------------",
              Qt::darkYellow);
    emit valueChange(Value,BAL_MOD);
}

void frmBalanceBox_WP::loadSendChsCmd()
{


    union
    {
        uint64_t word;
        uint8_t  buf[8];
    }data64;

    data64.word = chBitCache;

    uint8_t gNum = cellNum/4;
    uint16_t gMask = 0;
    for(int i = 0; i < gNum; i++)
    {
        gMask |= 0x01<<i;
    }
    for(int i = 0; i < 4; i++)
    {
        Value.clear();
        data64.word = 0;
        uint16_t bitSel = (chBitCache>>i*gNum)&gMask;
        for(int ch = 0; ch < gNum; ch++)
        {
            if(((bitSel>>ch)&0x01) == 0x01)
            {
                data64.word |= 0x02<<ch*2;
            }

        }
        for(int i = 7; i >= 0; i--)
        {
            Value.append(data64.buf[i]);
        }
        cmdLogOut(" 指令发送 通道均衡:\n"
                  + chsBalValueToString(Value,BAL_CH(i)) + "\n"
                  + cmdDataToFrame(Value) + "\n"
                  + "------------------------------",
                  Qt::darkMagenta);
        emit valueChange(Value,BAL_CH(i));

    }

}

QString frmBalanceBox_WP::modBalValueToString(QByteArray data,uint8_t mode)
{
    QString res = "";
    if(mode != BAL_MOD)
    {
        return tr("异常配置");
    }
    if(data.size() == 0)
    {
        return tr("异常配置");
    }

    uint8_t u8Temp = uint8_t(data[0]);

    for(int i= 0; i < 4; i++)
    {
        uint8_t bit2 = (u8Temp>>(i*2))&0x03;
        QString cmd = "";
        switch(bit2)
        {
            case 0x00:
            cmd = tr("停止");
            break;

            case 0x01:
            cmd = tr("放电");
            break;

            case 0x02:
            cmd = tr("充电");
            break;

            case 0x03:
            cmd = tr("无效");
            break;
        }

        res += tr("模块") + QString(i+'A') + cmd + "  ";
    }
    return res;
}

QString frmBalanceBox_WP::chsBalValueToString(QByteArray data,uint8_t mode)
{
    QString res = "";
    if(mode != BAL_CH(0) && mode != BAL_CH(1) && mode != BAL_CH(2) && mode != BAL_CH(3))
    {
        return tr("异常配置");
    }
    if(data.size() == 0)
    {
        return tr("异常配置");
    }

    res += tr("模块") + QString(mode - BAL_CH(0) +'A') + ":";
    union
    {
        uint64_t word;
        uint8_t  buf[8];
    }data64;
    for(int i = 7; i >= 0; i--)
    {
        data64.buf[i] = data[7-i];
    }
    uint8_t gNum = cellNum/4;
    QString cmd = "";
    for(int ch = 0; ch < gNum; ch++)
    {
        uint8_t bit2 = (data64.word>>(ch*2))&0x03;
        switch(bit2)
        {
            case 0x00:
            cmd = tr("-停止");
            break;

            case 0x01:
            cmd = tr("-放电");
            break;

            case 0x02:
            cmd = tr("-充电");
            break;

            case 0x03:
            cmd = tr("-无效");
            break;
        }
        res += QString::number(ch+1)  + cmd + "  ";
    }



    return res;
}

//----------------------------------------------------------------------timer槽----------------------------------------------------------------------
void frmBalanceBox_WP::timerTimeOutHandle()
{
    bool newCmdFlag = false;

    //---第一次进入---
    if(leftTimeMs == singleGapMs * leftCnt)
    {
        chBitCache  = ui->chchker->value();
        modBitCache = ui->modchker->value();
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
        if(firstStartFlag)
        {
            //第一次不切换
            firstStartFlag = false;
        }
        else
        {
            //指令切换
            QString type = "";
            if(ui->chk_loopChange->isChecked())
            {
                //通道号自增
                if(ui->chk_chInc->isChecked())
                {
                    ui->chchker->setIncrease(ui->sp_chInc->value());
                    type += tr("[通道号自增") + QString::number(ui->sp_chInc->value())+tr("]");
                }

                //通道号反转
                if(ui->chk_chReverse->isChecked())
                {
                    ui->chchker->setReverse();
                    type += tr("[通道号反转]");
                }

                //模组号反转
                if(ui->chk_modReverse->isChecked())
                {
                    ui->modchker->setReverse();
                    type += tr("[模组号反转]");
                }
            }

            if(type != "")
            {
                cmdLogOut(tr(" 预选通道变化 \n") + type);
            }

            chBitCache  = ui->chchker->value();
            modBitCache = ui->modchker->value();
            newCmdFlag = true;
        }
    }

    //---预组指令的电压确认---
    if(ui->chk_loopVolt->isChecked())
    {
        //电压检查
        if(ui->chk_balCfgInside->isChecked())
        {

            getChVoltProtectBit(newCmdFlag);
            chBitCache  = chBitCache&(~chBitProtect);
        }

        if(ui->chk_balCfgOutside->isChecked())
        {
            getModVoltProtectBit(newCmdFlag);
            modBitCache = modBitCache&(~modBitProtect);
        }
    }

    //---指令发送--
    if(newCmdFlag != 0)
    {
        if(ui->chk_balCfgInside->isChecked())
        {
            loadSendChsCmd();
        }
        QThread::msleep(20);
        if(ui->chk_balCfgOutside->isChecked())
        {
            loadSendModCmd();
        }
    }

    if(ui->chk_balCfgLoop->isChecked())
    {
        updateTimeLeft(-TIMER_INTERVAL_MS);
    }
}

//----------------------------------------------------------------------控件槽函数----------------------------------------------------------------------

void frmBalanceBox_WP::on_btn_BalStop_clicked()
{
    if(ui->chk_balCfgInside->isChecked()||ui->chk_balCfgOutside->isChecked())
    {
        ui->btn_BalStart->setEnabled(true);
    }
    selAllConfigEnable(true);
    cmdLogOut(tr("均衡结束"));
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
    emit valueChange(Value,BAL_STOP);
}


void frmBalanceBox_WP::on_btn_BalStart_clicked()
{
    if(ui->chk_balCfgInside->isChecked()||ui->chk_balCfgOutside->isChecked())
    {
        firstStartFlag = true;
        ui->btn_BalStart->setEnabled(false);
        ui->cmdOutput->clear();
        cmdLogOut(tr("均衡启动"));
        timer->start();
    }
    selAllConfigEnable(false);
    save_config();

}


void frmBalanceBox_WP::on_chk_balCfgOutside_stateChanged(int arg1)
{
    if(ui->chk_balCfgOutside->isChecked())
    {
        ui->gp_balCfgOutside->show();
    }
    else
    {
        ui->gp_balCfgOutside->hide();
    }
    if(ui->chk_balCfgInside->isChecked()||ui->chk_balCfgOutside->isChecked())
    {
        ui->btn_BalStart->setEnabled(true);
    }
    else
    {
        ui->btn_BalStart->setEnabled(false);
    }
}


void frmBalanceBox_WP::on_chk_balCfgInside_stateChanged(int arg1)
{
    if(ui->chk_balCfgInside->isChecked())
    {
        ui->gp_balCfgInside->show();
    }
    else
    {
        ui->gp_balCfgInside->hide();
    }
    if(ui->chk_balCfgInside->isChecked()||ui->chk_balCfgOutside->isChecked())
    {
        ui->btn_BalStart->setEnabled(true);
    }
    else
    {
        ui->btn_BalStart->setEnabled(false);
    }
}


void frmBalanceBox_WP::on_chk_balCfgLoop_stateChanged(int arg1)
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

void frmBalanceBox_WP::on_btn_expend_clicked()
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


void frmBalanceBox_WP::on_sp_gapTime_textChanged(const QString &arg1)
{
    reloadTimeLeft();
}


void frmBalanceBox_WP::on_sp_loopCnt_textChanged(const QString &arg1)
{
    reloadTimeLeft();
}


void frmBalanceBox_WP::on_sp_cellVolt_textChanged(const QString &arg1)
{
    calVoltInfor();
}


void frmBalanceBox_WP::on_sp_modVolt_textChanged(const QString &arg1)
{
    calVoltInfor();
}


void frmBalanceBox_WP::on_btn_setMaxCnt_clicked()
{
    ui->sp_loopCnt->setValue(ui->sp_loopCnt->maximum());
}


void frmBalanceBox_WP::on_chk_chInc_stateChanged(int arg1)
{
    if(ui->chk_chInc->isChecked())
    {
        ui->chk_chReverse->setChecked(false);
    }
}


void frmBalanceBox_WP::on_chk_chReverse_stateChanged(int arg1)
{
    if(ui->chk_chReverse->isChecked())
    {
        ui->chk_chInc->setChecked(false);
    }
}

void frmBalanceBox_WP::on_chk_loopVolt_stateChanged(int arg1)
{
    if(ui->chk_loopVolt->isChecked())
    {
        ui->gp_loopVolt->show();
    }
    else
    {
        ui->gp_loopVolt->hide();
    }
}


void frmBalanceBox_WP::on_chk_loopChange_stateChanged(int arg1)
{
    if(ui->chk_loopChange->isChecked())
    {
        ui->gp_loopInside->show();
        ui->gp_loopOutside->show();
    }
    else
    {
        ui->gp_loopInside->hide();
        ui->gp_loopOutside->hide();
    }
}


void frmBalanceBox_WP::on_chk_keepTop_stateChanged(int arg1)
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

int frmBalanceBox_WP::save_config() {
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
int frmBalanceBox_WP::load_ui() {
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


