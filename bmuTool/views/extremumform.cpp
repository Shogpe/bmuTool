#include "extremumform.h"
#include "ui_extremumform.h"

#include <qstandarditemmodel.h>

ExtremumForm::ExtremumForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ExtremumForm)
{
    ui->setupUi(this);
    this->setWindowTitle(tr("极值显示"));

    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableView->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableView_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableView_2->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    //设置表头
    Max_model = new QStandardItemModel(5, 2,nullptr);
    Min_model = new QStandardItemModel(5, 2,nullptr);
    Max_model->setHorizontalHeaderItem(0, new QStandardItem(QObject::tr("Number")));
    Max_model->setHorizontalHeaderItem(1, new QStandardItem(QObject::tr("Cell Vol(v)")));
    Min_model->setHorizontalHeaderItem(0, new QStandardItem(QObject::tr("Number")));
    Min_model->setHorizontalHeaderItem(1, new QStandardItem(QObject::tr("Cell Vol(v)")));

    m_timer = new QTimer();
    m_timer->setInterval(100);
    connect(m_timer, &QTimer::timeout, this, &ExtremumForm::timerUpdate);
    m_timer->start();
}

ExtremumForm::~ExtremumForm()
{
    delete ui;
}

void ExtremumForm::showData(QMap<int,double>map)
{
    //将键从大到小排序
    QList<int> keys = map.keys();
    std::sort(keys.begin(), keys.end(), [&](const int &key1, const int &key2) {
        return map.value(key1) > map.value(key2);
    });
    QStandardItem *item;
    //获取最大五个
    for(int i=0;i<5;i++)
    {
        item=new QStandardItem(QString::number(keys.at(i)));
        Max_model->setItem(i,0,item);
        item=new QStandardItem(QString::number(map.value(keys.at(i))));
        Max_model->setItem(i,1,item);
    }
    //获取最小的五个
    for(int i=keys.count()-1;i>=keys.count()-5;i--)
    {
        item=new QStandardItem(QString::number(keys.at(i)));
        Min_model->setItem(keys.count()-i-1,0,item);
        item=new QStandardItem(QString::number(map.value(keys.at(i))));
        Min_model->setItem(keys.count()-i-1,1,item);
    }
    ui->tableView->setModel(Max_model);
    ui->tableView_2->setModel(Min_model);
}

void ExtremumForm::timerUpdate()
{
    emit getData();
}
