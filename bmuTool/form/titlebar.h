#ifndef TITLEBAR_H
#define TITLEBAR_H

#include <QtCore>
#include <QtGui>
#include <QtNetwork>

#if (QT_VERSION > QT_VERSION_CHECK(5, 0, 0))
#include <QtWidgets>
#endif

#ifdef quc
#if (QT_VERSION < QT_VERSION_CHECK(5, 7, 0))
#include <QtDesigner/QDesignerExportWidget>
#else
#include <QtUiPlugin/QDesignerExportWidget>
#endif

class QDESIGNER_WIDGET_EXPORT QUIWidget : public QDialog
#else
class TitleBar : public QDialog
#endif

{
    Q_OBJECT
    Q_ENUMS(Style)
    Q_PROPERTY(QString title READ getTitle WRITE setTitle)
    Q_PROPERTY(Qt::Alignment alignment READ getAlignment WRITE setAlignment)

   public:
    //将部分对象作为枚举值暴露给外部
    enum Widget {
        Lab_Ico = 0,         //左上角图标
        BtnMenu = 1,         //下拉菜单按钮
        BtnMenu_Min = 2,     //最小化按钮
        BtnMenu_Max = 3,     //最大化按钮
        BtnMenu_Normal = 4,  //还原按钮
        BtnMenu_Close = 5    //关闭按钮
    };

    //样式枚举
    enum Style {
        Style_Silvery = 0,     //银色样式
        Style_Blue = 1,        //蓝色样式
        Style_LightBlue = 2,   //淡蓝色样式
        Style_DarkBlue = 3,    //深蓝色样式
        Style_Gray = 4,        //灰色样式
        Style_LightGray = 5,   //浅灰色样式
        Style_DarkGray = 6,    //深灰色样式
        Style_Black = 7,       //黑色样式
        Style_LightBlack = 8,  //浅黑色样式
        Style_DarkBlack = 9,   //深黑色样式
        Style_PSBlack = 10,    // PS黑色样式
        Style_FlatBlack = 11,  //黑色扁平样式
        Style_FlatWhite = 12   //白色扁平样式
    };

   public:
    explicit TitleBar(QWidget *parent = 0);
    ~TitleBar();
    static void setStyle(TitleBar::Style style);

   protected:
    bool eventFilter(QObject *obj, QEvent *evt);

   private:
    QVBoxLayout *verticalLayout1;
    QWidget *widgetMain;
    QVBoxLayout *verticalLayout2;
    QWidget *widgetTitle;
    QHBoxLayout *horizontalLayout4;
    QLabel *labIco;
    QLabel *labTitle;
    QWidget *widgetMenu;
    QHBoxLayout *horizontalLayout;
    QToolButton *btnMenu;
    QPushButton *btnMenu_Min;
    QPushButton *btnMenu_Max;
    QPushButton *btnMenu_Close;
    QWidget *widget;
    QVBoxLayout *verticalLayout3;

   private:
    bool max;        //是否处于最大化状态
    QRect location;  //鼠标移动窗体后的坐标位置

    QString title;            //标题
    Qt::Alignment alignment;  //标题文本对齐
    bool minHide;             //最小化隐藏
    QWidget *mainWidget;      //主窗体对象

   public:
    QLabel *getLabIco() const;
    QLabel *getLabTitle() const;
    QToolButton *getBtnMenu() const;
    QPushButton *getBtnMenuMin() const;
    QPushButton *getBtnMenuMax() const;
    QPushButton *getBtnMenuMClose() const;

    Style getStyle() const;
    QString getTitle() const;
    Qt::Alignment getAlignment() const;

    QSize sizeHint() const;
    QSize minimumSizeHint() const;

   private slots:
    void initControl();  //初始化控件
    void initForm();     //初始化窗体
    void changeStyle();  //更换样式
    void changeLangue(); //改变语言

   private slots:
    void on_btnMenu_Min_clicked();
    void on_btnMenu_Max_clicked();
    void on_btnMenu_Close_clicked();

   public Q_SLOTS:
    //设置部件图标
    void setIcon(TitleBar::Widget widget, QChar str, quint32 size = 14);
    void setIconMain(QChar str, quint32 size = 14);
    //设置部件图片
    void setPixmap(TitleBar::Widget widget, const QString &file, const QSize &size = QSize(16, 16));
    //设置部件是否可见
    void setVisible(TitleBar::Widget widget, bool visible = true);
    //设置只有关闭按钮
    void setOnlyCloseBtn();

    //设置标题栏高度
    void setTitleHeight(int height);
    //设置按钮统一宽度
    void setBtnWidth(int width);

    //设置标题及文本样式
    void setTitle(const QString &title);
    void setAlignment(Qt::Alignment alignment);

    //设置最小化隐藏
    void setMinHide(bool minHide);

    //设置主窗体
    void setMainWidget(QWidget *mainWidget);

   Q_SIGNALS:
    void changeStyle(const QString &qssFile);
    void closing();
};
#endif  // TITLEBAR_H
