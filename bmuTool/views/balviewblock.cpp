#include "balviewblock.h"
#include "qdebug.h"
#include "qevent.h"
#include "ui_balviewblock.h"

BalViewBlock::BalViewBlock(QWidget *parent) : QWidget(parent), ui(new Ui::BalViewBlock)
{
    ui->setupUi(this);
    ui->lb_id->setText("");
    ui->lb_volt->setText("");
    ui->lb_stat->setText("");
}

BalViewBlock::~BalViewBlock()
{
    delete ui;
}


void BalViewBlock::setId(int arg)
{
    id = arg;
    ui->lb_id->setText(QString::number(id));
}

void BalViewBlock::setVolt(double arg)
{
    volt = arg;
    ui->lb_volt->setText(QString::number(volt,'f',3));
}

void BalViewBlock::setStat(balStat_T arg1, double arg2)
{
    curr = arg2;

    ui->lb_stat->setStyleSheet("color:black");
    if(arg1 == BAL_CHG)
    {
        stat = tr("充电");
        ui->lb_stat->setText(stat+":"+QString::number(curr,'f',1)+"A");
    }
    else if(arg1 == BAL_DSG)
    {
        stat = tr("放电");
        ui->lb_stat->setText(stat+":"+QString::number(curr,'f',1)+"A");
    }
    else if(arg1 == BAL_ERR)
    {
        stat = tr("闭锁");
        ui->lb_stat->setText(stat);
        ui->lb_stat->setStyleSheet("color:darkRed");
    }
    else if(arg1 == BAL_DBG)
    {
        stat = tr("");
        ui->lb_stat->setText(QString::number(curr,'f',1)+"A");
    }
    else
    {
        stat = tr("");
        ui->lb_stat->setText(stat);
    }

}

void BalViewBlock::clear()
{
    id = -1;
    volt = 0.0;
    stat = "";
    curr = 0.0;

    ui->lb_id->setText("");
    ui->lb_volt->setText("");
    ui->lb_stat->setText("");
}


void BalViewBlock::resizeEvent(QResizeEvent *event)
{
    if(event->size() == event->oldSize())
    {
        return;
    }
    int tempFontSizeVolt = ui->lb_volt->width()/5 + 1;
    int tempFontSizeStat = ui->lb_stat->width()/7;
    if(tempFontSizeVolt > 11) tempFontSizeVolt = 11;
    if(tempFontSizeStat > 10) tempFontSizeStat = 10;

    if(fontSizeVolt != tempFontSizeVolt)
    {
        fontSizeVolt = tempFontSizeVolt;
        ui->lb_volt->setFont(QFont("Microsoft YaHei",fontSizeVolt));
    }

    if(fontSizeStat != tempFontSizeStat)
    {
        fontSizeStat = tempFontSizeStat;
        ui->lb_stat->setFont(QFont("Microsoft YaHei",fontSizeStat));
    }
}
