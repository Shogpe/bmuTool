#include "resoveform.h"
#include "ECANClass.h"
#include "qdebug.h"
#include "ui_resoveform.h"

#pragma warning(disable:4100)

const QString modBalErrHeader[4] = {"mA Error","mB Error","mC Error","mD Error"};

#define COL_STAT 0
#define COL_BAL  1
#define COL_ERR  2
#define COL_BAL_MA 3
#define COL_BAL_MB 4
#define COL_BAL_MC 5
#define COL_BAL_MD 6
#define COL_BAL_EX 3
#define COL_ERR_EX 4

#define COL_NUM_MAX_3  3
#define COL_NUM_MAX_5  5
#define COL_NUM_MAX_7  7

ResoveForm::ResoveForm(QWidget *parent) : QWidget(parent), ui(new Ui::ResoveForm)
{
    ui->setupUi(this);
    this->setAttribute(Qt::WA_QuitOnClose,false);

    ui->tb_std->setColumnCount(5);
    ui->tb_std->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tb_std->horizontalHeader()->setSectionResizeMode(COL_STAT, QHeaderView::ResizeToContents);
    ui->tb_std->horizontalHeader()->setSectionResizeMode(COL_BAL, QHeaderView::ResizeToContents);
    ui->tb_std->horizontalHeader()->setSectionResizeMode(COL_ERR, QHeaderView::ResizeToContents);
    ui->tb_std->horizontalHeader()->setSectionResizeMode(COL_BAL_EX, QHeaderView::ResizeToContents);
    ui->tb_std->horizontalHeader()->setSectionResizeMode(COL_ERR_EX, QHeaderView::ResizeToContents);
    ui->tb_std->setAlternatingRowColors(true);

    this->layout()->setSizeConstraint(QLayout::SetFixedSize);

    ui->lb_std->hide();
    ui->tb_std->hide();
}

ResoveForm::~ResoveForm()
{
    delete ui;
}

