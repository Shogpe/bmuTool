#include "mainform.h"
#include "ui_mainform.h"
#include "views/bmudebug.h"
#include "views/UpdateDialog/UpdateDialog.h"

#include <myHelper.h>

#define red_Style   "min-width: 16px; min-height: 16px;max-width:16px; max-height: 16px;border-radius: 8px;  border:none;background:red"
#define green_Style "min-width: 16px; min-height: 16px;max-width:16px; max-height: 16px;border-radius: 8px;  border:none;background:green"


MainForm::MainForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MainForm)
{
    ui->setupUi(this);

    QList<int> sizes;
    sizes << 10000 << 50000;
    ui->splitter->setSizes(sizes);
    connect(ui->listView, &pageListView::signalDoubleClicked, this,
            [this](QModelIndex iIndex) { ui->stackedWidget->setCurrentIndex(iIndex.row()+1); });

    ui->listView->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->listView, &pageListView::customContextMenuRequested, this, &MainForm::listMenuClick);
    connect(ui->stackedWidget, &QStackedWidget::widgetRemoved, ui->listView, &pageListView::remove_device);
    connect(ui->stackedWidget, &QStackedWidget::currentChanged, ui->listView, &pageListView::change_device);
    connect(ui->btnHome, &QPushButton::clicked, this, &MainForm::btnClick);
    connect(ui->btnAdd, &QPushButton::clicked, this, &MainForm::btnClick);
    connect(ui->btnAdd100, &QPushButton::clicked, this, &MainForm::btnClick);
    connect(ui->btnAddxxx, &QPushButton::clicked, this, &MainForm::btnClick);
    connect(ui->tableView, &QTableView::doubleClicked, this, [this](const QModelIndex &index) {
        ui->stackedWidget->setCurrentIndex(index.row() + 1);
        qDebug() << index.row() << index.column();
    });
    ui->stackedWidget->setCurrentIndex(0);
    ui->btnHome->setIcon(QIcon(IconHelper::Instance()->getPixmap("black", fa::home, 30, 32, 32)));
    ui->btnAdd->setIcon(QIcon(IconHelper::Instance()->getPixmap("black", fa::plus, 30, 32, 32)));
    ui->btnAdd100->setToolTip(tr("Add the device whose AP is CUBCHG100"));
    ui->btnAddxxx->setToolTip(tr("Add the device whose AP is not CUBCHG100"));

    m_can = new ECanClass();
    m_thread = new CanReadThread;
    m_thread->setCan(m_can);

    connect(m_thread, &CanReadThread::receive_data, this, [this](can_message_t msg) {
        recvieCANData(msg);
    });
}

MainForm::~MainForm()
{
    if (m_can) delete m_can;
    delete ui;
}

void MainForm::deal_msg(const QString& msg) {
    if (msg == "actUpgrade") {
        if (!ui->status->text().contains(tr("已连接"))) {
            myHelper::ShowMessageBoxError(tr("请打开接口!"));
            return;
        }
        if ((ui->cbProtoVer->currentIndex() != PRO_ACTIVE_AND_PASSIVE) && (ui->cbProtoVer->currentIndex() != PRO_WATER_AND_MERGE)) {
            myHelper::ShowMessageBoxError(tr("不支持该类型BMU远程升级！"));
            return;
        }
        foreach (auto var, bmuMap.values()) {
            var->SetSendByTimer(false);//关闭每个设备的定时发送
        }
        //
        auto dlg = new UpdateDialog();
        auto id = connect(
            dlg, &UpdateDialog::msg_send, this,
            [&dlg,this](uint32_t id, QByteArray b) {
                can_message_t msg;
                msg.id = id;
                msg.dlc = 8;
                msg.RTR = 0;
                msg.IDE = 1;
                memset(msg.data, 0, msg.dlc);
                memcpy(msg.data, b.data(), 8);
                if (m_can->Write(msg) == STATUS_OK) {
                    dlg->ShowWriteStatus(green_Style);
                } else {
                    dlg->ShowWriteStatus(red_Style);
                }
            },
            Qt::UniqueConnection);
        dlg->setType(ui->cbProtoVer->currentIndex());
        dlg->exec();
        disconnect(id);
        m_can->ClearBuf();
        //        dlg->deleteLater();
    }else if(msg == "action_LogView")
    {
        savelog.show();
    }
}

