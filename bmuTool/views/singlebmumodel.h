#ifndef SINGLEBMUMODEL_H
#define SINGLEBMUMODEL_H

#include <QAbstractTableModel>
#include <QItemSelectionModel>
#include <QMouseEvent>
#include "can_protocol.h"
class SingleBmuModel : public QAbstractTableModel {
    Q_OBJECT

   public:
    explicit SingleBmuModel(QObject *parent = nullptr);

    // Header:
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    // Basic functionality:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role);
    void setBmuData(BMU_DATA_T &bmu_data);
    void setBmuData(WM_BMU_DATA_T &bmu_data);
    uint64_t getChecked() {
        uint64_t value = 0;
        QHash<int, uint>::iterator iter;
        for (iter = checkList.begin(); iter != checkList.end(); ++iter) {
            if (iter.value()) value |= (uint64_t(0x01) << iter.key());
        }
        return value;
    }

   protected:
    void mousePressEvent(QMouseEvent *event);

   private:
    QStringList headers;
    QList<QStringList> list;
    QHash<int, uint> checkList;
};

#endif  // SINGLEBMUMODEL_H
