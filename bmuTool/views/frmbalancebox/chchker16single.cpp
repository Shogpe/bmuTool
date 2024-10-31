#include "CHchker16Single.h"
#include "qdebug.h"
#include "ui_CHchker16Single.h"


#pragma warning(disable:4100)

CHchker16Single::CHchker16Single(QWidget *parent) : QWidget(parent), ui(new Ui::CHchker16Single)
{

    ui->setupUi(this);
}

CHchker16Single::~CHchker16Single() { delete ui; }

void CHchker16Single::clearAllChk(void)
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

void CHchker16Single::setCellNum(int n)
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

        connect(tempChkL, &QCheckBox::stateChanged, this, &CHchker16Single::clearOtherChker);
        connect(tempChkH, &QCheckBox::stateChanged, this, &CHchker16Single::clearOtherChker);
    }

    ((QCheckBox*)chkList[0][0])->setChecked(true);
}

uint16_t CHchker16Single::valueBit(void)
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

uint8_t CHchker16Single::valueNum(void)
{
    QString res    = 0;
    for(int gp = 0; gp < 2; gp++)
    {
        foreach(QCheckBox* chk,chkList[gp])
        {
            if(chk->isChecked())
            {
                res = chk->text();
            }
        }
    }

    return uint8_t(res.toInt());
}

bool CHchker16Single::setIncrease(int n)
{
    int8_t tempValue = valueNum();
    bool circleFlag = false;

    if(n == 0)
    {
        return circleFlag;
    }

    tempValue = valueNum() + n;
    if(tempValue > 16)
    {
        tempValue = tempValue - 16;
        circleFlag = true;
    }

    if(tempValue < 1)
    {
        tempValue = tempValue + 16;
        circleFlag = true;
    }

//    uint64_t tmpBit = valueBit();

    for(int gp = 0; gp < 2; gp++)
    {
        foreach(QCheckBox* chk,chkList[gp])
        {
            if(chk->text() == QString::number(tempValue))
            {
                chk->setChecked(true);
            }
        }
    }
    return circleFlag;
}

void CHchker16Single::clearOtherChker(int arg)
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
    for(int i = 0; i < 2; i++)
    {
        foreach(QCheckBox* chkTemp, chkList[i])
        {
            if(chkTemp->isChecked()&&chkTemp!=chk)
            {
                chkTemp->setChecked(false);
                chkTemp->setStyleSheet(QString("QCheckBox{color: %1}").arg(QString(QColor(Qt::black).name())));
            }
        }
    }

}

void CHchker16Single::setValue(int n)
{
    for(int gp = 0; gp < 2; gp++)
    {
        foreach(QCheckBox* chk,chkList[gp])
        {
            if(chk->text().toInt() == n)
            {
                chk->setChecked(true);
            }
        }
    }
}
