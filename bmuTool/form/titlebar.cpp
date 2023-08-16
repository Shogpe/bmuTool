#include "titlebar.h"
#include "FramelessHelper.h"
#include "iconhelper.h"
#include "notes.h"

#include <myHelper.h>
TitleBar::TitleBar(QWidget *parent) : QDialog(parent) {
    this->initControl();
    this->initForm();
}

TitleBar::~TitleBar() { delete widgetMain; }

bool TitleBar::eventFilter(QObject *obj, QEvent *evt) {
    static QPoint mousePoint;
    static bool mousePressed = false;

    QMouseEvent *event = static_cast<QMouseEvent *>(evt);
    if (event->type() == QEvent::MouseButtonPress) {
        if (event->button() == Qt::LeftButton) {
            mousePressed = true;
            mousePoint = event->globalPos() - this->pos();
            return true;
        }
    } else if (event->type() == QEvent::MouseButtonRelease) {
        mousePressed = false;
        return true;
    } else if (event->type() == QEvent::MouseMove) {
        if (!max && mousePressed && (event->buttons() && Qt::LeftButton)) {
            this->move(event->globalPos() - mousePoint);
            return true;
        }
    } else if (event->type() == QEvent::MouseButtonDblClick) {
        //以下写法可以将双击识别限定在标题栏
        // if (this->btnMenu_Max->isVisible() && obj == this->widgetTitle) {
        if (this->btnMenu_Max->isVisible()) {
            this->on_btnMenu_Max_clicked();
            return true;
        }
    }

    return QWidget::eventFilter(obj, evt);
}

QLabel *TitleBar::getLabIco() const { return this->labIco; }

QLabel *TitleBar::getLabTitle() const { return this->labTitle; }

QToolButton *TitleBar::getBtnMenu() const { return this->btnMenu; }

QPushButton *TitleBar::getBtnMenuMin() const { return this->btnMenu_Min; }

QPushButton *TitleBar::getBtnMenuMax() const { return this->btnMenu_Max; }

QPushButton *TitleBar::getBtnMenuMClose() const { return this->btnMenu_Close; }

QString TitleBar::getTitle() const { return this->title; }

Qt::Alignment TitleBar::getAlignment() const { return this->alignment; }

QSize TitleBar::sizeHint() const { return QSize(600, 450); }

QSize TitleBar::minimumSizeHint() const { return QSize(200, 150); }

