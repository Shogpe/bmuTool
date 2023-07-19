#include "logindialog.h"
#include "config.h"
#include "myhelper.h"
#include "ui_logindialog.h"

logindialog::logindialog(QWidget *parent) : QDialog(parent), ui(new Ui::logindialog) {
    ui->setupUi(this);
    setWindowFlags(Qt::WindowCloseButtonHint);
    //在构造函数里将密码框的显示设置为黑点，不可见
    ui->lineEdit_pwd->setEchoMode(QLineEdit::Password);
}

logindialog::~logindialog() { delete ui; }

void logindialog::on_pushButton_login_clicked() {
    config cnf;
    QString qstrname = cnf.Get("user", "name").toString();
    QString qstrpasswd = cnf.Get("user", "password").toString();

    if (ui->lineEdit_uname->text() == "" || ui->lineEdit_pwd->text() == "") {
        myHelper::ShowMessageBoxError("用户名或密码不能为空!");
        ui->lineEdit_uname->setFocus();
        return;
    }
    if (ui->lineEdit_uname->text() == qstrname && ui->lineEdit_pwd->text() == qstrpasswd) {
        myHelper::loginUser = qstrname;
        accept();
        if (ui->isRemember->isChecked()) {
            // 保存密码
        }
    } else {
        //如果不正确，弹出警告框
        myHelper::ShowMessageBoxError("用户名或密码错误!");

        //如果还想清空用户名、密码框，并且光标自动跳转到用户名输入框，就继续下面
        ui->lineEdit_pwd->clear();
        ui->lineEdit_uname->setFocus();  //将光标移到用户名框内
    }
}

void logindialog::on_pushButton_exit_clicked() { close(); }