void ResoveForm::refreashValue(QString value, int can_proto_ver)
{
    if(canProVerCache != can_proto_ver)
    {
        canProVerCache = can_proto_ver;
        if(BMUPRO(PRO_AP_MOS_16))
        {
            stateBitSize = BmuStateStr_a.size()/2;
            balErrSize   = BmuBalErrStr_a.size();
            bmuErrSize   = BmuErrStr_a.size();
            stateStr     = &BmuStateStr_a;
            balErrStr    = &BmuBalErrStr_a;
            bmuErrStr    = &BmuErrStr_a;
        }
        else if(BMUPRO(PRO_A_PAR_16))
        {
            stateBitSize = BmuStateStr_m.size()/2;
            balErrSize   = BmuBalErrStr_m.size();
            bmuErrSize   = BmuErrStr_m.size();
            stateStr     = &BmuStateStr_m;
            balErrStr    = &BmuBalErrStr_m;
            bmuErrStr    = &BmuErrStr_m;
        }
        else if(BMUPRO(PRO_A_MOS_52))
        {
            stateBitSize = BmuStateStr_w.size()/2;
            balErrSize   = BmuBalErrStr_w.size();
            bmuErrSize   = BmuErrStr_w.size();
            balErrExSize   = BmuBalErrStrEx_w.size();
            bmuErrExSize   = BmuErrStrEx_w.size();
            stateStr     = &BmuStateStr_w;
            balErrStr    = &BmuBalErrStr_w;
            bmuErrStr    = &BmuErrStr_w;
            balErrExStr    = &BmuBalErrStrEx_w;
            bmuErrExStr    = &BmuErrStrEx_w;
        }
        else if(BMUPRO(PRO_A_PAR_64))
        {
            stateBitSize = BmuStateStr_wp.size()/2;
            balErrSize   = BmuBalErrStr_wp.size();
            bmuErrSize   = BmuErrStr_wp.size();
            stateStr     = &BmuStateStr_wp;
            balErrStr    = &BmuBalErrStr_wp;
            bmuErrStr    = &BmuErrStr_wp;
        }
        else if(BMUPRO(PRO_A_MOS_64))
        {
            stateBitSize = BmuStateStr_wf.size()/2;
            balErrSize   = BmuBalErrStr_wf.size();
            bmuErrSize   = BmuErrStr_wf.size();
            stateStr     = &BmuStateStr_wf;
            balErrStr    = &BmuBalErrStr_wf;
            bmuErrStr    = &BmuErrStr_wf;
        }
        else
        {
            return;
        }
        //qDebug() << "stateBitSize" << stateBitSize << "balErrSize" << balErrSize << "bmuErrSize" << bmuErrSize;
        refreashStdTable(can_proto_ver);
        refreashResTable(can_proto_ver);
    }
    if(stateBitSize == 0 || balErrSize == 0 || bmuErrSize == 0
     ||stateStr == nullptr || balErrStr == nullptr || bmuErrStr == nullptr )
    {
        return;
    }


    uint16_t u16ValueWord = value.split(':')[1].toInt(nullptr,16);
    if(value.startsWith(STR_HEADER_BMU_STAT))
    {
        ui->tb_res->setHorizontalHeaderItem(COL_STAT,new QTableWidgetItem(value));
        for(int row = 0; row < stateBitSize; row++)
        {
            if((u16ValueWord>>row) & 0x01)
            {
                ui->tb_res->setItem(row,COL_STAT,new QTableWidgetItem(stateStr->at(row)));
                ui->tb_res->item(row,COL_STAT)->setForeground(Qt::darkMagenta);
            }
            else
            {
                ui->tb_res->setItem(row,COL_STAT,new QTableWidgetItem(stateStr->at(row+stateBitSize)));
                ui->tb_res->item(row,COL_STAT)->setForeground(Qt::darkBlue);
            }
        }
        // qDebug()<<STR_HEADER_BMU_STAT << u16ValueWord;
    }
    else if(value.startsWith(STR_HEADER_BAL_ERR))
    {
        ui->tb_res->setHorizontalHeaderItem(COL_BAL,new QTableWidgetItem(value));
        for(int row = 0; row < balErrSize; row++)
        {
            if((u16ValueWord>>row) & 0x01)
            {
                ui->tb_res->setItem(row,COL_BAL,new QTableWidgetItem(balErrStr->at(row)));
            }
            else
            {
                ui->tb_res->setItem(row,COL_BAL,new QTableWidgetItem(""));
            }
        }
        // qDebug()<<STR_HEADER_BAL_ERR << u16ValueWord;
    }
    else if(value.startsWith(STR_HEADER_BMU_ERR))
    {
        ui->tb_res->setHorizontalHeaderItem(COL_ERR,new QTableWidgetItem(value));
        for(int row = 0; row < bmuErrSize; row++)
        {
            if((u16ValueWord>>row) & 0x01)
            {
                ui->tb_res->setItem(row,COL_ERR,new QTableWidgetItem(bmuErrStr->at(row)));
            }
            else
            {
                ui->tb_res->setItem(row,COL_ERR,new QTableWidgetItem(""));
            }
        }
        // qDebug()<<STR_HEADER_BMU_ERR << u16ValueWord;
    }
    else if(value.startsWith(STR_HEADER_BAL_MOD_ERR(0)))
    {
        ui->tb_res->setHorizontalHeaderItem(COL_BAL_MA,new QTableWidgetItem(value));
        for(int row = 0; row < balErrSize; row++)
        {
            if((u16ValueWord>>row) & 0x01)
            {
                ui->tb_res->setItem(row,COL_BAL_MA,new QTableWidgetItem(balErrStr->at(row)));
            }
            else
            {
                ui->tb_res->setItem(row,COL_BAL_MA,new QTableWidgetItem(""));
            }
        }
    }
    else if(value.startsWith(STR_HEADER_BAL_MOD_ERR(1)))
    {
        ui->tb_res->setHorizontalHeaderItem(COL_BAL_MB,new QTableWidgetItem(value));
        for(int row = 0; row < balErrSize; row++)
        {
            if((u16ValueWord>>row) & 0x01)
            {
                ui->tb_res->setItem(row,COL_BAL_MB,new QTableWidgetItem(balErrStr->at(row)));
            }
            else
            {
                ui->tb_res->setItem(row,COL_BAL_MB,new QTableWidgetItem(""));
            }
        }
    }
    else if(value.startsWith(STR_HEADER_BAL_MOD_ERR(2)))
    {
        ui->tb_res->setHorizontalHeaderItem(COL_BAL_MC,new QTableWidgetItem(value));
        for(int row = 0; row < balErrSize; row++)
        {
            if((u16ValueWord>>row) & 0x01)
            {
                ui->tb_res->setItem(row,COL_BAL_MC,new QTableWidgetItem(balErrStr->at(row)));
            }
            else
            {
                ui->tb_res->setItem(row,COL_BAL_MC,new QTableWidgetItem(""));
            }
        }
    }
    else if(value.startsWith(STR_HEADER_BAL_MOD_ERR(3)))
    {
        ui->tb_res->setHorizontalHeaderItem(COL_BAL_MD,new QTableWidgetItem(value));
        for(int row = 0; row < balErrSize; row++)
        {
            if((u16ValueWord>>row) & 0x01)
            {
                ui->tb_res->setItem(row,COL_BAL_MD,new QTableWidgetItem(balErrStr->at(row)));
            }
            else
            {
                ui->tb_res->setItem(row,COL_BAL_MD,new QTableWidgetItem(""));
            }
        }
    }
    else if(value.startsWith(STR_HEADER_BAL_ERR_EX))
    {
        ui->tb_res->setHorizontalHeaderItem(COL_BAL_EX,new QTableWidgetItem(value));
        for(int row = 0; row < balErrExSize; row++)
        {
            if((u16ValueWord>>row) & 0x01)
            {
                ui->tb_res->setItem(row,COL_BAL_EX,new QTableWidgetItem(balErrExStr->at(row)));
            }
            else
            {
                ui->tb_res->setItem(row,COL_BAL_EX,new QTableWidgetItem(""));
            }
        }
        // qDebug()<<STR_HEADER_BAL_ERR << u16ValueWord;
    }
    else if(value.startsWith(STR_HEADER_BMU_ERR_EX))
    {
        ui->tb_res->setHorizontalHeaderItem(COL_ERR_EX,new QTableWidgetItem(value));
        for(int row = 0; row < bmuErrExSize; row++)
        {
            if((u16ValueWord>>row) & 0x01)
            {
                ui->tb_res->setItem(row,COL_ERR_EX,new QTableWidgetItem(bmuErrExStr->at(row)));
            }
            else
            {
                ui->tb_res->setItem(row,COL_ERR_EX,new QTableWidgetItem(""));
            }
        }
        // qDebug()<<STR_HEADER_BMU_ERR << u16ValueWord;
    }
    else
    {
        return;
    }
    tableSizeFix();
}

