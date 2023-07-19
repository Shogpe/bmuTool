#include "main_ui.h"
#include <QTimer>
#include <QWidget>
#include "FramelessHelper.h"
#include "Toast.h"
#include "iconhelper.h"
#include "ui_main_ui.h"
#include "version.h"

#include "views/BmsRealtimeView/BmsRealtimeView.h"

MainUI::MainUI(QWidget* parent) : QWidget(parent, Qt::FramelessWindowHint), ui(new Ui::MainUI) {
    ui->setupUi(this);

    ui->widget_bottom->hide();
    verLabel = ui->verText;
    statusLabel = ui->statusLabel;

#if 1  // use FramelessHelper on windows
    auto helper = new FramelessHelper(this);
    helper->setDraggableMargins(3, 3, 3, 3);
    helper->setMaximizedMargins(3, 3, 3, 3);
    helper->setTitleBarHeight(32);

    helper->addExcludeItem(ui->btnMenu_Max);
    helper->addExcludeItem(ui->btnMenu_Min);
    helper->addExcludeItem(ui->btnMenu_Close);
    helper->addExcludeItem(ui->btnMenu);
    connect(ui->btnMenu_Min, &QPushButton::clicked, helper, &FramelessHelper::triggerMinimizeButtonAction);
    connect(ui->btnMenu_Max, &QPushButton::clicked, helper, &FramelessHelper::triggerMaximizeButtonAction);
    connect(ui->btnMenu_Close, &QPushButton::clicked, helper, &FramelessHelper::triggerCloseButtonAction);
#else
#endif
    this->initForm();
    this->initLeftMain();
    this->initLeftConfig();
    load_config();
    BmsRealtimeView* w = new BmsRealtimeView(this);
    viewDev = (QWidget*)w;
    connect(w, &BmsRealtimeView::requestStatus, this, [&](int status) {

    });
    ui->MainPage->layout()->addWidget(viewDev);
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(timerUpDate()));
    timer->start(500);
}

MainUI::~MainUI() {
    QByteArray ba = this->saveGeometry();
    settings->setValue("global/layout", ba);
    settings->sync();
    settings->deleteLater();
    if (viewDev) delete viewDev;
    delete settings;
    delete ui;
}

bool MainUI::load_config() {
    settings = new QSettings("config.ini", QSettings::IniFormat);
    QByteArray ba = settings->value("global/layout").toByteArray();
    this->restoreGeometry(ba);

    return true;
}
void MainUI::SetUser(QString u) {
    this->user = u;
    ui->labUser->setText(u);
}

