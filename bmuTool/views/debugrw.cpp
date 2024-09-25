#include "debugrw.h"
#include "qdatetime.h"
#include "ui_debugrw.h"
#include "myHelper.h"

DebugRW::DebugRW(QWidget *parent) : QWidget(parent), ui(new Ui::DebugRW)
{
    ui->setupUi(this);
    ui->gp_wBytes->hide();
    ui->gp_wBits->hide();
    ui->pb_write->setEnabled(false);

}

DebugRW::~DebugRW() { delete ui; }




void DebugRW::logOut(bool bRWFlag)//bRWFlag: 0-R,1-W
{
    QDateTime dateTime= QDateTime::currentDateTime();
    QString time = dateTime.toString("hh:mm:ss-zzz");
    if(bRWFlag == false)
    {
        ui->log->append("-------------\n" + time + " 读取数据：");
        if(rData.length() == 0)
        {
            ui->log->append("失败\n-------------");
            return;
        }
        QString line = "";
        uint32_t baseAddr = rAddr;
        int len = ui->sp_rLen->value();
        for(int idx = 0; idx < rData.length() && idx < len; idx++)
        {
            if(idx%8 == 0)
            {
                line = QString(" 0x%1 : ").arg(baseAddr + idx,8,16,QLatin1Char('0')).toUpper();
            }
            line += QString(" ") + QString(" %1").arg(uint8_t(rData[idx]),2,16,QLatin1Char('0')).toUpper();

            if(idx == rData.length()-1 || idx == len-1 || idx%8 == 7)
            {
                ui->log->append(line);
            }
        }
        ui->log->append("-------------\n");
    }
    else
    {
        if(ui->chk_wBits->isChecked())
        {
            ui->log->append("-------------\n" + time + " 按比特写入数据：");
            if(wDoneFlag == false)
            {
                ui->log->append("失败\n-------------");
                return;
            }
            else
            {
                QString line = "";
                line += QString(" ") + QString("掩码：%1    ").arg(uint8_t(wMask),2,16,QLatin1Char('0')).toUpper();
                line += QString(" ") + QString("位值：%1    ").arg(uint8_t(wBits),2,16,QLatin1Char('0')).toUpper();
                ui->log->append(line);
                ui->log->append("-------------\n");
            }
        }
        if(ui->chk_wBytes->isChecked())
        {
            ui->log->append("-------------\n" + time + " 按字节写入数据：");
            if(wDoneFlag == false)
            {
                ui->log->append("失败\n-------------");
                return;
            }
            else
            {
                QString line = "";
                uint32_t baseAddr = wAddr;
                for(int idx = 0; idx < wData.length(); idx++)
                {
                    if(idx%8 == 0)
                    {
                        line = QString(" 0x%1 : ").arg(baseAddr + idx,8,16,QLatin1Char('0')).toUpper();
                    }
                    line += QString(" ") + QString(" %1").arg(uint8_t(wData[idx]),2,16,QLatin1Char('0')).toUpper();

                    if(idx == wData.length()-1 || idx%8 == 7)
                    {
                        ui->log->append(line);
                    }
                }
                ui->log->append("-------------\n");
            }
        }
    }

}

void DebugRW::logOut(QString str)
{
    ui->log->append(">>" + str);
}



void DebugRW::on_chk_wBytes_stateChanged(int arg1)
{
    if(ui->chk_wBytes->isChecked())
    {
        ui->gp_wBytes->show();
        ui->gp_wBits->hide();
        ui->chk_wBits->setChecked(false);
        ui->pb_write->setEnabled(true);
    }
    if((!ui->chk_wBits->isChecked())&&(!ui->chk_wBytes->isChecked()))
    {
        ui->pb_write->setEnabled(false);
    }
}


void DebugRW::on_chk_wBits_stateChanged(int arg1)
{
    if(ui->chk_wBits->isChecked())
    {
        ui->gp_wBytes->hide();
        ui->gp_wBits->show();
        ui->chk_wBytes->setChecked(false);
        ui->pb_write->setEnabled(true);
    }
    if((!ui->chk_wBits->isChecked())&&(!ui->chk_wBytes->isChecked()))
    {
        ui->pb_write->setEnabled(false);
    }
}


void DebugRW::on_pb_read_clicked()
{
    ui->pb_read->setEnabled(false);
    QString addr = ui->le_rAddr->text().remove(" ").remove("0x");
    bool ok;
    rAddr = addr.toUInt(&ok,16);
    rData.clear();
    int targetLen = ui->sp_rLen->value();
    QByteArray b;
    union
    {
        uint32_t u32;
        uint8_t  u8[4];
    }u32Temp;
    u32Temp.u32 = rAddr;

    union
    {
        uint16_t u16;
        uint8_t  u8[2];
    }u16Temp;
    u16Temp.u16 = targetLen;

    b.append(char(u32Temp.u8[3]));
    b.append(char(u32Temp.u8[2]));
    b.append(char(u32Temp.u8[1]));
    b.append(char(u32Temp.u8[0]));
    b.append(char(u16Temp.u8[1]));
    b.append(char(u16Temp.u8[0]));
    b.append(char(0x00));
    b.append(char(0x00));
    cmdSend(b,0xE2);
    b.clear();

    for(int retryCnt = targetLen; retryCnt > 0; retryCnt--)
    {
        myHelper::Sleep(200);
        if(rData.length() >= targetLen)
        {
            break;
        }
    }

    logOut(0);
    rData.clear();

    ui->pb_read->setEnabled(true);
}


