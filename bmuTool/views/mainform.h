#ifndef MAINFORM_H
#define MAINFORM_H

#include <QWidget>
#include "views/bmudebug.h"
#include "ListView.h"
#include "iconhelper.h"
#include "myhelper.h"

namespace Ui {
class MainForm;
}

class pageListView : public ListView {
    Q_OBJECT

   public:
    pageListView(QWidget *parent = Q_NULLPTR) : ListView(parent) { initUi(); }
    ~pageListView() {}

   public slots:
    void remove_device(int index) {
        index -= 1;
        m_model.removeRow(index);
    }
    void change_device(int index) {
        index -= 1;
        for (int i = 0; i < m_model.rowCount(); i++) {
            QStandardItem *item = m_model.item(i);
            if (i == index) {
                item->setIcon(QIcon(IconHelper::Instance()->getPixmap("green", QChar(0xf0a4), 30, 32, 32)));
                QFont font;
                font.setBold(true);
                item->setFont(font);
            } else {
                item->setIcon(QIcon());
                QFont font;
                font.setBold(false);
                item->setFont(font);
            }
        }
    }
    void add_device(const QString device_ip) {
        QStandardItem *newItem = new QStandardItem();
        newItem->setEditable(false);
        newItem->setData(device_ip, Qt::DisplayRole);
        newItem->setTextAlignment(Qt::AlignCenter);
        newItem->setToolTip(tr("Double-click to switch the device, right-click to delete the device"));
        m_model.appendRow(newItem);
    }

   private:
    void initUi() {
        setModel(&m_model);

        //        QStandardItem *newItem = new QStandardItem();
        //        newItem->setEditable(false);
        //        newItem->setData(tr("Home"), Qt::DisplayRole);
        //        newItem->setIcon(QIcon(IconHelper::Instance()->getPixmap("black", QChar(0xf015), 30, 32, 32)));
        //        newItem->setTextAlignment(Qt::AlignCenter);
        //        newItem->setToolTip(tr("Double-click to Show Home Page"));
        //        m_model.appendRow(newItem);
        //        newItem = new QStandardItem();
        //        newItem->setEditable(false);
        //        newItem->setData(tr("Add Device"), Qt::DisplayRole);
        //        newItem->setIcon(QIcon(IconHelper::Instance()->getPixmap("black", QChar(0xf067), 30, 32, 32)));
        //        newItem->setTextAlignment(Qt::AlignCenter);
        //        newItem->setToolTip(tr("Double-click to Add New Device"));
        //        m_model.appendRow(newItem);
        connect(this, &pageListView::signalDoubleClicked, this, &pageListView::btn_add_device);
    }
   private slots:
    void btn_add_device(const QModelIndex &iIndex) {
        //        if (iIndex.row() + 1 == this->m_model.rowCount()) {
        //            bool ok = false;
        //            QString ip_str = myHelper::showInputBox(
        //                tr("Please Input new device IP,范围[192.168.2.2-99,192.168.20.101-200]"), ok, "192.168.20.1");
        //            if (ip_str.isEmpty()) return;
        //            if (!ip_str.startsWith("192.168.2.") && !ip_str.startsWith("192.168.20.")) {
        //                myHelper::ShowMessageBoxError(tr("输入IP地址不合法！"));
        //                return;
        //            }
        //            if (myHelper::IsIP(ip_str) && ok) {
        //                emit new_device(ip_str);
        //            } else {
        //                myHelper::ShowMessageBoxError(tr("输入IP地址不合法！"));
        //            }
        //        } else {
        emit page_change(iIndex.row() + 1);
        //        }
    }
   signals:
    void new_device(QString devices);
    void page_change(int index);

   private:
    QStandardItemModel m_model;
};

class MainForm : public QWidget
{
    Q_OBJECT

public:
    explicit MainForm(QWidget *parent = nullptr);
    ~MainForm();

public slots:
    void deal_msg(const QString &msg);

private slots:
    void listMenuClick(const QPoint &pos);
    void btnClick();

private:
    Ui::MainForm *ui;
    QStringList m_pageList;
    void add_device(QString device);
    void remove_device(int device_id);
signals:
    void new_device(const QString devices);
};

#endif // MAINFORM_H
