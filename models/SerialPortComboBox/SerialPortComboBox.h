#ifndef SERIALPORTCOMBOBOX_H
#define SERIALPORTCOMBOBOX_H

#include <QAbstractItemView>
#include <QApplication>
#include <QComboBox>
#include <QStandardItemModel>
#include <QStyledItemDelegate>
class ComboBoxDelegate : public QStyledItemDelegate {
   public:
    using QStyledItemDelegate::QStyledItemDelegate;
    void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override {
        QStyleOptionViewItem opt(option);
        initStyleOption(&opt, index);
        opt.text = index.data(Qt::UserRole).toString();
        const QWidget* widget = opt.widget;
        QStyle* style = widget ? widget->style() : QApplication::style();
        style->drawControl(QStyle::CE_ItemViewItem, &opt, painter, widget);
    }
};
class SerialPortComboBox : public QComboBox {
   public:
    SerialPortComboBox(QWidget* parent = Q_NULLPTR);
    void showPopup() override;
};

#endif  // SERIALPORTCOMBOBOX_H