void ResoveForm::tableSizeFix(void)
{
    int fixedWidth = 0;
    for(int col = 0; col < ui->tb_res->columnCount(); col++)
    {
        fixedWidth += ui->tb_res->columnWidth(col);
    }
    ui->tb_res->setFixedWidth(fixedWidth + 30);

    fixedWidth = 0;
    for(int col = 0; col < ui->tb_std->columnCount(); col++)
    {
        fixedWidth += ui->tb_std->columnWidth(col);
    }
    ui->tb_std->setFixedWidth(fixedWidth + 30);

    for(int row = 0; row < ui->tb_res->rowCount(); row++)
    {
        ui->tb_res->verticalHeader()->setSectionResizeMode(row, QHeaderView::ResizeToContents);
    }

    for(int row = 0; row < ui->tb_std->rowCount(); row++)
    {
        ui->tb_std->verticalHeader()->setSectionResizeMode(row, QHeaderView::ResizeToContents);
    }
}

void ResoveForm::refreashStdTable(int can_proto_ver)
{
    ui->tb_std->setRowCount(0);
    ui->tb_std->setRowCount(this->maxSize());
    if(BMUPRO(PRO_A_MOS_52))
    {
        ui->tb_std->setColumnCount(5);
        ui->tb_std->setHorizontalHeaderLabels({STR_HEADER_BMU_STAT,STR_HEADER_BAL_ERR,STR_HEADER_BMU_ERR,STR_HEADER_BAL_ERR_EX,STR_HEADER_BMU_ERR_EX});

        for(int row = 0; row < ui->tb_std->rowCount(); row++)
        {
            ui->tb_std->setVerticalHeaderItem(row, new QTableWidgetItem(QString("%1").arg(row)));
        }

        for(int row = 0; row < stateBitSize; row++)
        {
            ui->tb_std->setItem(row, COL_STAT, new QTableWidgetItem(stateStr->at(row)));
        }
        for(int row = 0; row < balErrSize; row++)
        {
            ui->tb_std->setItem(row, COL_BAL, new QTableWidgetItem(balErrStr->at(row)));
        }
        for(int row = 0; row < bmuErrSize; row++)
        {
            ui->tb_std->setItem(row, COL_ERR, new QTableWidgetItem(bmuErrStr->at(row)));
        }
        for(int row = 0; row < balErrExSize; row++)
        {
            ui->tb_std->setItem(row, COL_BAL_EX, new QTableWidgetItem(balErrExStr->at(row)));
        }
        for(int row = 0; row < bmuErrExSize; row++)
        {
            ui->tb_std->setItem(row, COL_ERR_EX, new QTableWidgetItem(bmuErrExStr->at(row)));
        }
        ui->tb_std->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        ui->tb_std->horizontalHeader()->setSectionResizeMode(COL_STAT, QHeaderView::ResizeToContents);
        ui->tb_std->horizontalHeader()->setSectionResizeMode(COL_BAL, QHeaderView::ResizeToContents);
        ui->tb_std->horizontalHeader()->setSectionResizeMode(COL_ERR, QHeaderView::ResizeToContents);
        ui->tb_std->horizontalHeader()->setSectionResizeMode(COL_BAL_EX, QHeaderView::ResizeToContents);
        ui->tb_std->horizontalHeader()->setSectionResizeMode(COL_ERR_EX, QHeaderView::ResizeToContents);
    }
    else
    {
        ui->tb_std->setColumnCount(3);
        ui->tb_std->setHorizontalHeaderLabels({STR_HEADER_BMU_STAT,STR_HEADER_BAL_ERR,STR_HEADER_BMU_ERR});

        for(int row = 0; row < ui->tb_std->rowCount(); row++)
        {
            ui->tb_std->setVerticalHeaderItem(row, new QTableWidgetItem(QString("%1").arg(row)));
        }

        for(int row = 0; row < stateBitSize; row++)
        {
            ui->tb_std->setItem(row, COL_STAT, new QTableWidgetItem(stateStr->at(row)));
        }
        for(int row = 0; row < balErrSize; row++)
        {
            ui->tb_std->setItem(row, COL_BAL, new QTableWidgetItem(balErrStr->at(row)));
        }
        for(int row = 0; row < bmuErrSize; row++)
        {
            ui->tb_std->setItem(row, COL_ERR, new QTableWidgetItem(bmuErrStr->at(row)));
        }

        ui->tb_std->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        ui->tb_std->horizontalHeader()->setSectionResizeMode(COL_STAT, QHeaderView::ResizeToContents);
        ui->tb_std->horizontalHeader()->setSectionResizeMode(COL_BAL, QHeaderView::ResizeToContents);
        ui->tb_std->horizontalHeader()->setSectionResizeMode(COL_ERR, QHeaderView::ResizeToContents);
    }

}

