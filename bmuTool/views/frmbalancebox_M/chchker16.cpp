#include "chchker16.h"
#include "qdebug.h"
#include "ui_chchker16.h"


#define SEL_ALL     "全选"
#define NSEL_ALL    "全不选"

#define SEL_ODD     "选择奇数通道"
#define SEL_EVEN    "选择偶数通道"

#pragma warning(disable:4100)

CHchker16::CHchker16(QWidget *parent) : QWidget(parent), ui(new Ui::CHchker16)
{

    ui->setupUi(this);
    ui->btn_AllSel->setText(tr(SEL_ALL));
    bAllSel = false;

    ui->btn_OddEvenSel->setText(tr(SEL_ODD));
    bOddEvenSel = false;

}

CHchker16::~CHchker16() { delete ui; }

void CHchker16::clearAllChk(void)
{
    for(int gp = 0; gp < 2; gp++)
    {
        foreach(QCheckBox* chk,chkList[gp])
        {
            delete chk;
        }
        chkList[gp].clear();
    }
}

void CHchker16::setCellNum(int n)
{
    int eachNum = n/2;
    if(n%2 != 0 || eachNum == 0)
    {
        return;
    }

    cellNum = n;
    clearAllChk();
    for(int i = 0; i < eachNum; i++)
    {
        QCheckBox* tempChkL = new QCheckBox(QString::number(i+eachNum*0 + 1));
        QCheckBox* tempChkH = new QCheckBox(QString::number(i+eachNum*1 + 1));

        tempChkL->setObjectName("chChk"+QString::number(i+eachNum*0));
        tempChkH->setObjectName("chChk"+QString::number(i+eachNum*1));

        chkList[0].append(tempChkL);
        chkList[1].append(tempChkH);

        ui->hL_L->addWidget(tempChkL);
        ui->hL_H->addWidget(tempChkH);
    }

}

uint16_t CHchker16::value(void)
{
    uint64_t res    = 0;
    uint64_t bit1   =1U;
    for(int gp = 0; gp < 2; gp++)
    {
        foreach(QCheckBox* chk,chkList[gp])
        {
            if(chk->isChecked())
            {
                res |= bit1<<(chk->text().toInt() - 1);
            }
        }
    }

    return 0xFFFF&res;
}

void CHchker16::setIncrease(int n)
{
    int addCnt = n;
    int groupNum = cellNum/2;

    if(n == 0)
    {
        return;
    }

    uint64_t tmpBit = value();

    for(int gp = 0; gp < 2; gp++)
    {
        //移位的反向操作，会省不少时间
        foreach(QCheckBox* chk,chkList[gp])
        {
            int idx = chk->text().toInt()-1 - gp*groupNum;
            int srcIdx = idx;
            //类似循环移位吧这里
            if( idx - addCnt < 0)
            {
                srcIdx = groupNum + idx - addCnt;
            }
            else if(( idx - addCnt >= groupNum))
            {
                srcIdx = idx - addCnt - groupNum;
            }
            else
            {
                srcIdx = idx - addCnt;
            }

            bool flagSet = ((tmpBit >> (gp*groupNum + srcIdx))&0x1) == 0x01;

            chk->setChecked(flagSet);
        }
    }

}

void CHchker16::setReverse()
{
    for(int gp = 0; gp < 2; gp++)
    {
        foreach(QCheckBox* chk,chkList[gp])
        {
            bool flagSet = chk->isChecked();
            chk->setChecked(!flagSet);
        }
    }
}

void CHchker16::on_btn_AllSel_clicked()
{
    if(bAllSel)
    {
        ui->btn_AllSel->setText(tr(SEL_ALL));
        ui->chk_AllSelL->setCheckState(Qt::Unchecked);
        ui->chk_AllSelH->setCheckState(Qt::Unchecked);
    }
    else
    {
        ui->btn_AllSel->setText(tr(NSEL_ALL));
        ui->chk_AllSelL->setCheckState(Qt::Checked);
        ui->chk_AllSelH->setCheckState(Qt::Checked);
    }
    bAllSel = !bAllSel;
}


void CHchker16::on_btn_OddEvenSel_clicked()
{
    if(bOddEvenSel)
    {
        ui->btn_OddEvenSel->setText(tr(SEL_ODD));
    }
    else
    {
        ui->btn_OddEvenSel->setText(tr(SEL_EVEN));
    }
    bOddEvenSel = !bOddEvenSel;

    chkListStatChangeOE(chkList[0]);
    chkListStatChangeOE(chkList[1]);
}

void CHchker16::chkListStatChangeAll(QList<QCheckBox*> list, bool ischked)
{
    if(ischked)
    {
        foreach(QCheckBox* chk,list)
        {
            chk->setCheckState(Qt::Checked);
        }
    }
    else
    {
        foreach(QCheckBox* chk,list)
        {
            chk->setCheckState(Qt::Unchecked);
        }
    }

}

void CHchker16::chkListStatChangeOE(QList<QCheckBox*> list)
{
    if(bOddEvenSel)
    {
        foreach(QCheckBox* chk,list)
        {
            if(chk->text().toInt()%2 == 1)
            {
                chk->setCheckState(Qt::Checked);
            }
            else
            {
                chk->setCheckState(Qt::Unchecked);
            }
        }
    }
    else
    {
        foreach(QCheckBox* chk,list)
        {
            if(chk->text().toInt()%2 == 0)
            {
                chk->setCheckState(Qt::Checked);
            }
            else
            {
                chk->setCheckState(Qt::Unchecked);
            }
        }
    }
}


void CHchker16::on_chk_AllSelL_stateChanged(int arg1)
{
    if(ui->chk_AllSelL->isChecked())
    {
        ui->chk_AllSelL->setText(tr(NSEL_ALL));
    }
    else
    {
        ui->chk_AllSelL->setText(tr(SEL_ALL));
    }
    chkListStatChangeAll(chkList[0],ui->chk_AllSelL->isChecked());
}


void CHchker16::on_chk_AllSelH_stateChanged(int arg1)
{
    if(ui->chk_AllSelH->isChecked())
    {
        ui->chk_AllSelH->setText(tr(NSEL_ALL));
    }
    else
    {
        ui->chk_AllSelH->setText(tr(SEL_ALL));
    }
    chkListStatChangeAll(chkList[1],ui->chk_AllSelH->isChecked());
}

