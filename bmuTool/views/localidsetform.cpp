#include "localidsetform.h"
#include "ui_localidsetform.h"

LocalIDSetForm::LocalIDSetForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LocalIDSetForm)
{

    this->setAttribute(Qt::WA_QuitOnClose,false);
    ui->setupUi(this);

    ui->cb_setID->clear();
    for (int i = 0; i < 256; ++i)
    {
        ui->cb_setID->addItem(tr("%1").arg(i));
    }
    ui->cb_setID->setCurrentIndex(0);

    ui->cb_setCodeYear->clear();
    for (int i = 2019; i < 2026; ++i)
    {
        ui->cb_setCodeYear->addItem(tr("%1").arg(i));
    }
    ui->cb_setCodeYear->setCurrentIndex(0);

    ui->cb_setCodeMonth->clear();
    for (int i = 1; i < 13; ++i)
    {
        ui->cb_setCodeMonth->addItem(tr("%1").arg(i));
    }
    ui->cb_setCodeMonth->setCurrentIndex(0);

    ui->cb_setCodeDay->clear();
    for (int i = 1; i < 32; ++i)
    {
        ui->cb_setCodeDay->addItem(tr("%1").arg(i));
    }
    ui->cb_setCodeDay->setCurrentIndex(0);

    ui->le_setCodeNum->setText("0");
}

LocalIDSetForm::~LocalIDSetForm()
{
    delete ui;
}

void LocalIDSetForm::on_pb_localIDlock_clicked()
{
    uint16_t val[4] = {0};
    uint8_t year = 0;
    bool ok;

    switch (ui->cb_setCodeYear->currentText().toInt()) {
    case 2019:
        year = 0xA0;
        break;
    case 2020:
        year = 0x00;
    case 2021:
        year = 0x10;
    case 2022:
        year = 0x20;
    case 2023:
        year = 0x30;
    case 2024:
        year = 0x40;
    case 2025:
        year = 0x50;
    default:
        year = 0x50;
        break;
    }
    val[0] = 0x2206;
    val[1] = (0xAA << 8) | ((ui->cb_setID->currentText().toInt()) & 0xFF);
    val[2] = (((uint16_t)year & 0xFF) << 8)                           |
             ((ui->cb_setCodeMonth->currentText().toInt()& 0xFF) <<8) |
             (ui->cb_setCodeDay->currentText().toInt()&0xFF);

    val[3] = ui->le_setCodeNum->text().toUInt(&ok);
    if(ok)
    {
        Value.clear();
        Value.append(reinterpret_cast<char *>(&val), sizeof(val));
        emit valueChange(Value);
    }
}


void LocalIDSetForm::on_pb_localIUnDlock_clicked()
{
    uint16_t val[4] = {0x2206,0x5500,0,0};
    Value.clear();
    Value.append(reinterpret_cast<char *>(&val), sizeof(val));
    emit valueChange(Value);
}

