#ifndef BUTTONDELEGATE_H
#define BUTTONDELEGATE_H

#include <QStyledItemDelegate>

class ButtonDelegate : public QStyledItemDelegate {
    Q_OBJECT
   public:
    explicit ButtonDelegate(QObject *parent = nullptr);
    static QRect buttonRect(const QRect &rect);

   protected:
    bool editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option, const QModelIndex &index) override;
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

   signals:
    void clicked(int row);

   public slots:

   private:
    enum ButtonState { ButtonStateNone, ButtonStateHover, ButtonStatePressed };
    int lastHoverRow;
};

#endif  // BUTTONDELEGATE_H
