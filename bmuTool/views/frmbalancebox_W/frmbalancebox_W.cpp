#include "ui_frmbalancebox_W.h"
#include "frmbalancebox_W.h"
#include "myhelper.h"

#pragma warning(disable:4100)

#define TIMER_INTERVAL_MS            500
#define TIMER_AUTOSCAN_INTERVAL_MS   50

#define LEST_AUTO_GAP_MS             2000

frmBalanceBox_W::frmBalanceBox_W(QWidget *parent) : QDialog(parent), ui(new Ui::frmBalanceBox_W) {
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
    connect(timer,&QTimer::timeout,this,&frmBalanceBox_W::timerTimeOutHandle);

    timerAutoScan = new QTimer();
    timerAutoScan->setInterval(TIMER_AUTOSCAN_INTERVAL_MS);
    connect(timerAutoScan,&QTimer::timeout,this,&frmBalanceBox_W::timerTimeOutHandle);
    connect(this, &frmBalanceBox_W::valueChange, this, [this](){save_config();});

}

frmBalanceBox_W::~frmBalanceBox_W() {
    // delete m_timer;
    delete ui;
}

void frmBalanceBox_W::initStyle() {
    this->setWindowTitle(tr("均衡控制"));
    this->setWindowFlags(Qt::WindowCloseButtonHint);

}


void frmBalanceBox_W::open()
{
    this->layout()->setSizeConstraint(QLayout::SetFixedSize);
    QDialog::open();
}


bool frmBalanceBox_W::setNcellU(uint8_t u8_NcellU)
{
    if(u8_NcellU > 4 && u8_NcellU%4 == 0)
    {
        ui->chchkerSingle->setCellNum(u8_NcellU);
        cellNum = u8_NcellU;

        reloadTimeLeft();

        ui->sp_chInc->setMaximum(99);
        ui->sp_chInc->setMinimum(-99);
        ui->sp_chAl1->setMaximum(u8_NcellU/4);
        ui->sp_chAl2->setMaximum(u8_NcellU/4);

        ui->sp_chgCellId->setMaximum(u8_NcellU);
        ui->sp_dsgCellId->setMaximum(u8_NcellU);

    }
    else
    {
        return false;
    }

}

void frmBalanceBox_W::updateVoltData(double* cellV)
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

void frmBalanceBox_W::selAllConfigEnable(bool set)
{
    ui->gp_balCfgManu->setEnabled(set);
    ui->gp_balCfgAuto->setEnabled(set);
    ui->gp_balCfgLoop->setEnabled(set);

    ui->chk_balCfgManu->setEnabled(set);
    ui->chk_balCfgAuto->setEnabled(set);
    ui->chk_balCfgLoop->setEnabled(set);
}

void frmBalanceBox_W::cmdLogOut(QString cmd)
{
    ui->cmdOutput->setTextColor(Qt::black);
    QDateTime dateTime= QDateTime::currentDateTime();
    QString outStr = dateTime .toString("hh:mm:ss-zzz");
    outStr = outStr + " >>>> " + cmd;
    ui->cmdOutput->append(outStr);
    ui->cmdOutput->setTextColor(Qt::black);
}

void frmBalanceBox_W::cmdLogOut(QString cmd, QColor c)
{
    ui->cmdOutput->setTextColor(c);
    QDateTime dateTime= QDateTime::currentDateTime();
    QString outStr = dateTime .toString("hh:mm:ss-zzz");
    outStr = outStr + " >>>> " + cmd;
    ui->cmdOutput->append(outStr);
    ui->cmdOutput->setTextColor(Qt::black);
}

QString frmBalanceBox_W::cmdDataToFrame(QByteArray data)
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