void TitleBar::initControl() {
    this->setObjectName(QString::fromUtf8("Widget"));
    this->resize(900, 750);
    verticalLayout1 = new QVBoxLayout(this);
    verticalLayout1->setSpacing(0);
    verticalLayout1->setContentsMargins(11, 11, 11, 11);
    verticalLayout1->setObjectName(QString::fromUtf8("verticalLayout1"));
    verticalLayout1->setContentsMargins(1, 1, 1, 1);
    widgetMain = new QWidget(this);
    widgetMain->setObjectName(QString::fromUtf8("widget_top"));
    widgetMain->setStyleSheet(QString::fromUtf8(""));
    verticalLayout2 = new QVBoxLayout(widgetMain);
    verticalLayout2->setSpacing(0);
    verticalLayout2->setContentsMargins(11, 11, 11, 11);
    verticalLayout2->setObjectName(QString::fromUtf8("verticalLayout2"));
    verticalLayout2->setContentsMargins(0, 0, 0, 0);
    widgetTitle = new QWidget(widgetMain);
    widgetTitle->setObjectName(QString::fromUtf8("widget_title"));
    QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    sizePolicy.setHorizontalStretch(0);
    sizePolicy.setVerticalStretch(0);
    sizePolicy.setHeightForWidth(widgetTitle->sizePolicy().hasHeightForWidth());
    widgetTitle->setSizePolicy(sizePolicy);
    widgetTitle->setMinimumSize(QSize(0, 30));
    horizontalLayout4 = new QHBoxLayout(widgetTitle);
    horizontalLayout4->setSpacing(0);
    horizontalLayout4->setContentsMargins(11, 11, 11, 11);
    horizontalLayout4->setObjectName(QString::fromUtf8("horizontalLayout4"));
    horizontalLayout4->setContentsMargins(0, 0, 0, 0);
    labIco = new QLabel(widgetTitle);
    labIco->setObjectName(QString::fromUtf8("labIco"));
    QSizePolicy sizePolicy1(QSizePolicy::Minimum, QSizePolicy::Preferred);
    sizePolicy1.setHorizontalStretch(0);
    sizePolicy1.setVerticalStretch(0);
    sizePolicy1.setHeightForWidth(labIco->sizePolicy().hasHeightForWidth());
    labIco->setSizePolicy(sizePolicy1);
    labIco->setMinimumSize(QSize(30, 0));
    labIco->setAlignment(Qt::AlignCenter);

    horizontalLayout4->addWidget(labIco);

    labTitle = new QLabel(widgetTitle);
    labTitle->setObjectName(QString::fromUtf8("labTitle"));
    QSizePolicy sizePolicy2(QSizePolicy::Expanding, QSizePolicy::Preferred);
    sizePolicy2.setHorizontalStretch(0);
    sizePolicy2.setVerticalStretch(0);
    sizePolicy2.setHeightForWidth(labTitle->sizePolicy().hasHeightForWidth());
    labTitle->setSizePolicy(sizePolicy2);
    labTitle->setAlignment(Qt::AlignLeading | Qt::AlignLeft | Qt::AlignVCenter);

    horizontalLayout4->addWidget(labTitle);

    widgetMenu = new QWidget(widgetTitle);
    widgetMenu->setObjectName(QString::fromUtf8("widget_menu"));
    sizePolicy1.setHeightForWidth(widgetMenu->sizePolicy().hasHeightForWidth());
    widgetMenu->setSizePolicy(sizePolicy1);
    horizontalLayout = new QHBoxLayout(widgetMenu);
    horizontalLayout->setSpacing(0);
    horizontalLayout->setContentsMargins(5, 5, 5, 5);
    horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
    horizontalLayout->setContentsMargins(0, 0, 0, 0);
    btnMenu = new QToolButton(widgetMenu);
    btnMenu->setObjectName(QString::fromUtf8("btnMenu"));
    QSizePolicy sizePolicy3(QSizePolicy::Fixed, QSizePolicy::Expanding);
    sizePolicy3.setHorizontalStretch(0);
    sizePolicy3.setVerticalStretch(0);
    sizePolicy3.setHeightForWidth(btnMenu->sizePolicy().hasHeightForWidth());
    btnMenu->setSizePolicy(sizePolicy3);
    btnMenu->setMinimumSize(QSize(30, 0));
    btnMenu->setMaximumSize(QSize(30, 16777215));
    btnMenu->setFocusPolicy(Qt::NoFocus);
    btnMenu->setPopupMode(QToolButton::InstantPopup);

    horizontalLayout->addWidget(btnMenu);

    btnMenu_Min = new QPushButton(widgetMenu);
    btnMenu_Min->setObjectName(QString::fromUtf8("btnMenu_Min"));
    QSizePolicy sizePolicy4(QSizePolicy::Minimum, QSizePolicy::Expanding);
    sizePolicy4.setHorizontalStretch(0);
    sizePolicy4.setVerticalStretch(0);
    sizePolicy4.setHeightForWidth(btnMenu_Min->sizePolicy().hasHeightForWidth());
    btnMenu_Min->setSizePolicy(sizePolicy4);
    btnMenu_Min->setMinimumSize(QSize(30, 0));
    btnMenu_Min->setMaximumSize(QSize(30, 16777215));
    btnMenu_Min->setCursor(QCursor(Qt::ArrowCursor));
    btnMenu_Min->setFocusPolicy(Qt::NoFocus);

    horizontalLayout->addWidget(btnMenu_Min);

    btnMenu_Max = new QPushButton(widgetMenu);
    btnMenu_Max->setObjectName(QString::fromUtf8("btnMenu_Max"));
    sizePolicy3.setHeightForWidth(btnMenu_Max->sizePolicy().hasHeightForWidth());
    btnMenu_Max->setSizePolicy(sizePolicy3);
    btnMenu_Max->setMinimumSize(QSize(30, 0));
    btnMenu_Max->setMaximumSize(QSize(30, 16777215));
    btnMenu_Max->setCursor(QCursor(Qt::ArrowCursor));
    btnMenu_Max->setFocusPolicy(Qt::NoFocus);

    horizontalLayout->addWidget(btnMenu_Max);

    btnMenu_Close = new QPushButton(widgetMenu);
    btnMenu_Close->setObjectName(QString::fromUtf8("btnMenu_Close"));
    sizePolicy3.setHeightForWidth(btnMenu_Close->sizePolicy().hasHeightForWidth());
    btnMenu_Close->setSizePolicy(sizePolicy3);
    btnMenu_Close->setMinimumSize(QSize(30, 0));
    btnMenu_Close->setMaximumSize(QSize(30, 16777215));
    btnMenu_Close->setCursor(QCursor(Qt::ArrowCursor));
    btnMenu_Close->setFocusPolicy(Qt::NoFocus);

    horizontalLayout->addWidget(btnMenu_Close);
    horizontalLayout4->addWidget(widgetMenu);
    verticalLayout2->addWidget(widgetTitle);

    widget = new QWidget(widgetMain);
    widget->setObjectName(QString::fromUtf8("widget"));
    verticalLayout3 = new QVBoxLayout(widget);
    verticalLayout3->setSpacing(0);
    verticalLayout3->setContentsMargins(11, 11, 11, 11);
    verticalLayout3->setObjectName(QString::fromUtf8("verticalLayout3"));
    verticalLayout3->setContentsMargins(0, 0, 0, 0);

    verticalLayout2->addWidget(widget);
    verticalLayout1->addWidget(widgetMain);
#if 1  // use FramelessHelper on windows
    auto helper = new FramelessHelper(this);
    helper->setDraggableMargins(3, 3, 3, 3);
    helper->setMaximizedMargins(3, 3, 3, 3);
    helper->setTitleBarHeight(30);

    helper->addExcludeItem(btnMenu_Max);
    helper->addExcludeItem(btnMenu_Min);
    helper->addExcludeItem(btnMenu_Close);
    helper->addExcludeItem(btnMenu);
    connect(btnMenu_Min, &QPushButton::clicked, helper, &FramelessHelper::triggerMinimizeButtonAction);
    connect(btnMenu_Max, &QPushButton::clicked, helper, &FramelessHelper::triggerMaximizeButtonAction);
    connect(btnMenu_Close, &QPushButton::clicked, helper, &FramelessHelper::triggerCloseButtonAction);
    connect(helper, &FramelessHelper::maximizedChanged, this, [=](bool max) {
        QChar IconMax = QChar(0xf2d2);
        QChar IconNormal = QChar(0xf2d0);

        if (!max) {
            //            this->setGeometry(location);
            this->setIcon(TitleBar::BtnMenu_Normal, IconNormal);
        } else {
            //            location = this->geometry();
            //            this->setGeometry(qApp->desktop()->availableGeometry());
            this->setIcon(TitleBar::BtnMenu_Max, IconMax);
        }
    });
#else
    //绑定事件过滤器监听鼠标移动
    this->installEventFilter(this);
    this->widgetTitle->installEventFilter(this);
    connect(this->btnMenu_Min, SIGNAL(clicked(bool)), this, SLOT(on_btnMenu_Min_clicked()));
    connect(this->btnMenu_Max, SIGNAL(clicked(bool)), this, SLOT(on_btnMenu_Max_clicked()));
    connect(this->btnMenu_Close, SIGNAL(clicked(bool)), this, SLOT(on_btnMenu_Close_clicked()));
#endif
}

