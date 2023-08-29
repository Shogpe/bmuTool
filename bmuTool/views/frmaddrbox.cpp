#include "frmaddrbox.h"
#include "iconhelper.h"
#include "myhelper.h"
#include "ui_frmaddrbox.h"

frmAddrBox::frmAddrBox(QWidget *parent) : QDialog(parent), ui(new Ui::frmAddrBox) {
    ui->setupUi(this);
    QWidget::setAttribute(Qt::WA_DeleteOnClose);
    m_model = new addrModel(ui->tableView);
    //    QList<ST_ADDR> list;
    //    list << ST_ADDR{"C13F3448", 1} << ST_ADDR{"C13F3448", 0};
    //    m_model->setListData(list);
    ButtonDelegate *buttonDelegate = new ButtonDelegate(this);
    ui->tableView->setItemDelegateForColumn(Column_Action, buttonDelegate);
    connect(buttonDelegate, &ButtonDelegate::clicked, this, [this](int row) {
        QString uid = m_model->data(m_model->index(row, Column_UID)).toString();
        int old_addr = m_model->data(m_model->index(row, Column_Addr)).toInt();
        qDebug() << "click" << row << uid;
        bool ok;
        QString v;
        if(ProtocolVersion == 0)
        {
            v = myHelper::showInputBox(tr("请输入新地址[0,31]："), ok);
        }
        else if(ProtocolVersion == 1)
        {
            v = myHelper::showInputBox(tr("请输入新地址[1,31]："), ok);
        }
        else
        {
            v = myHelper::showInputBox(tr("请输入新地址[0,31]："), ok);
        }
        if (ok) {
            uint16_t new_addr = v.toUInt(&ok);
            if (ok && (new_addr >= 0 && new_addr <= 0x3F)) {
                emit set_addr(uid, old_addr, new_addr);
            } else {
                myHelper::ShowMessageBoxError(tr("输入地址格式错误或范围超限！"));
            }
        }
    });
    ui->tableView->setModel(m_model);
    ui->tableView->resizeColumnsToContents();
    //    //设置表头信息居中
    ui->tableView->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    // 设置表格选中时为整行选中
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    // 隐藏行头
    ui->tableView->verticalHeader()->hide();
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    ui->tableView->setEditTriggers(QAbstractItemView::AllEditTriggers);
    ui->tableView->setAlternatingRowColors(true);
    this->initStyle();
    //    myHelper::moveFormToCenter(this);
}

frmAddrBox::~frmAddrBox() {
    delete ui;
    delete m_model;
}

void frmAddrBox::initStyle() {
    this->setWindowTitle(tr("地址分配"));
    this->setWindowFlags(Qt::WindowCloseButtonHint);

    //    this->adjustSize();
    //        ui->horizontalLayout->setSizeConstraint(QLayout::SetFixedSize);
}

void frmAddrBox::on_btnAuto_clicked() {
    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
    ui->linfo->setText(tr("读取中......"));
    m_timer.singleShot(1500, this, [this]() {
        ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
        QHash<uint32_t, uint8_t>::iterator i;
        QList<ST_ADDR> list;
        for (i = m_list.begin(); i != m_list.end(); ++i) {
            list.append(ST_ADDR{QString("%1").arg(i.key(), 8, 16, QChar('0')), i.value()});
        }
        m_model->setListData(list);
        ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        QApplication::restoreOverrideCursor();
        ui->linfo->setText(tr("读取完成！"));
    });
    m_list.clear();
    emit get_addr();
}