QString frmBalanceBox_W::manuBalValueToString(QByteArray data)
{
    union
    {
        struct
        {
            unsigned A:4;
            unsigned B:4;
            unsigned C:4;
            unsigned D:4;
        }bits;
        uint8_t  bytes[2];
        uint16_t word;
    }temp16;

    QString res[4];

    temp16.bytes[1] = data[1];
    temp16.bytes[0] = data[2];
    res[0] = tr("A 组 通道%1").arg(temp16.bits.A+1 + 0*cellNum/4,2,10,QLatin1Char('0')).toUpper();
    res[1] = tr("B 组 通道%1").arg(temp16.bits.B+1 + 1*cellNum/4,2,10,QLatin1Char('0')).toUpper();
    res[2] = tr("C 组 通道%1").arg(temp16.bits.C+1 + 2*cellNum/4,2,10,QLatin1Char('0')).toUpper();
    res[3] = tr("D 组 通道%1").arg(temp16.bits.D+1 + 3*cellNum/4,2,10,QLatin1Char('0')).toUpper();

    res[0] += ((data[3]>>0)&0x3-1)?tr("充电"):("放电");
    res[1] += ((data[3]>>2)&0x3-1)?tr("充电"):("放电");
    res[2] += ((data[3]>>4)&0x3-1)?tr("充电"):("放电");
    res[3] += ((data[3]>>6)&0x3-1)?tr("充电"):("放电");

    temp16.bytes[1] = data[4];
    temp16.bytes[0] = data[5];
    res[0] += tr("  电流%1A").arg(temp16.bits.A);
    res[1] += tr("  电流%1A").arg(temp16.bits.B);
    res[2] += tr("  电流%1A").arg(temp16.bits.C);
    res[3] += tr("  电流%1A").arg(temp16.bits.D);

    temp16.bytes[1] = data[6];
    temp16.bytes[0] = data[7];
    res[0] += tr("  时间%1秒").arg(temp16.bits.A);
    res[1] += tr("  时间%1秒").arg(temp16.bits.B);
    res[2] += tr("  时间%1秒").arg(temp16.bits.C);
    res[3] += tr("  时间%1秒").arg(temp16.bits.D);

    return res[0] + '\n' + res[1] + '\n' + res[2] + '\n' + res[3];
}

QString frmBalanceBox_W::autoBalValueToString(QByteArray data)
{
    QString res = "";
    res += tr("充电BMU%1").arg(data[1],2,10,QLatin1Char('0')).toUpper();
    res += tr(" ch%1").arg(data[2]+1,2,10,QLatin1Char('0')).toUpper();
    res += tr(" %1A， ").arg(int(data[3]));

    res += tr("放电BMU%1").arg(data[4],2,10,QLatin1Char('0')).toUpper();
    res += tr(" ch%1").arg(data[5]+1,2,10,QLatin1Char('0')).toUpper();
    res += tr(" %1A， ").arg(int(data[6]));

    res += tr(" 均衡时间%1秒").arg(int(data[7]));
    return res;
}


