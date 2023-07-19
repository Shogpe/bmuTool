#ifndef FRMMAIN_H
#define FRMMAIN_H

#include <QMainWindow>
class QPushButton;
class QLineEdit;

namespace Ui {
class QUICreator;
}

class QUICreator : public QMainWindow {
    Q_OBJECT

   public:
    explicit QUICreator(QWidget *parent = 0);
    ~QUICreator();

   private:
    Ui::QUICreator *ui;

    QFont iconFont;         //图形字体
    QList<QWidget *> frms;  //设备面板对象集合
    QList<QWidget *> labs;  //图形字体对象集合

    QString currentFile;       //当前QSS文件
    QString currentQSS;        //当前QSS文本
    QString textColor;         //文本颜色
    QString panelColor;        //面板颜色
    QString borderColor;       //边框颜色
    QString normalColorStart;  //普通渐变开始颜色
    QString normalColorEnd;    //普通渐变结束颜色
    QString colorDarkStart;    //加深渐变开始颜色
    QString darkColorEnd;      //加深渐变结束颜色
    QString highColor;         //边缘高亮颜色

   private slots:
    void initForm();
   private:

   protected:

   public slots:
    //当QUI样式改变时自动应用颜色值
    //    void changeStyle(const QString &qssFile);
};

#endif  // FRMMAIN_H