void DebugRW::on_pb_write_clicked()
{
    ui->pb_write->setEnabled(false);
    ui->chk_wBytes->setEnabled(false);
    ui->chk_wBits->setEnabled(false);

    wDoneFlag = false;
    QString addr = ui->le_wAddr->text();
    addr.remove(" ").remove("0x");
    QString mask = ui->le_wMask->text();
    mask.remove(" ").remove("0x");
    QString bits = ui->le_wBits->text();
    bits.remove(" ").remove("0x");

    bool ok;
    wAddr = addr.toUInt(&ok,16);
    wMask = mask.toUInt(&ok,16);
    wBits = bits.toUInt(&ok,16);

    wData.clear();
    QString wDataStr = ui->te_write->text();

    QStringList strList = wDataStr.split(" ");

    int targetLen = ui->sp_wLen->value();
    QByteArray b;
    union
    {
        uint32_t u32;
        uint8_t  u8[4];
    }u32Temp;
    u32Temp.u32 = wAddr;

    union
    {
        uint16_t u16;
        uint8_t  u8[2];
    }u16Temp;
    u16Temp.u16 = targetLen;

    if(ui->chk_wBits->isChecked())
    {
        b.append(char(u32Temp.u8[3]));
        b.append(char(u32Temp.u8[2]));
        b.append(char(u32Temp.u8[1]));
        b.append(char(u32Temp.u8[0]));
        b.append(char(wMask));
        b.append(char(wBits));
        b.append(char(0x00));
        b.append(char(0x00));
        cmdSend(b,0xE4);
        b.clear();
        for(int retryCnt = 5; retryCnt > 0; retryCnt--)
        {
            myHelper::Sleep(200);
            if(wDoneFlag)
            {
                break;
            }
        }

    }
    if(ui->chk_wBytes->isChecked())
    {
        for(int i = 0; i < ui->sp_wLen->value() && i < wDataStr.length(); i++)
        {
            bool ok;
            wData.append(uint8_t(strList[i].toUInt(&ok,16)));
        }

        b.append(char(u32Temp.u8[3]));
        b.append(char(u32Temp.u8[2]));
        b.append(char(u32Temp.u8[1]));
        b.append(char(u32Temp.u8[0]));
        b.append(char(u16Temp.u8[1]));
        b.append(char(u16Temp.u8[0]));
        b.append(char(0x00));
        b.append(char(0x00));
        cmdSend(b,0xE6);
        b.clear();
        for(int retryCnt = 5; retryCnt > 0; retryCnt--)
        {
            myHelper::Sleep(400);
            if(wDoneFlag)
            {
                break;
            }
        }
        if(wDoneFlag == false)
        {
            logOut(1);
            ui->pb_write->setEnabled(true);
            ui->chk_wBytes->setEnabled(true);
            ui->chk_wBits->setEnabled(true);
        }
        wDoneFlag = false;
        wDoneCnt  = 0;
        uint16_t cntCahce = wDoneCnt;
        for(int i = 0; i < ui->sp_wLen->value() && i < wData.length(); i++)
        {
            b.append(char(wData[i]));
            if(((i+1)%8 == 0)||i+1 == ui->sp_wLen->value()||i+1 == wData.length())
            {
                cmdSend(b,0xE7);
                b.clear();
                for(int retryCnt = 50; retryCnt > 0; retryCnt--)
                {
                    if(wDoneCnt > cntCahce)
                    {
                        break;
                    }
                    myHelper::Sleep(50);
                }
                if(wDoneCnt == cntCahce)
                {
                    logOut(1);
                    ui->pb_write->setEnabled(true);
                    ui->chk_wBytes->setEnabled(true);
                    ui->chk_wBits->setEnabled(true);
                }
                else
                {
                    cntCahce = wDoneCnt;
                }
            }

        }
    }

    for(int retryCnt = 5; retryCnt > 0; retryCnt--)
    {
        myHelper::Sleep(200);
        if(wDoneFlag)
        {
            break;
        }
    }
    logOut(1);

    ui->pb_write->setEnabled(true);
    ui->chk_wBytes->setEnabled(true);
    ui->chk_wBits->setEnabled(true);
}

void DebugRW::on_pb_clear_clicked()
{
    ui->log->clear();
}

void DebugRW::dealReceiveMsg(uint8_t msgType, uint8_t* data)
{

    switch (msgType)
    {
        case 0xE4:
        case 0xE5:
        case 0xE6:
            if(data[0]==0xAA && data[1] == 0x55)
            {
                wDoneFlag = true;
            }
            else
            {
                wDoneFlag = false;
            }
            break;


        case 0xE7:
            //写入的回复
            if(data[0]==0xAA && data[1] == 0x55)
            {
                //暂时没有操作
                wDoneCnt++;
                logOut(QString("接收回复成功 %1/%2")
                           .arg(wData.length()/8 + wData.length()%8 != 0)
                           .arg(ui->sp_wLen->value()/8 + (ui->sp_wLen->value()%8 != 0)));
                if(wDoneCnt == (wData.length()/8 + wData.length()%8 != 0))
                {
                    wDoneFlag = true;
                }
            }
            else
            {
                wDoneFlag = false;
            }
            break;

        case 0xE2:
            //接收的数据
            rData.append(char(data[0]));
            rData.append(char(data[1]));
            rData.append(char(data[2]));
            rData.append(char(data[3]));
            rData.append(char(data[4]));
            rData.append(char(data[5]));
            rData.append(char(data[6]));
            rData.append(char(data[7]));
            logOut(QString("接收回复成功 %1/%2")
                       .arg(rData.length()/8)
                       .arg(ui->sp_rLen->value()/8 + (ui->sp_rLen->value()%8 != 0)));
            break;


            //没有回复
        case 0xE0:
        case 0xE1:
        case 0xE3:
        default:break;
    }



}



