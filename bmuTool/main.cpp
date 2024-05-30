#include <QApplication>
#include <QFile>
#include <QMainWindow>
#include <QTextCodec>
#include "CuteLogger/logmanager.h"
#include "appinit.h"
#include "form/frmmain.h"
#include "form/titlebar.h"
#include "version.h"
int main(int argc, char* argv[]) {
#if (QT_VERSION >= QT_VERSION_CHECK(5, 15, 0))
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QGuiApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#elif (QT_VERSION >= QT_VERSION_CHECK(5, 9, 0))
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication::setAttribute(Qt::AA_DontShowIconsInMenus);  // Icons are *no longer shown* in menus
    QApplication a(argc, argv);

#if (QT_VERSION <= QT_VERSION_CHECK(5, 0, 0))
#if _MSC_VER
    QTextCodec* codec = QTextCodec::codecForName("gbk");
#else
    QTextCodec* codec = QTextCodec::codecForName("utf-8");
#endif
    QTextCodec::setCodecForLocale(codec);
    QTextCodec::setCodecForCStrings(codec);
    QTextCodec::setCodecForTr(codec);
#else
    QTextCodec* codec = QTextCodec::codecForName("utf-8");
    QTextCodec::setCodecForLocale(codec);
#endif
    //加载样式表
    a.setFont(QFont("Microsoft Yahei", 9));
    AppInit::Instance()->start();
    TitleBar titleBar;
    QUICreator* creator = new QUICreator;

    //设置主窗体
    titleBar.setMainWidget(creator);

    //设置标题

    titleBar.setTitle(QObject::tr("BMU 上位机 版本:%1").arg(VER_PRODUCTVERSION_STR));

    //设置标题文本居中
    titleBar.setAlignment(Qt::AlignCenter);

    //设置窗体可拖动大小
    titleBar.setSizeGripEnabled(true);

    //设置换肤下拉菜单可见
    titleBar.setVisible(TitleBar::BtnMenu, true);

    //设置标题栏高度
    // titleBar.setTitleHeight(50);

    //设置按钮宽度
    // titleBar.setBtnWidth(50);

    //设置左上角图标-图形字体
    // titleBar.setIconMain(QChar(0xf099), 11);

    //设置左上角图标-图片文件
    // titleBar.setPixmap(QUIWidget::Lab_Ico, ":/main.ico");
    //titleBar.setWindowFlag(Qt::WindowStaysOnTopHint, true);
    QProcess process(&titleBar);
    QString toolPath = QCoreApplication::applicationDirPath()+"/toolUpdate.exe";
            process.startDetached(toolPath);
    titleBar.show();
    //LogManager::instance()->debug_log_console_on();
    return a.exec();
}
