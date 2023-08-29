#ifndef FRMADDRBOX_H
#define FRMADDRBOX_H

#include <QAbstractTableModel>
#include <QDialog>
#include <QTimer>
#include "buttondelegate.h"
namespace Ui {
class frmAddrBox;
}
typedef struct _ADDR_T {
    QString Uid;
    int addr;
} ST_ADDR;
enum ColumnIndex { Column_ID = 0, Column_UID = 1, Column_Addr = 2, Column_Action };
class addrModel : public QAbstractTableModel {
    Q_OBJECT

   public:
    explicit addrModel(QObject *parent = nullptr) {
        Q_UNUSED(parent);
        m_HorizontalHeader = QStringList{
            "No.",
            "UID",
            "Addr",
            "Action",
        };
    }
    void setHorizontalHeader(const QStringList &headers) { m_HorizontalHeader = headers; }
    QVariant headerData(int section, Qt::Orientation orientation, int role) const {
        if (orientation == Qt::Horizontal && Qt::DisplayRole == role) {
            if (section < m_HorizontalHeader.count()) {
                return m_HorizontalHeader.at(section);
            }
        }
        return QAbstractTableModel::headerData(section, orientation, role);
    }
    // Basic functionality:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override {
        if (parent.isValid()) return 0;
        return m_list.count();
    }
    int columnCount(const QModelIndex &parent = QModelIndex()) const override {
        if (parent.isValid()) return 0;
        return m_HorizontalHeader.count();
    }
    Qt::ItemFlags flags(const QModelIndex &index) const {
        if (!index.isValid()) return Qt::NoItemFlags;

        Qt::ItemFlags flag = QAbstractItemModel::flags(index);

        // flag|=Qt::ItemIsEditable // 设置单元格可编辑,此处注释,单元格无法被编辑
        return flag;
    }
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override {
        if (index.isValid()) {
            if (role == Qt::EditRole) {
//                const int row = index.row();
//                switch (row) {
//                    default:
//                        break;
//                }
            } else if (role == Qt::UserRole) {
                usrRole[index.row()] = value;
                emit dataChanged(index, index, {role});
            }
        }
        return false;
    }
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override {
        if (!index.isValid()) return QVariant();
        int row = index.row();
        int col = index.column();
        switch (role) {
            case Qt::DisplayRole: {
                if (row < m_list.count()) {
                    if (col == Column_ID) {
                        return row + 1;
                    } else if (col == Column_UID) {
                        return m_list.at(row).Uid;
                    } else if (col == Column_Addr) {
                        return m_list.at(row).addr;
                    } else if (col == Column_Action) {
                        return "设置地址";
                    }
                }
                break;
            }
            case Qt::UserRole: {
                return usrRole.value(index.row(), 0);
            }
            case Qt::TextAlignmentRole: {
                return Qt::AlignCenter;
            }
            default:
                break;
        }
        return QVariant();
    }
    //    bool setData(const QModelIndex &index, const QVariant &value, int role);
    void setListData(QList<ST_ADDR> list) {
        beginResetModel();
        m_list = list;
        endResetModel();
    }

   private:
    QStringList m_HorizontalHeader;
    QList<ST_ADDR> m_list;
    QHash<int, QVariant> usrRole;
};
class frmAddrBox : public QDialog {
    Q_OBJECT

   public:
    explicit frmAddrBox(QWidget *parent = 0);
    ~frmAddrBox();
    int ProtocolVersion = 0;

    void setMessage(const QString title);
   public slots:
    void setList(uint32_t uid, uint8_t addr) {
        m_list[uid] = addr;
        qDebug("list len:%d\n", m_list.count());
    }
   private slots:
    void on_btnAuto_clicked();

   signals:
    void set_addr(QString uid, int old_addr, int new_addr);
    void get_addr();

   private:
    QTimer m_timer;
    Ui::frmAddrBox *ui;
    addrModel *m_model;
    QHash<uint32_t, uint8_t> m_list;
    void initStyle();  // 初始化无边框窗体    
};

#endif  // FRMADDRBOX_H