void MainUI::initForm() {
    this->setProperty("form", true);
    //    this->setWindowFlags(Qt::FramelessWindowHint | Qt::WindowSystemMenuHint
    //    |
    //                         Qt::WindowMinMaxButtonsHint|Qt::CustomizeWindowHint|Qt::WindowCloseButtonHint);
    this->setWindowFlags(Qt::FramelessWindowHint | Qt::WindowSystemMenuHint | Qt::WindowMinMaxButtonsHint);

    IconHelper::Instance()->setIcon(ui->labIco, QChar(0xf073), 40);
    // 使用logo图片
    //  QPixmap pixmap(":/image/logo.png");
    //  ui->labIco->setPixmap(pixmap);
    //  ui->labIco->setMask(pixmap.mask());
    IconHelper::Instance()->setIcon(ui->btnMenu, QChar(0xf00b), 16);
    IconHelper::Instance()->setIcon(ui->btnMenu_Min, QChar(0xf068));
    IconHelper::Instance()->setIcon(ui->btnMenu_Max, QChar(0xf067));
    IconHelper::Instance()->setIcon(ui->btnMenu_Close, QChar(0xf00d));

    ui->widget_title->setProperty("form", "title");
    ui->widget_top->setProperty("nav", "top");
    ui->labTitle->setText("家储监控上位机");
    ui->labTitle->setFont(QFont("Microsoft Yahei", 20));
    this->setWindowTitle(ui->labTitle->text());
    ui->labVersion->setText(QString(VER_INTERNALNAME_STR) + " " + VER_PRODUCTVERSION_STR);

    QSize icoSize(32, 32);
    int icoWidth = 85;

    //设置顶部导航按钮
    QList<QToolButton*> tbtns = ui->widget_top->findChildren<QToolButton*>();
    foreach (QToolButton* btn, tbtns) {
        btn->setIconSize(icoSize);
        btn->setMinimumWidth(icoWidth);
        btn->setCheckable(true);
        connect(btn, SIGNAL(clicked()), this, SLOT(buttonClick()));
        btn->hide();
    }
    //
    ui->btnMain->click();
    //创建语言切换菜单
    langue_menu = new QMenu(tr("Langue"));
    langue_menu->addAction("Chinese", this, &MainUI::menuClick);
    langue_menu->addAction("English", this, &MainUI::menuClick);

    //创建主题切换菜单
    theme_menu = new QMenu(tr("Theme"));
    setBlue = new QAction(tr("lightblue"), this);
    setBlue->setCheckable(true);
    setBlack = new QAction(tr("psblack"), this);
    setBlack->setCheckable(true);
    setWhite = new QAction(tr("flatwhite"), this);
    setWhite->setCheckable(true);
    setWhite->setChecked(true);

    theme_menu->addAction(setBlue);
    theme_menu->addAction(setBlack);
    theme_menu->addAction(setWhite);
    themeGroup = new QActionGroup(this);
    themeGroup->addAction(setBlue);
    themeGroup->addAction(setBlack);
    themeGroup->addAction(setWhite);
    connect(themeGroup, &QActionGroup::triggered, this, &MainUI::changeTheme);

    //创建主菜单,将主题和语言菜单当二级菜单加入主菜单
    title_menu = new QMenu;
    title_menu->addMenu(langue_menu);
    title_menu->addMenu(theme_menu);
    //    title_menu->addAction("start TFTP服务器", this, &MainUI::menuClick);
    /* Show about Qt. */
    QMenu* help_menu = new QMenu(tr("Help"));
    help_menu->addAction(tr("关于Qt"), this, &MainUI::menuClick);
    title_menu->addMenu(help_menu);
    ui->btnMenu->setMenu(title_menu);  //将主菜单设置到菜单按钮

    //关联换肤和切换语言功能
    ui->btnMenu->setPopupMode(QToolButton::InstantPopup);
}

void MainUI::buttonClick() {
    QToolButton* b = (QToolButton*)sender();
    QString name = b->text();

    QList<QToolButton*> tbtns = ui->widget_top->findChildren<QToolButton*>();
    foreach (QToolButton* btn, tbtns) {
        if (btn == b) {
            btn->setChecked(true);
        } else {
            btn->setChecked(false);
        }
    }

    if (name == "主界面") {
        ui->stackedWidget->setCurrentIndex(0);
    } else if (name == "系统设置") {
        ui->stackedWidget->setCurrentIndex(1);
    } else if (name == "事件查询") {
        ui->stackedWidget->setCurrentIndex(2);
    } else if (name == "使用帮助") {
        ui->stackedWidget->setCurrentIndex(3);
    } else if (name == "升级") {
    }
}

void MainUI::initLeftMain() {
    pixCharMain << 0xf030 << 0xf03e << 0xf247;
    int count = btnsMain.count();
    for (int i = 0; i < count; i++) {
        btnsMain.at(i)->setCheckable(true);
        btnsMain.at(i)->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        connect(btnsMain.at(i), SIGNAL(clicked(bool)), this, SLOT(leftMainClick()));
    }
}

