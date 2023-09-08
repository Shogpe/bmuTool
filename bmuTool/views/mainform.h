#ifndef MAINFORM_H
#define MAINFORM_H

#include <QWidget>
#include "ListView.h"
#include "iconhelper.h"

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
    void add_device(int device_ip) {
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
    };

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
    QList<int> m_pageList;
    void add_device(int deviceid);
    void remove_device(int device_id);
};

#endif // MAINFORM_H
