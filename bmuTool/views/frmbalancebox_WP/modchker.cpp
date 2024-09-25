#include "modchker.h"
#include "qdebug.h"
#include "ui_modchker.h"

#define SEL_ALL     "全选"
#define NSEL_ALL    "全不选"

#pragma warning(disable:4100)

MODchker::MODchker(QWidget *parent) : QWidget(parent), ui(new Ui::MODchker)
{
    ui->setupUi(this);
    InitAllChk();

}

MODchker::~MODchker() { delete ui; }



void MODchker::InitAllChk(void)
{
    foreach(QCheckBox* chk,chkList)
    {
        delete chk;
    }
    chkList.clear();

    for(int i = 0; i < 4; i++)
    {
        QCheckBox* tempChk = new QCheckBox(QString(i+'A'));
        tempChk->setObjectName("chChk"+QString(i+'A'));
        chkList.append(tempChk);
        ui->hL->addWidget(tempChk);
    }
}

void MODchker::on_chk_AllSel_stateChanged(int arg1)
{
    if(ui->chk_AllSel->isChecked())
    {
        ui->chk_AllSel->setText(tr(NSEL_ALL));
    }
    else
    {
        ui->chk_AllSel->setText(tr(SEL_ALL));
    }
    chkListStatChangeAll(chkList,ui->chk_AllSel->isChecked());
}

void MODchker::chkListStatChangeAll(QList<QCheckBox*> list, bool ischked)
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


void MODchker::setReverse()
{
    foreach(QCheckBox* chk,chkList)
    {
        bool flagSet = chk->isChecked();
        chk->setChecked(!flagSet);
    }
}


uint8_t MODchker::value(void)
{
    uint8_t res = 0;
    foreach(QCheckBox* chk,chkList)
    {
        if(chk->isChecked())
        {
            int idx = 0;
            for(int i = 0; i < 4; i++)
            {
                if(chk->text().startsWith(QString('A'+i)))
                {
                    idx = i;
                }
            }
            res |= 0x01<<idx;
        }
    }

    return res;
}