void ResoveForm::refreashResTable(int can_proto_ver)
{
    int colNumMax = COL_NUM_MAX_3;
    if(BMUPRO(PRO_A_PAR_64)||BMUPRO(PRO_A_MOS_64))
    {
        colNumMax = COL_NUM_MAX_7;
    }
    else if(BMUPRO(PRO_A_MOS_52))
    {
        colNumMax = COL_NUM_MAX_5;
    }
    ui->tb_res->setColumnCount(colNumMax);
    ui->tb_res->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    for(int i = 0; i < colNumMax; i++)
    {
        ui->tb_res->horizontalHeader()->setSectionResizeMode(i, QHeaderView::ResizeToContents);
    }
    ui->tb_res->setAlternatingRowColors(true);

    ui->tb_res->setRowCount(0);
    ui->tb_res->setRowCount(this->maxSize());
    ui->tb_res->setHorizontalHeaderLabels({STR_HEADER_BMU_STAT,STR_HEADER_BAL_ERR,STR_HEADER_BMU_ERR});

    for(int row = 0; row < ui->tb_res->rowCount(); row++)
    {
        ui->tb_res->setVerticalHeaderItem(row, new QTableWidgetItem(QString("%1").arg(row)));
    }

}

void ResoveForm::on_pb_expend_clicked()
{
    if(ui->pb_expend->text().startsWith(">"))
    {
        ui->lb_std->show();
        ui->tb_std->show();
        ui->pb_expend->setText("<");
    }
    else
    {
        ui->lb_std->hide();
        ui->tb_std->hide();
        ui->pb_expend->setText(">");
    }
}


void ResoveForm::on_chk_keepTop_stateChanged(int arg1)
{
    if(ui->chk_keepTop->isChecked())
    {
        this->setWindowFlags(this->windowFlags() | Qt::WindowStaysOnTopHint);
        this->show();
    }
    else
    {
        this->setWindowFlags(this->windowFlags() &(~Qt::WindowStaysOnTopHint));
        this->show();
    }
}

