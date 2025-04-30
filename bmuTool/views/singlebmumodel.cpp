#include "singlebmumodel.h"
#include <QDebug>
SingleBmuModel::SingleBmuModel(QObject *parent) : QAbstractTableModel(parent) {
    headers = QStringList{
        "Number", "Cell Vol(V)", "Vol Diff(mV)", "Pack Temp(℃)", "DisChgAh", "ChgAh", "BalanceStatus","Cali Para"
    };
}

QVariant SingleBmuModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (orientation == Qt::Horizontal && Qt::DisplayRole == role) {
        if (section < headers.count()) {
            return headers.at(section);
        }
    } else if (orientation == Qt::Vertical && Qt::DisplayRole == role) {
        if (section < rowCount()) {
            return section + 1;
        }
    }
    return QVariant();
}

int SingleBmuModel::rowCount(const QModelIndex &parent) const {
    if (parent.isValid()) return 0;
    return list.count();
}

int SingleBmuModel::columnCount(const QModelIndex &parent) const {
    if (parent.isValid()) return 0;

    return headers.count();
}
// 表格可选中、可复选
Qt::ItemFlags SingleBmuModel::flags(const QModelIndex &index) const {
    if (!index.isValid()) return QAbstractItemModel::flags(index);

    Qt::ItemFlags flags = Qt::ItemIsEnabled | Qt::ItemIsSelectable;
    if (index.column() == 0) flags |= Qt::ItemIsUserCheckable;

    return flags;
}
bool SingleBmuModel::setData(const QModelIndex &index, const QVariant &value, int role) {
    if (!index.isValid()) return false;

    if (role == Qt::CheckStateRole && index.column() == 0) {
        qDebug() << "old:" << checkList.value(index.row(), -1);
        checkList[index.row()] = (value == Qt::Checked ? Qt::Checked : Qt::Unchecked);
        qDebug() << "new:" << checkList.value(index.row());
        emit dataChanged(index, index);
        return true;
        //        if (checkList.count() < index.row()) {
        //            checkList.replace(index.row(), value == Qt::Checked ? Qt::Checked : Qt::Unchecked);
        //            qDebug() << checkList.at(index.row());
        //            return true;
        //        }
    }
    return QAbstractTableModel::setData(index, value, role);
}
QVariant SingleBmuModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid()) return QVariant();
    int row = index.row();
    int col = index.column();
    switch (role) {
        case Qt::DisplayRole: {
            if (row < list.count()) {
                if (col == 0) {
                    return row + 1;
                } else {
                    col -= 1;
                    if (col < list.at(row).count()) {
                        return list.at(row).at(col);
                    }
                }
            }
            break;
        }
        case Qt::CheckStateRole: {
            if (col == 0) {
                return checkList.value(row) == Qt::Checked ? Qt::Checked : Qt::Unchecked;
            }
            break;
        }
    }
    return QVariant();
}
void SingleBmuModel::setBmuData(BMU_DATA_T &bmu_data) {
    QList<QStringList> data;
    for (int row = 0; row < bmu_data.NcellU; ++row) {
        QStringList row_data;

        if (row < bmu_data.NcellU) {
            // 显示单体电压
            row_data << QString::number(bmu_data.Ucell[row],'f',3);
            if (bmu_data.Ucell[row] > bmu_data.UcellMax[row]) {
                bmu_data.UcellMax[row] = bmu_data.Ucell[row];
            }
            if (bmu_data.Ucell[row] < bmu_data.UcellMin[row] || bmu_data.UcellMin[row] < 0.5f) {
                bmu_data.UcellMin[row] = bmu_data.Ucell[row];
            }
            bmu_data.UcellDiff[row] = bmu_data.UcellMax[row] - bmu_data.UcellMin[row];          
            bmu_data.UcellDiff[row] *= 1000;
            // 显示电压极差
            row_data << QString::number(bmu_data.UcellDiff[row]);
        } else {
            row_data << ""
                     << "";
        }
        // 显示电池温度
        if (row < bmu_data.NcellT) {
            row_data << QString::number(bmu_data.Tcell[row]);
        } else {
            row_data << "";
        }

//        if(bmu_data.Tcell[row]!=0){
//            row_data << QString::number(bmu_data.Tcell[row]);
//        }else{
//            row_data << "";
//        }

        // 显示放电容量，充电容量
        if (row < bmu_data.NcellU) {
            row_data << QString::number(bmu_data.Edischg[row]);
            row_data << QString::number(bmu_data.Echg[row]);
        } else {
            row_data << ""
                     << "";
        }
        // 显示状态
        QStringList status;
        if ((bmu_data.Ubreak >> row) & 0x01) {
            status << "断线";
        }
//        if ((bmu_data.Ubreak2 > 0) && (row % (bmu_data.NcellU / 4)) == 0) {
//            int group = row / (bmu_data.NcellU / 4);
//            if (((bmu_data.Ubreak2 >> group) & 0x01) > 0) {
//                //                status << QString("%1%2").arg(group + 1).arg(tr("-断线"));
//                status << tr("负断线");
//            }
//        }
        if ((bmu_data.BalanceStatus >> row) & 0x01) {
            status << tr("均衡");
        }
        if ((bmu_data.BalanceErr >> row) & 0x01) {
            status << tr("均衡故障");
        }


//        if (bmu_data.BalanceN > 0) {
//            int i = row / 8;
//            int r = row % 8;
//            if ((bmu_data.BalanceByte[i] >> r) & 0x01) {
//                status << tr("均衡");
//            }
//        }
        row_data << status.join(",");

        // 单体电压校准状态
        if (row < bmu_data.NcellU) {
            // 显示单体电压
            row_data << QString::number(bmu_data.CaliPara[row],'f',4);
        } else {
            row_data << "";
        }

        data.append(row_data);
    }
    if (list.count() != data.count()) {
        beginResetModel();
        list = data;
        checkList.reserve(list.count());
        endResetModel();
    } else {
        list = data;
        emit dataChanged(index(0, 0), index(list.count() - 1, columnCount() - 1), QVector<int>());
    }
}
void SingleBmuModel::setBmuData(WM_BMU_DATA_T &bmu_data) {
    QList<QStringList> data; 
    for (int row = 0; row < bmu_data.u8_NcellU; ++row) {
        QStringList row_data;

        if (row < bmu_data.u8_NcellU) {
            // 显示单体电压
            row_data << QString::number(bmu_data.d_Ucell[row],'f',3);
            if (bmu_data.d_Ucell[row] > bmu_data.UcellMax[row]) {
                bmu_data.UcellMax[row] = bmu_data.d_Ucell[row];
            }
            if (bmu_data.d_Ucell[row] < bmu_data.UcellMin[row] || bmu_data.UcellMin[row] < 0.5f) {
                bmu_data.UcellMin[row] = bmu_data.d_Ucell[row];
            }
            bmu_data.UcellDiff[row] = bmu_data.UcellMax[row] - bmu_data.UcellMin[row];
            bmu_data.UcellDiff[row] *= 1000;
            // 显示电压极差mv
            row_data << QString::number(bmu_data.UcellDiff[row]);
        } else {
            row_data << ""
                     << "";
        }
        // 显示电池温度
        if (row < bmu_data.u8_NcellT) {
            row_data << QString::number(bmu_data.d_Tcell[row]);
        } else {
            row_data << "";
        }
        // 显示放电容量，充电容量
        if (row < bmu_data.u8_NcellU) {
            if(bmu_data.bl_isWaterVersion){
                row_data << QString::number(bmu_data.u16_DisCcell[row]);
            }else{
                row_data << QString::number((int16_t)bmu_data.u16_DisCcell[row]);
            }
            row_data << QString::number(bmu_data.u16_ChgCcell[row]);
        } else {
            row_data << ""
                     << "";
        }
        // 显示状态
        QStringList status;
        if ((bmu_data.u64_OpenLineCH >> row) & 0x01) {
            status << "断线";
        }
        if ((bmu_data.u8_OpenLineCH > 0) && (row % (bmu_data.u8_NcellU / 4)) == 0) {
            int group = row / (bmu_data.u8_NcellU / 4);
            if (((bmu_data.u8_OpenLineCH >> group) & 0x01) > 0) {
                                status << QString("%1%2").arg(group + 1).arg(tr("-断线"));
            }
        }
        if ((bmu_data.u64_BalanceStatus >> row) & 0x01) {
            status << tr("均衡");
        }
        if ((bmu_data.u64_ChlLockStatus >> row) & 0x01) {
            status << tr("均衡故障/闭锁");
        }
//        if (bmu_data.BalanceN > 0) {
//            int i = row / 8;
//            int r = row % 8;
//            if ((bmu_data.BalanceByte[i] >> r) & 0x01) {
//                status << tr("均衡");
//            }
//        }

        // 显示均衡电流
        if ((bmu_data.u64_BalanceStatus >> row) & 0x01) {
            if(bmu_data.bl_isWaterVersion){
                status<<QString::number(bmu_data.d_BalanceCurWater[row/(bmu_data.u8_NcellU/SYS_Modules_WATER)],'f',1)+" A" ;
            }else{
                status<<QString::number(bmu_data.d_BalanceCur[row],'f',1)+" A" ;
            }
        }

        // 显示概述状态，主要针对液冷52串
//        if(bmu_data.bl_isWaterVersion){
//            QStringList status;
//            switch (row) {
//            case 0:
//                status << ;
//                break;
//            default:
//                break;
//            }
//        }

        row_data << status.join(",");

        // 单体电压校准状态
        if (row < bmu_data.u8_NcellU) {
            // 显示单体电压
            row_data << QString::number(bmu_data.d_CaliPara[row],'f',4);
        } else {
            row_data << "";
        }

        data.append(row_data);
    }
    if (list.count() != data.count()) {
        beginResetModel();
        list = data;
        checkList.reserve(list.count());
        endResetModel();
    } else {
        list = data;
        emit dataChanged(index(0, 0), index(list.count() - 1, columnCount() - 1), QVector<int>());
    }
}
// void SingleBmuModel::mousePressEvent(QMouseEvent *event)
//{
//     QModelIndex clickedIndex = this->indexAt(QPoint(event->x(), event->y()));

//    bool isShiftClicked = Qt::LeftButton == event->button() && (event->modifiers() & Qt::ShiftModifier);
//    if (clickedIndex.isValid() && isShiftClicked)
//    {
//        bool isRowSelected = this->selectionModel()->isRowSelected(clickedIndex.row(),
//                                                                   clickedIndex.parent());
//        if (!isRowSelected)
//        {
//            QModelIndex initialIndex = this->model()->index(0, 0);
//            this->selectionModel()->clear();
//            this->selectionModel()->select(QItemSelection(initialIndex, clickedIndex),
//                                           QItemSelectionModel::Select);
//            event->accept();
//            return;
//        }
//    }

//    QTableView::mousePressEvent(event);
//}
