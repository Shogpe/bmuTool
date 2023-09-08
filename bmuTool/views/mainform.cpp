#include "mainform.h"
#include "ui_mainform.h"
#include "views/bmudebug.h"

#include <myHelper.h>

MainForm::MainForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MainForm)
{
    ui->setupUi(this);

    QList<int> sizes;
    sizes << 10000 << 50000;
    ui->splitter->setSizes(sizes);
//    connect(ui->listView, &pageListView::page_change, this,
//            [this](int index) { ui->stackedWidget->setCurrentIndex(index); });
    connect(ui->listView, &pageListView::signalDoubleClicked, this,
            [this](QModelIndex iIndex) { ui->stackedWidget->setCurrentIndex(iIndex.row()+1); });

    ui->listView->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->listView, &pageListView::customContextMenuRequested, this, &MainForm::listMenuClick);
    connect(ui->stackedWidget, &QStackedWidget::widgetRemoved, ui->listView, &pageListView::remove_device);
    connect(ui->stackedWidget, &QStackedWidget::currentChanged, ui->listView, &pageListView::change_device);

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

void MainForm::add_device(int device) {
    if (this->m_pageList.contains(device)) {
        myHelper::ShowMessageBoxError(tr("Device already exists."));
        return;
    }

    if ((device < 1) || (device > 31)) return;
    qDebug() << "add page " << device;
    bmuDebug *page = new bmuDebug(this);
    page->SetCurrentBoardID(QString("%1").arg(device));
    if (!page) return;

    int index = ui->stackedWidget->addWidget(page);
    m_pageList.append(device);
    //myHelper::SetAppValue("devices", m_pageList);
    QString device_name = QString("%1").arg(device, 3, 10, QChar('0'));

    ui->listView->add_device(device);

    ui->stackedWidget->setCurrentIndex(index);
}

void MainForm::remove_device(int page_id) {
    auto page = ui->stackedWidget->widget(page_id + 1);
    if (page) {
        ui->stackedWidget->removeWidget(page);
        m_pageList.removeAt(page_id);
        //myHelper::SetAppValue("devices", m_pageList);
        page->deleteLater();
    }
}
