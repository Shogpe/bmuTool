#ifndef LOCALIDSETFORM_H
#define LOCALIDSETFORM_H

#include <QWidget>

namespace Ui {
class LocalIDSetForm;
}

class LocalIDSetForm : public QWidget
{
    Q_OBJECT

public:
    explicit LocalIDSetForm(QWidget *parent = nullptr);
    ~LocalIDSetForm();

private slots:
    void on_pb_localIDlock_clicked();

    void on_pb_localIUnDlock_clicked();

signals:
    void valueChange(QByteArray b);

private:
    Ui::LocalIDSetForm *ui;

    QByteArray Value;
};

#endif // LOCALIDSETFORM_H