void MainUI::initLeftConfig() {
    pixCharConfig << 0xf031 << 0xf036 << 0xf249 << 0xf055 << 0xf05a << 0xf249;
    btnsConfig << ui->tbtnConfig1 << ui->tbtnConfig2 << ui->tbtnConfig3 << ui->tbtnConfig4 << ui->tbtnConfig6
               << ui->tbtnConfig6;

    int count = btnsConfig.count();
    for (int i = 0; i < count; i++) {
        btnsConfig.at(i)->setCheckable(true);
        btnsConfig.at(i)->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        connect(btnsConfig.at(i), SIGNAL(clicked(bool)), this, SLOT(leftConfigClick()));
    }
    IconHelper::Instance()->setStyle(ui->widgetLeftConfig, btnsConfig, pixCharConfig, 10, 20, 15, "left", 5);
    ui->tbtnConfig1->click();
}

void MainUI::leftMainClick() {
    QToolButton* b = (QToolButton*)sender();
    QString name = b->text();

    int count = btnsMain.count();
    for (int i = 0; i < count; i++) {
        if (btnsMain.at(i) == b) {
            btnsMain.at(i)->setChecked(true);
            btnsMain.at(i)->setIcon(QIcon(IconHelper::Instance()->getPixmap(btnsMain.at(i), false)));
        } else {
            btnsMain.at(i)->setChecked(false);
            btnsMain.at(i)->setIcon(QIcon(IconHelper::Instance()->getPixmap(btnsMain.at(i), true)));
        }
    }
}

void MainUI::leftConfigClick() {
    QToolButton* b = (QToolButton*)sender();
    QString name = b->text();

    int count = btnsConfig.count();
    for (int i = 0; i < count; i++) {
        if (btnsConfig.at(i) == b) {
            btnsConfig.at(i)->setChecked(true);
            btnsConfig.at(i)->setIcon(QIcon(IconHelper::Instance()->getPixmap(btnsConfig.at(i), false)));
        } else {
            btnsConfig.at(i)->setChecked(false);
            btnsConfig.at(i)->setIcon(QIcon(IconHelper::Instance()->getPixmap(btnsConfig.at(i), true)));
        }
    }
    qDebug() << name;
    if (name == "其他设置") {
    }
}
void MainUI::menuClick()  //切换语言
{
    QAction* b = (QAction*)sender();
    qDebug() << b->objectName() << b->text();
    if (b->text() == "关于Qt") {
        QMessageBox::aboutQt(this);
    }
    //    if (b->text() == "start TFTP服务器") {
    //        if (tftpd->init("0.0.0.0", 69, "file")) {
    //            b->setText("stop TFTP服务器");
    //            Toast::showTip("启动TFTP服务器成功！");
    //        }
    //    } else if (b->text() == "stop TFTP服务器") {
    //        tftpd->stop();
    //        b->setText("start TFTP服务器");
    //        Toast::showTip("关闭TFTP服务器！");
    //    }
    //  if(setChinese->isChecked()){//判断选中了哪个语言
    //    translator->load(":/langue/zh_cn.qm");//加载翻译文件
    //    qApp->installTranslator(translator);//安装翻译文件
    //    //刷新界面,因为没有Ui文件，所以要手动实现刷新,使用Ui文件只需要调用ui->retranslateUi(this)即可
    //    retranslateUI();
    //  }else if(setEnglish->isChecked()){
    //    qApp->removeTranslator(translator);
    //    retranslateUI();
    //  }
}

void MainUI::changeTheme(QAction* act)  //切换主题
{
    qDebug() << act->objectName() << act->text();
    if (setBlue->isChecked()) {  //判断选中了哪个主题,然后应用相应主题
        myHelper::SetStyle("lightblue");
    } else if (setBlack->isChecked()) {
        myHelper::SetStyle("psblack");
    } else if (setWhite->isChecked()) {
        myHelper::SetStyle("flatwhite");
    }
}

void MainUI::timerUpDate() { ui->labTime->setText(QDateTime::currentDateTime().toString("hh:mm:ss")); }