void TitleBar::initForm() {
    //设置图形字体
    QChar IconMain = QChar(0xf1b2);
    QChar IconMin = QChar(0xf068);
    QChar IconNormal = QChar(0xf2d0);
    QChar IconClose = QChar(0xf00d);
    setIcon(TitleBar::Lab_Ico, IconMain);
    setIcon(TitleBar::BtnMenu, QChar(0xf00b));
    setIcon(TitleBar::BtnMenu_Min, IconMin);
    setIcon(TitleBar::BtnMenu_Normal, IconNormal);
    setIcon(TitleBar::BtnMenu_Close, IconClose);

    this->max = false;
    this->location = this->geometry();
    this->setProperty("form", true);
    this->widgetTitle->setProperty("form", "title");
    this->setWindowFlags((Qt::FramelessWindowHint | Qt::WindowSystemMenuHint | Qt::WindowMinMaxButtonsHint));

    //设置标题及对齐方式
    title = "QUI Demo";
    alignment = Qt::AlignLeft | Qt::AlignVCenter;
    minHide = false;
    mainWidget = 0;

    setVisible(TitleBar::BtnMenu, false);

    //创建语言切换菜单
    QMenu *langue_menu = new QMenu(tr("语言"));
    langue_menu->addAction("简体中文", this, SLOT(changeLangue()));
    langue_menu->actions().constLast()->setObjectName("zh_CN");
    langue_menu->addAction("繁體中文", this, SLOT(changeLangue()));
    langue_menu->actions().constLast()->setObjectName("zh_TW");

    QActionGroup* langueGroup = new QActionGroup(this);
    QString locale = myHelper::GetAppValue("locale", "zh_TW").toString();

    foreach (QAction* act, langue_menu->actions()) {
        langueGroup->addAction(act);
        act->setCheckable(true);
        if (locale == act->objectName()) act->setChecked(true);
    }

    //创建主题切换菜单
    QMenu *theme_menu = new QMenu(tr("Theme"));
    QActionGroup *themeGroup = new QActionGroup(this);
    //添加换肤菜单
    QStringList name;
    name << tr("银色")
         << tr("蓝色")
         << tr("浅蓝色")
         << tr("深蓝色")
         << tr("灰色")
         << tr("浅灰色")
         << tr("深灰色")
         << tr("黑色")
         << tr("浅黑色")
         << tr("深黑色")
         << tr("PS黑色")
         << tr("黑色扁平")
         << tr("白色扁平");

    foreach (QString str, name) {
        QAction *action = new QAction(str, this);
        action->setCheckable(true);
        if (str == tr("银色")) action->setChecked(true);
        themeGroup->addAction(action);
        theme_menu->addAction(action);
        connect(action, SIGNAL(triggered(bool)), this, SLOT(changeStyle()));
    }
    //    connect(themeGroup, SIGNAL(triggered(bool)), this, SLOT(changeStyle()));

    //创建主菜单,将主题和语言菜单当二级菜单加入主菜单
    QMenu *menu = new QMenu;
    menu->addMenu(langue_menu);
    menu->addMenu(theme_menu);
    /* Show about Qt. */
    QMenu *help_menu = new QMenu(tr("Help"));
    help_menu->addAction(tr("软件手册"), this, [this]() {
        auto *w = new notes(this);

        QString locale = myHelper::GetAppValue("locale", "zh_TW").toString();
        w->SetNoteLanguage(locale);

        w->exec();
    });
    help_menu->addAction(tr("关于Qt"), this, [this]() { QMessageBox::aboutQt(this); });
    menu->addMenu(help_menu);
    this->btnMenu->setMenu(menu);  //将主菜单设置到菜单按钮
}
void TitleBar::setStyle(TitleBar::Style style) {
    QString qssFile = ":/qss/blue.css";

    if (style == TitleBar::Style_Silvery) {
        qssFile = ":/qss/silvery.css";
    } else if (style == TitleBar::Style_Blue) {
        qssFile = ":/qss/blue.css";
    } else if (style == TitleBar::Style_LightBlue) {
        qssFile = ":/qss/lightblue.css";
    } else if (style == TitleBar::Style_DarkBlue) {
        qssFile = ":/qss/darkblue.css";
    } else if (style == TitleBar::Style_Gray) {
        qssFile = ":/qss/gray.css";
    } else if (style == TitleBar::Style_LightGray) {
        qssFile = ":/qss/lightgray.css";
    } else if (style == TitleBar::Style_DarkGray) {
        qssFile = ":/qss/darkgray.css";
    } else if (style == TitleBar::Style_Black) {
        qssFile = ":/qss/black.css";
    } else if (style == TitleBar::Style_LightBlack) {
        qssFile = ":/qss/lightblack.css";
    } else if (style == TitleBar::Style_DarkBlack) {
        qssFile = ":/qss/darkblack.css";
    } else if (style == TitleBar::Style_PSBlack) {
        qssFile = ":/qss/psblack.css";
    } else if (style == TitleBar::Style_FlatBlack) {
        qssFile = ":/qss/flatblack.css";
    } else if (style == TitleBar::Style_FlatWhite) {
        qssFile = ":/qss/flatwhite.css";
    }

    QFile file(qssFile);

    if (file.open(QFile::ReadOnly)) {
        QString qss = QLatin1String(file.readAll());
        QString paletteColor = qss.mid(20, 7);
        qApp->setPalette(QPalette(QColor(paletteColor)));
        qApp->setStyleSheet(qss);
        file.close();
    }
}

