#include "mainform.h"
#include "ui_mainform.h"

MainForm::MainForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MainForm)
{
    ui->setupUi(this);

    QList<int> sizes;
    sizes << 10000 << 50000;
    ui->splitter->setSizes(sizes);
    connect(ui->listView, &pageListView::page_change, this,
            [this](int index) { ui->stackedWidget->setCurrentIndex(index); });

    ui->listView->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->listView, &pageListView::customContextMenuRequested, this, &MainForm::listMenuClick);
    connect(ui->stackedWidget, &QStackedWidget::widgetRemoved, ui->listView, &pageListView::remove_device);
    connect(ui->stackedWidget, &QStackedWidget::currentChanged, ui->listView, &pageListView::change_device);
    connect(this, &MainForm::new_device, ui->listView, &pageListView::add_device);
    //
    connect(ui->enable_all, &QPushButton::released, this, &MainForm::btnClick);
    connect(ui->disable_all, &QPushButton::released, this, &MainForm::btnClick);
    connect(ui->setCutOffVoltage, &QPushButton::released, this, &MainForm::btnClick);
    connect(ui->setMaxI, &QPushButton::released, this, &MainForm::btnClick);
    connect(ui->btnHome, &QPushButton::clicked, this, &MainForm::btnClick);
    connect(ui->btnAdd, &QPushButton::clicked, this, &MainForm::btnClick);
    connect(ui->btnAdd100, &QPushButton::clicked, this, &MainForm::btnClick);
    connect(ui->btnAddxxx, &QPushButton::clicked, this, &MainForm::btnClick);
    connect(ui->tableView, &QTableView::doubleClicked, this, [this](const QModelIndex &index) {
        ui->stackedWidget->setCurrentIndex(index.row() + 1);
        qDebug() << index.row() << index.column();
    });
    QStringList pageList = myHelper::GetAppValue("devices").toStringList();
    qDebug() << pageList;
    foreach (QString device, pageList) {
        if (m_pageList.contains(device)) {
            add_device(device);
        }
    }
    ui->stackedWidget->setCurrentIndex(0);
    ui->btnHome->setIcon(QIcon(IconHelper::Instance()->getPixmap("black", fa::home, 30, 32, 32)));
    ui->btnAdd->setIcon(QIcon(IconHelper::Instance()->getPixmap("black", fa::plus, 30, 32, 32)));
    ui->btnAdd100->setToolTip(tr("Add the device whose AP is CUBCHG100"));
    ui->btnAddxxx->setToolTip(tr("Add the device whose AP is not CUBCHG100"));
}

MainForm::~MainForm()
{
    delete ui;
}

void MainForm::deal_msg(const QString& msg) {


}

