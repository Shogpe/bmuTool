#include "chchkerSingle.h"
#include "qdebug.h"
#include "ui_CHchkerSingle.h"

#pragma warning(disable:4100)

CHchkerSingle::CHchkerSingle(QWidget *parent) : QWidget(parent), ui(new Ui::CHchkerSingle)
{
    ui->setupUi(this);
}

CHchkerSingle::~CHchkerSingle() { delete ui; }

void CHchkerSingle::clearAllChk(void)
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

void CHchkerSingle::setCellNum(int n)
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

        connect(tempChkA, &QCheckBox::stateChanged, this, &CHchkerSingle::clearOtherChker);
        connect(tempChkB, &QCheckBox::stateChanged, this, &CHchkerSingle::clearOtherChker);
        connect(tempChkC, &QCheckBox::stateChanged, this, &CHchkerSingle::clearOtherChker);
        connect(tempChkD, &QCheckBox::stateChanged, this, &CHchkerSingle::clearOtherChker);
    }
    ((QCheckBox*)chkList[0][0])->setChecked(true);
    ((QCheckBox*)chkList[1][0])->setChecked(true);
    ((QCheckBox*)chkList[2][0])->setChecked(true);
    ((QCheckBox*)chkList[3][0])->setChecked(true);
}

uint64_t CHchkerSingle::value(void)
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

void CHchkerSingle::setIncrease(int n)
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

            chk->setChecked(flagSet);
//            if(flagSet)
//            {
//                chk->setCheckState(Qt::Checked);
//            }
//            else
//            {
//                chk->setCheckState(Qt::Unchecked);
//            }

        }
    }

}

void CHchkerSingle::setEachChByOffset(int n)
{
    int groupNum = cellNum/4;
    int offset = n % groupNum;

    for(int gp = 0; gp < 4; gp++)
    {
        foreach(QCheckBox* chk,chkList[gp])
        {
            int idx = chk->text().toInt()-1 - gp*groupNum;
            if(idx == offset)
            {
                chk->setChecked(true);
            }
            else
            {
                chk->setChecked(false);
            }
        }

    }

}

void CHchkerSingle::clearOtherChker(int arg)
{
    QCheckBox* chk = (QCheckBox*)sender();
    if(chk == nullptr)
    {
        return;
    }
    if(!chk->isChecked())
    {
        chk->setStyleSheet(QString("QCheckBox{color: %1}").arg(QString(QColor(Qt::black).name())));
        return;
    }

    chk->setStyleSheet(QString("QCheckBox{color: %1}").arg(QString(QColor(Qt::red).name())));
    for(int i = 0; i < 4; i++)
    {
        if(chkList[i].contains(chk))
        {
            foreach(QCheckBox* chkTemp, chkList[i])
            {
                if(chkTemp->isChecked()&&chkTemp!=chk)
                {
                    chkTemp->setChecked(false);
                    chkTemp->setStyleSheet(QString("QCheckBox{color: %1}").arg(QString(QColor(Qt::black).name())));
                }
            }
            return;
        }
    }

}
