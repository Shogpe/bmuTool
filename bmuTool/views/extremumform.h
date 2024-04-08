#ifndef EXTREMUMFORM_H
#define EXTREMUMFORM_H

#include <QWidget>
#include <QDebug>
#include <QTimer>
#include <qstandarditemmodel.h>

namespace Ui {
class ExtremumForm;
}

class ExtremumForm : public QWidget
{
    Q_OBJECT

public:
    explicit ExtremumForm(QWidget *parent = nullptr);
    ~ExtremumForm();
    void showData(QMap<int,double>map);//显示极值数据

private:
    Ui::ExtremumForm *ui;
    QTimer *m_timer;
    QStandardItemModel *Max_model;
    QStandardItemModel *Min_model;

private slots:
    void timerUpdate();

signals:
    void getData();

};

#endif // EXTREMUMFORM_H