void frmBalanceBox_W::loadSendManuCmd()
{
    Value.clear();
    Value.append(char(0x88));

    uint64_t bit1   =1U;
    union
    {
        struct
        {
            unsigned A:4;
            unsigned B:4;
            unsigned C:4;
            unsigned D:4;
        }bits;
        uint8_t  bytes[2];
        uint16_t word;
    }temp16;
    int tempValue[4];

    for(int mod = 0; mod < 4; mod++)
    {
        tempValue[mod] = 0;
        for(int i = 0; i < cellNum/4; i++)
        {
            if(chBitCache&(bit1 << (i+cellNum/4*mod)))
            {
                tempValue[mod] = i;
            }
        }
    }
    temp16.bits.A = tempValue[0];
    temp16.bits.B = tempValue[1];
    temp16.bits.C = tempValue[2];
    temp16.bits.D = tempValue[3];
    Value.append(char(temp16.bytes[1]));
    Value.append(char(temp16.bytes[0]));

    uint8_t temp8 = ((ui->cb_dirA->currentIndex() + 1) << 0)
                  + ((ui->cb_dirB->currentIndex() + 1) << 2)
                  + ((ui->cb_dirC->currentIndex() + 1) << 4)
                  + ((ui->cb_dirD->currentIndex() + 1) << 6);
    Value.append(char(temp8));

    temp16.bits.A = ui->sp_currA->value();
    temp16.bits.B = ui->sp_currB->value();
    temp16.bits.C = ui->sp_currC->value();
    temp16.bits.D = ui->sp_currD->value();
    Value.append(char(temp16.bytes[1]));
    Value.append(char(temp16.bytes[0]));

    temp16.bits.A = ui->sp_timeA->value();
    temp16.bits.B = ui->sp_timeB->value();
    temp16.bits.C = ui->sp_timeC->value();
    temp16.bits.D = ui->sp_timeD->value();
    Value.append(char(temp16.bytes[1]));
    Value.append(char(temp16.bytes[0]));


    cmdLogOut(tr(" 指令发送 手动均衡 \n")
              + manuBalValueToString(Value) + "\n"
              + cmdDataToFrame(Value) + "\n"
              + "------------------------------",
              Qt::darkMagenta);
    emit valueChange(Value);
}

void frmBalanceBox_W::balCmdChange()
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
            ui->chchkerSingle->setIncrease(ui->sp_chInc->value());
            type += tr("[通道号自增") + QString::number(ui->sp_chInc->value())+tr("]");

            if(ui->chk_dsgchgReverse->isChecked()&&++loopCnt>=cellNum/4)
            {
                loopCnt = 0;
                ui->cb_dirA->setCurrentIndex(!ui->cb_dirA->currentIndex());
                ui->cb_dirB->setCurrentIndex(!ui->cb_dirB->currentIndex());
                ui->cb_dirC->setCurrentIndex(!ui->cb_dirC->currentIndex());
                ui->cb_dirD->setCurrentIndex(!ui->cb_dirD->currentIndex());
                type += tr(" [充放电反转") + tr("]");
            }
        }

        if(ui->chk_chAl->isChecked())
        {
            if(alSel == 1)
            {
                ui->chchkerSingle->setEachChByOffset(ui->sp_chAl1->value() - 1);
                alSel = 2;
                type += tr("[通道号交替第一组") + tr("]");
            }
            else
            {
                ui->chchkerSingle->setEachChByOffset(ui->sp_chAl2->value() - 1);
                alSel = 1;
                type += tr("[通道号交替第二组") + tr("]");
            }
            if(ui->chk_dsgchgReverse->isChecked()&&++loopCnt>=2)
            {
                loopCnt = 0;
                ui->cb_dirA->setCurrentIndex(!ui->cb_dirA->currentIndex());
                ui->cb_dirB->setCurrentIndex(!ui->cb_dirB->currentIndex());
                ui->cb_dirC->setCurrentIndex(!ui->cb_dirC->currentIndex());
                ui->cb_dirD->setCurrentIndex(!ui->cb_dirD->currentIndex());
                type += tr(" [充放电反转") + tr("]");
            }
        }
    }





    if(type != "")
    {
        cmdLogOut(tr(" 预选通道变化 \n") + type);
    }

    chBitCache  = ui->chchkerSingle->value();
}

void frmBalanceBox_W::loadSendAutoCmd()
{
    Value.clear();
    Value.append(char(0xAA));

    Value.append(char(ui->sp_chgBmuId->value()));
    Value.append(char(ui->sp_chgCellId->value()-1));
    Value.append(char(ui->sp_chgCurr->value()));

    Value.append(char(ui->sp_dsgBmuId->value()));
    Value.append(char(ui->sp_dsgCellId->value()-1));
    Value.append(char(ui->sp_dsgCurr->value()));

    Value.append(char(ui->sp_AutoBalTime->value()));

    if((Value[1]==Value[4])&&(Value[2]==Value[5]))
    {
        cmdLogOut(tr(" 错误指令 自动均衡 \n")
                  + tr("同一个通道无法同时充电和放电 \n")
                  + "------------------------------",
                  Qt::darkYellow);
    }
    else
    {
        cmdLogOut(tr(" 指令发送 自动均衡 \n")
                  + autoBalValueToString(Value) + "\n"
                  + cmdDataToFrame(Value) + "\n"
                  + "------------------------------",
                  Qt::darkYellow);
        emit valueChange(Value);
    }
}