void TitleBar::changeStyle() {
    QAction *act = (QAction *)sender();
    QString name = act->text();
    QString qssFile = ":/qss/blue.css";

    if (name == tr("银色")) {
        qssFile = ":/qss/silvery.css";
        setStyle(TitleBar::Style_Silvery);
    } else if (name == tr("蓝色")) {
        qssFile = ":/qss/blue.css";
        setStyle(TitleBar::Style_Blue);
    } else if (name == tr("浅蓝色")) {
        qssFile = ":/qss/lightblue.css";
        setStyle(TitleBar::Style_LightBlue);
    } else if (name == tr("深蓝色")) {
        qssFile = ":/qss/darkblue.css";
        setStyle(TitleBar::Style_DarkBlue);
    } else if (name == tr("灰色")) {
        qssFile = ":/qss/gray.css";
        setStyle(TitleBar::Style_Gray);
    } else if (name == tr("浅灰色")) {
        qssFile = ":/qss/lightgray.css";
        setStyle(TitleBar::Style_LightGray);
    } else if (name == tr("深灰色")) {
        qssFile = ":/qss/darkgray.css";
        setStyle(TitleBar::Style_DarkGray);
    } else if (name == tr("黑色")) {
        qssFile = ":/qss/black.css";
        setStyle(TitleBar::Style_Black);
    } else if (name == tr("浅黑色")) {
        qssFile = ":/qss/lightblack.css";
        setStyle(TitleBar::Style_LightBlack);
    } else if (name == tr("深黑色")) {
        qssFile = ":/qss/darkblack.css";
        setStyle(TitleBar::Style_DarkBlack);
    } else if (name == tr("PS黑色")) {
        qssFile = ":/qss/psblack.css";
        setStyle(TitleBar::Style_PSBlack);
    } else if (name == tr("黑色扁平")) {
        qssFile = ":/qss/flatblack.css";
        setStyle(TitleBar::Style_FlatBlack);
    } else if (name == tr("白色扁平")) {
        qssFile = ":/qss/flatwhite.css";
        setStyle(TitleBar::Style_FlatWhite);
    }

    emit changeStyle(qssFile);
}

