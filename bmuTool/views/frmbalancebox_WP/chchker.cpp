#include "chchker.h"
#include "qdebug.h"
#include "ui_chchker.h"


#define SEL_ALL     "全选"
#define NSEL_ALL    "全不选"

#define SEL_ODD     "选择奇数通道"
#define SEL_EVEN    "选择偶数通道"

#pragma warning(disable:4100)

CHchker::CHchker(QWidget *parent) : QWidget(parent), ui(new Ui::CHchker)
{

    ui->setupUi(this);
    ui->btn_AllSel->setText(tr(SEL_ALL));
    bAllSel = false;

    ui->btn_OddEvenSel->setText(tr(SEL_ODD));
    bOddEvenSel = false;

}

CHchker::~CHchker() { delete ui; }

void CHchker::clearAllChk(void)
{
    for(int gp = 0; gp < 4; gp++)
    {
        foreach(QCheckBox* chk,chkList[gp])
        {
            delete chk;
        }
        chkList[gp].clear();
    }
}

void CHchker::setCellNum(int n)
{
    int eachNum = n/4;
    if(n%4 != 0 || eachNum == 0)
    {
        return;
    }

    cellNum = n;
    clearAllChk();
    for(int i = 0; i < eachNum; i++)
    {
        QCheckBox* tempChkA = new QCheckBox(QString::number(i+eachNum*0 + 1));
        QCheckBox* tempChkB = new QCheckBox(QString::number(i+eachNum*1 + 1));
        QCheckBox* tempChkC = new QCheckBox(QString::number(i+eachNum*2 + 1));
        QCheckBox* tempChkD = new QCheckBox(QString::number(i+eachNum*3 + 1));

        tempChkA->setObjectName("chChk"+QString::number(i+eachNum*0));
        tempChkA->setObjectName("chChk"+QString::number(i+eachNum*1));
        tempChkA->setObjectName("chChk"+QString::number(i+eachNum*2));
        tempChkA->setObjectName("chChk"+QString::number(i+eachNum*3));

        chkList[0].append(tempChkA);
        chkList[1].append(tempChkB);
        chkList[2].append(tempChkC);
        chkList[3].append(tempChkD);

        ui->hL_A->addWidget(tempChkA);
        ui->hL_B->addWidget(tempChkB);
        ui->hL_C->addWidget(tempChkC);
        ui->hL_D->addWidget(tempChkD);
    }

}

uint64_t CHchker::value(void)
{
    uint64_t res    = 0;
    uint64_t bit1   =1U;
    for(int gp = 0; gp < 4; gp++)
    {
        foreach(QCheckBox* chk,chkList[gp])
        {
            if(chk->isChecked())
            {
                res |= bit1<<(chk->text().toInt() - 1);
            }
        }
    }

    return res;
}

void CHchker::setIncrease(int n)
{
    int addCnt = n;
    int groupNum = cellNum/4;

    if(n == 0)
    {
        return;
    }

    uint64_t tmpBit = value();

    for(int gp = 0; gp < 4; gp++)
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
            if(flagSet)
            {
                qDebug() << "idx" << idx << "srcIdx" << srcIdx;
            }

            chk->setChecked(flagSet);
        }
    }

}

void CHchker::setReverse()
{
    for(int gp = 0; gp < 4; gp++)
    {
        foreach(QCheckBox* chk,chkList[gp])
        {
            bool flagSet = chk->isChecked();
            chk->setChecked(!flagSet);
        }
    }
}

void CHchker::on_btn_AllSel_clicked()
{
    if(bAllSel)
    {
        ui->btn_AllSel->setText(tr(SEL_ALL));
        ui->chk_AllSelA->setCheckState(Qt::Unchecked);
        ui->chk_AllSelB->setCheckState(Qt::Unchecked);
        ui->chk_AllSelC->setCheckState(Qt::Unchecked);
        ui->chk_AllSelD->setCheckState(Qt::Unchecked);
    }
    else
    {
        ui->btn_AllSel->setText(tr(NSEL_ALL));
        ui->chk_AllSelA->setCheckState(Qt::Checked);
        ui->chk_AllSelB->setCheckState(Qt::Checked);
        ui->chk_AllSelC->setCheckState(Qt::Checked);
        ui->chk_AllSelD->setCheckState(Qt::Checked);
    }
    bAllSel = !bAllSel;
    if(bAllSel)
    {
        qDebug()<<"选择所有通道";
    }
    else
    {
        qDebug()<<"取消所有通道";
    }
}


void CHchker::on_btn_OddEvenSel_clicked()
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
    chkListStatChangeOE(chkList[2]);
    chkListStatChangeOE(chkList[3]);
    if(bOddEvenSel)
    {
        qDebug()<<"选择所有奇数通道";
    }
    else
    {
        qDebug()<<"选择所有偶数通道";
    }
}

void CHchker::chkListStatChangeAll(QList<QCheckBox*> list, bool ischked)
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

void CHchker::chkListStatChangeOE(QList<QCheckBox*> list)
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

void CHchker::on_chk_AllSelA_stateChanged(int arg1)
{
    if(ui->chk_AllSelA->isChecked())
    {
        ui->chk_AllSelA->setText(tr(NSEL_ALL));
    }
    else
    {
        ui->chk_AllSelA->setText(tr(SEL_ALL));
    }
    chkListStatChangeAll(chkList[0],ui->chk_AllSelA->isChecked());
}


void CHchker::on_chk_AllSelB_stateChanged(int arg1)
{
    if(ui->chk_AllSelB->isChecked())
    {
        ui->chk_AllSelB->setText(tr(NSEL_ALL));
    }
    else
    {
        ui->chk_AllSelB->setText(tr(SEL_ALL));
    }
    chkListStatChangeAll(chkList[1],ui->chk_AllSelB->isChecked());
}


void CHchker::on_chk_AllSelC_stateChanged(int arg1)
{
    if(ui->chk_AllSelC->isChecked())
    {
        ui->chk_AllSelC->setText(tr(NSEL_ALL));
    }
    else
    {
        ui->chk_AllSelC->setText(tr(SEL_ALL));
    }
    chkListStatChangeAll(chkList[2],ui->chk_AllSelC->isChecked());
}


void CHchker::on_chk_AllSelD_stateChanged(int arg1)
{
    if(ui->chk_AllSelD->isChecked())
    {
        ui->chk_AllSelD->setText(tr(NSEL_ALL));
    }
    else
    {
        ui->chk_AllSelD->setText(tr(SEL_ALL));
    }
    chkListStatChangeAll(chkList[3],ui->chk_AllSelD->isChecked());
}