void frmBalanceBox_W::reloadTimeLeft(void)
{
    leftCnt = ui->sp_loopCnt->value();
    singleGapMs = int64_t(ui->sp_gapTime->value()*1000)/TIMER_INTERVAL_MS*TIMER_INTERVAL_MS;//清double引入的小数

    double setGapTime = double(singleGapMs)/1000;

    ui->sp_gapTime->setValue(setGapTime);

    leftTimeMs = leftCnt*singleGapMs;

    updateTimeLeft(0);
}

void frmBalanceBox_W::updateTimeLeft(int msChange)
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
void frmBalanceBox_W::timerTimeOutHandle()
{
    if(((QTimer* )sender()) == timer)
    {
        /*== 正常的计时均衡循环 ==*/
        bool newCmdFlag = false;

        //---第一次进入---
        if(leftTimeMs == singleGapMs * leftCnt)
        {
            chBitCache  = ui->chchkerSingle->value();
            loopCnt = 0;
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
        //---第一次进入---

        if((lestAutoGap >= LEST_AUTO_GAP_MS)&&(currentBalMode == 0x00))
        {
            chBitCache  = ui->chchkerSingle->value();
            lestAutoGap = 0;
            //手动均衡
            if(ui->chk_balCfgManu->isChecked())
            {
                balCmdChange();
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

void frmBalanceBox_W::on_btn_BalStop_clicked()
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


void frmBalanceBox_W::on_btn_BalStart_clicked()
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

void frmBalanceBox_W::on_chk_balCfgManu_stateChanged(int arg1)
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


void frmBalanceBox_W::on_chk_balCfgAuto_stateChanged(int arg1)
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

    if(ui->chk_balCfgAuto->isChecked())
    {
        ui->chk_loopChange->setEnabled(false);
        ui->gp_loopChange->setEnabled(false);
    }
    else
    {
        ui->chk_loopChange->setEnabled(true);
        ui->gp_loopChange->setEnabled(true);
    }
}



void frmBalanceBox_W::on_chk_balCfgLoop_stateChanged(int arg1)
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

void frmBalanceBox_W::on_btn_expend_clicked()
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


void frmBalanceBox_W::on_sp_gapTime_textChanged(const QString &arg1)
{
    reloadTimeLeft();
}


void frmBalanceBox_W::on_sp_loopCnt_textChanged(const QString &arg1)
{
    reloadTimeLeft();
}

void frmBalanceBox_W::on_btn_setMaxCnt_clicked()
{
    ui->sp_loopCnt->setValue(ui->sp_loopCnt->maximum());
}


void frmBalanceBox_W::on_chk_loopChange_stateChanged(int arg1)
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


void frmBalanceBox_W::on_chk_keepTop_stateChanged(int arg1)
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


void frmBalanceBox_W::on_chk_AutoLoop_stateChanged(int arg1)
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


void frmBalanceBox_W::on_chk_chInc_stateChanged(int arg1)
{
    if(ui->chk_chInc->isChecked())
    {
        if(ui->chk_chAl->isChecked())
        {
            ui->chk_chAl->setChecked(false);
        }
    }

}


void frmBalanceBox_W::on_chk_chAl_stateChanged(int arg1)
{
    if(ui->chk_chAl->isChecked())
    {
        if(ui->chk_chInc->isChecked())
        {
            ui->chk_chInc->setChecked(false);
        }
    }
}

int frmBalanceBox_W::save_config() {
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
int frmBalanceBox_W::load_ui() {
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