void TitleBar::changeLangue()
{
    QAction* act = qobject_cast<QAction*>(sender());
    if (act->objectName() == "zh_CN" || act->objectName() == "zh_TW") {
        qDebug() << act->objectName();
        myHelper::SetAppValue("Locale", act->objectName());
        myHelper::SetTranslation(act->objectName());
        myHelper::ShowMessageBoxInfo(tr("restart software to take effect!"));
    }
}
void TitleBar::setIcon(TitleBar::Widget widget, QChar str, quint32 size) {
    if (widget == TitleBar::Lab_Ico) {
        setIconMain(str, size);
    } else if (widget == TitleBar::BtnMenu) {
        IconHelper::Instance()->setIcon(this->btnMenu, str, size);
    } else if (widget == TitleBar::BtnMenu_Min) {
        IconHelper::Instance()->setIcon(this->btnMenu_Min, str, size);
    } else if (widget == TitleBar::BtnMenu_Max) {
        IconHelper::Instance()->setIcon(this->btnMenu_Max, str, size);
    } else if (widget == TitleBar::BtnMenu_Normal) {
        IconHelper::Instance()->setIcon(this->btnMenu_Max, str, size);
    } else if (widget == TitleBar::BtnMenu_Close) {
        IconHelper::Instance()->setIcon(this->btnMenu_Close, str, size);
    }
}
void TitleBar::setIconMain(QChar str, quint32 size) { IconHelper::Instance()->setIcon(this->labIco, str, size); }