void MainForm::btnClick() {
    auto btn = qobject_cast<QPushButton *>(sender());
    if (!btn) return;
    qDebug() << btn->objectName();

    if (btn->objectName() == "enable_all" || btn->objectName() == "disable_all") {
        if (myHelper::ShowMessageBoxQuesion(btn->text() + "?") != QDialog::Accepted) return;
        ui->enable_all->setEnabled(false);
        ui->disable_all->setEnabled(false);
        QTimer::singleShot(5000, this, [this]() {
            ui->enable_all->setEnabled(true);
            ui->disable_all->setEnabled(true);
        });
        double val = btn->objectName() == "enable_all" ? 0xFFFF : 0x0;
        emit set_all_channels("设置充电允许", val);
    } else if (btn->objectName() == "setCutOffVoltage") {
        bool ok = false;
        QString value = myHelper::showInputBox(tr("请输入 充电截止电压 ") + "(2.8-3.6V)", ok);
        if (ok) {
            double val = value.toDouble(&ok);
            if (ok) {
                if (val >= 2.8 && val <= 3.6) {
                    emit set_all_channels("设置充电截止电压", val);
                } else {
                    myHelper::ShowMessageBoxError(tr("Value is out of range"));
                }
            }
        }
    } else if (btn->objectName() == "setMaxI") {
        bool ok = false;
        QString value = myHelper::showInputBox(tr("请输入 设置最大充电电流 ") + "(0-5A)", ok);
        if (ok) {
            double val = value.toDouble(&ok);
            if (ok) {
                if (val > 0 && val <= 5) {
                    emit set_all_channels("设置最大充电电流", val);
                } else {
                    myHelper::ShowMessageBoxError(tr("Value is out of range"));
                }
            }
        }
    } else if (btn->objectName() == "btnHome") {
        ui->stackedWidget->setCurrentIndex(0);
    } else if (btn->objectName() == "btnAdd") {
        bool ok = false;
        //        QString ip_str = myHelper::showInputBox(
        //            tr("Please Input new device IP,范围[192.168.2.2-99,192.168.20.101-200]"), ok, "192.168.20.1");
        //        if (ip_str.isEmpty()) return;
        //        if (!ip_str.startsWith("192.168.2.") && !ip_str.startsWith("192.168.20.")) {
        //            myHelper::ShowMessageBoxError(tr("输入IP地址不合法！"));
        //            return;
        //        }
        //        if (myHelper::IsIP(ip_str) && ok) {
        //            add_device(ip_str);
        //        } else {
        //            myHelper::ShowMessageBoxError(tr("输入IP地址不合法！"));
        //        }
        QString ip_str = myHelper::showInputBox(tr("请输入设备编号 ") + "[2,200]", ok);
        if (ok) {
            int val = ip_str.toInt(&ok);
            if (ok) {
                if (val >= 2 && val <= 100) {
                    add_device(QString("192.168.2.%1").arg(val));
                } else if (val >= 101 && val <= 200) {
                    add_device(QString("192.168.20.%1").arg(val));
                } else {
                    myHelper::ShowMessageBoxError(tr("输入设备编号不合法！"));
                }
            }
        }
    } else if (btn->objectName() == "btnAdd100") {
        add_device("192.168.20.1");
    } else if (btn->objectName() == "btnAddxxx") {
        add_device("192.168.10.1");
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

void MainForm::add_device(QString device) {
    if (this->m_pageList.contains(device)) {
        myHelper::ShowMessageBoxError(tr("Device already exists."));
        return;
    }
    if (!myHelper::IsIP(device)) return;
    int device_index = 0;
    int device_ap = 0;
    if (device == "192.168.20.1") {
        device_index = 100;
        device_ap = 1;
    } else if (device == "192.168.10.1") {
        device_index = 100;
        device_ap = 2;
    } else if (device.startsWith("192.168.2.")) {
        device_index = myHelper::IPV4StringToInteger(device);
        device_index &= 0xFF;
    } else if (device.startsWith("192.168.20.")) {
        device_index = myHelper::IPV4StringToInteger(device);
        device_index &= 0xFF;
    }
    if ((device_index < 1) || (device_index > 200)) return;
    qDebug() << "add page " << device;
    charge_tool *page = new charge_tool(this);
    if (!page) return;
    page->set_ip_addr(device);
    int index = ui->stackedWidget->addWidget(page);
    m_pageList.append(device);
    myHelper::SetAppValue("devices", m_pageList);
    QString device_name = QString("%1").arg(device_index, 3, 10, QChar('0'));
    if (device_ap == 1) {
        device_name = ("CUBCHG100");
    } else if (device_ap == 2) {
        device_name = ("CUBCHGxxx");
    }
    emit new_device(device_name);
    m_summary_model->appendRow(device_name, {});
    ui->stackedWidget->setCurrentIndex(index);
    connect(this, &MainPage::set_all_channels, page, &charge_tool::set_all_channels);
    connect(page, &charge_tool::data_update, this, [this](QString device, const QMap<QString, double> &data) {
        int device_id = m_pageList.indexOf(device);
        if (device_id >= 0) {
            ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
            m_summary_model->updateRow(device_id, data);
            ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
            // ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
        }
    });
}

void MainForm::remove_device(int page_id) {
    auto page = ui->stackedWidget->widget(page_id + 1);
    if (page) {
        ui->stackedWidget->removeWidget(page);
        m_pageList.removeAt(page_id);
        m_summary_model->removeRow(page_id);
        myHelper::SetAppValue("devices", m_pageList);
        //        page->close();
        page->deleteLater();
    }
}