void MainForm::recvieCANData(can_message_t &msg)
{
    foreach (auto var, bmuMap.values()) {
        if(var->ReciveCANData(msg)){            
            break;
        }
    }
}

void MainForm::btnClick() {
    auto btn = qobject_cast<QPushButton *>(sender());
    if (!btn) return;
    qDebug() << btn->objectName();

    if (btn->objectName() == "btnOpenPoll") {
        if (btn->text() == tr("CAN连线")) {
            if (ui->CANBaudrate->currentText() == "500K") {
                m_can->canSetBaudRate(CAN_500K);
            } else if (ui->CANBaudrate->currentText() == "250K") {
                m_can->canSetBaudRate(CAN_250K);
            } else {
                m_can->canSetBaudRate(CAN_125K);
            }
            m_can->canSetMode(VCI_MODE_NORMAL);
            _canOpenIsOk = m_can->Initialize(USBCAN2, 0, 0);

            if (_canOpenIsOk == STATUS_OK) {               
                if (!m_thread->isRunning()) {
                    m_thread->start();
                }
                ui->status->setStyleSheet("color:green");
                ui->status->setText(tr("已连接"));
                btn->setText(tr("CAN断线"));
            } else {
                ui->status->setStyleSheet("color:red");
                ui->status->setText(tr("连接失败"));
            }
            QSettings("config.ini", QSettings::IniFormat).setValue("bmu/baudrate", ui->CANBaudrate->currentText());
        } else {
            if (m_thread->isRunning()) {
                m_thread->stopImmediately();
            }
            btn->setText(tr("CAN连线"));
            m_can->Uninitialize();
            _canOpenIsOk = FALSE;
            ui->status->setStyleSheet("color:black");
            ui->status->setText(tr("连接关闭"));
        }
    } else if (btn->objectName() == "setCutOffVoltage") {

    } else if (btn->objectName() == "setMaxI") {

    } else if (btn->objectName() == "btnHome") {
        ui->stackedWidget->setCurrentIndex(0);
    } else if (btn->objectName() == "btnAdd") {
        bool ok = false;
        QString addr_str = myHelper::showInputBox(tr("请输入设备地址 ") + "[1,31]", ok);
        if (ok) {
            int val = addr_str.toInt(&ok);
            if (ok) {
                if (val >= 1 && val <= 31) {
                    add_device(val);
                }else {
                    myHelper::ShowMessageBoxError(tr("输入设备编号不合法！"));
                }
            }
        }
    } else if (btn->objectName() == "btnAdd100") {

    } else if (btn->objectName() == "btnAddxxx") {

    }
}

void MainForm::listMenuClick(const QPoint &pos) {  // Handle global position
    QListView *view = qobject_cast<QListView *>(sender());
    QModelIndex index;
    if (!view) {
        auto v = qobject_cast<QTableView *>(sender());
        if (v) index = v->indexAt(pos);
    } else {
        index = view->indexAt(pos);
    };
    //    if (index.row() + 1 == view->model()->rowCount()) return;
    if (!index.isValid()) return;
    // Create menu and insert some actions
    QMenu *myMenu = new QMenu(this);
    myMenu->addAction(tr("remove device"), this, [this, index]() { this->remove_device(index.row()); });
    // Show context menu at handling position
    myMenu->move(cursor().pos());
    myMenu->show();
    myMenu->setAttribute(Qt::WA_DeleteOnClose);
}

void MainForm::add_device(int addr) {

    if ((addr < 1) || (addr > 31)) return;

    if (bmuMap.keys().contains(addr)) {
        myHelper::ShowMessageBoxError(tr("Device already exists."));
        return;
    }    
    qDebug() << "add dev " << addr;

    bmuDebug *page = new bmuDebug(this);
    page->SetCurrentBoardID(QString("%1").arg(addr));
    page->CANOpenIsoK = _canOpenIsOk;
    if (!page) return;

    int index = ui->stackedWidget->addWidget(page);
    bmuMap[addr] = page;
    QString device_name = QString("bmu_")+QString("%1").arg(addr, 3, 10, QChar('0'));

    ui->listView->add_device(addr);

    ui->stackedWidget->setCurrentIndex(index);
}

void MainForm::remove_device(int page_id) {
    auto page = ui->stackedWidget->widget(page_id + 1);
    if (page) {
        ui->stackedWidget->removeWidget(page);
        m_pageList.removeAt(page_id);
        page->deleteLater();
    }
}