void TitleBar::setPixmap(TitleBar::Widget widget, const QString &file, const QSize &size) {
    QPixmap pix = QPixmap(file);
    //按照宽高比自动缩放
    pix = pix.scaled(size, Qt::KeepAspectRatio);

    if (widget == TitleBar::Lab_Ico) {
        this->labIco->setPixmap(pix);
    } else if (widget == TitleBar::BtnMenu) {
        this->btnMenu->setIcon(QIcon(file));
    } else if (widget == TitleBar::BtnMenu_Min) {
        this->btnMenu_Min->setIcon(QIcon(file));
    } else if (widget == TitleBar::BtnMenu_Max) {
        this->btnMenu_Max->setIcon(QIcon(file));
    } else if (widget == TitleBar::BtnMenu_Close) {
        this->btnMenu_Close->setIcon(QIcon(file));
    }
}

void TitleBar::setVisible(TitleBar::Widget widget, bool visible) {
    if (widget == TitleBar::Lab_Ico) {
        this->labIco->setVisible(visible);
    } else if (widget == TitleBar::BtnMenu) {
        this->btnMenu->setVisible(visible);
    } else if (widget == TitleBar::BtnMenu_Min) {
        this->btnMenu_Min->setVisible(visible);
    } else if (widget == TitleBar::BtnMenu_Max) {
        this->btnMenu_Max->setVisible(visible);
    } else if (widget == TitleBar::BtnMenu_Close) {
        this->btnMenu_Close->setVisible(visible);
    }
}

void TitleBar::setOnlyCloseBtn() {
    this->btnMenu->setVisible(false);
    this->btnMenu_Min->setVisible(false);
    this->btnMenu_Max->setVisible(false);
}

void TitleBar::setTitleHeight(int height) { this->widgetTitle->setFixedHeight(height); }

void TitleBar::setBtnWidth(int width) {
    this->labIco->setFixedWidth(width);
    this->btnMenu->setFixedWidth(width);
    this->btnMenu_Min->setFixedWidth(width);
    this->btnMenu_Max->setFixedWidth(width);
    this->btnMenu_Close->setFixedWidth(width);
}

void TitleBar::setTitle(const QString &title) {
    if (this->title != title) {
        this->title = title;
        this->labTitle->setText(title);
        this->setWindowTitle(this->labTitle->text());
    }
}

void TitleBar::setAlignment(Qt::Alignment alignment) {
    if (this->alignment != alignment) {
        this->alignment = alignment;
        this->labTitle->setAlignment(alignment);
    }
}

void TitleBar::setMinHide(bool minHide) {
    if (this->minHide != minHide) {
        this->minHide = minHide;
    }
}

void TitleBar::setMainWidget(QWidget *mainWidget) {
    //一个QUI窗体对象只能设置一个主窗体
    if (this->mainWidget == 0) {
        //将子窗体添加到布局
        this->widget->layout()->addWidget(mainWidget);
        //自动设置大小
        resize(mainWidget->width(), mainWidget->height() + this->widgetTitle->height());

        this->mainWidget = mainWidget;
    }
}

void TitleBar::on_btnMenu_Min_clicked() {
    if (minHide) {
        hide();
    } else {
        showMinimized();
    }
}

void TitleBar::on_btnMenu_Max_clicked() {
    QChar IconMax = QChar(0xf2d2);
    QChar IconNormal = QChar(0xf2d0);

    if (max) {
        this->setGeometry(location);
        setIcon(TitleBar::BtnMenu_Normal, IconNormal);
    } else {
        location = this->geometry();
        this->setGeometry(qApp->desktop()->availableGeometry());
        setIcon(TitleBar::BtnMenu_Max, IconMax);
    }

    max = !max;
}

void TitleBar::on_btnMenu_Close_clicked() {
    emit closing();
    exit(0);
}
