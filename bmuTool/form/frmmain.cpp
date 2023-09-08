#include "frmmain.h"

#include "myhelper.h"
#include "titlebar.h"
#include "ui_frmmain.h"
#include "views/bmudebug.h"
#include <views/mainform.h>

QUICreator::QUICreator(QWidget* parent) : QMainWindow(parent), ui(new Ui::QUICreator) {
    ui->setupUi(this);
    this->initForm();
}

QUICreator::~QUICreator() { delete ui; }

void QUICreator::initForm() {
    //引入图形字体
    int fontId = QFontDatabase::addApplicationFont(":/image/fontawesome-webfont.ttf");
    QString fontName = QFontDatabase::applicationFontFamilies(fontId).at(0);
    iconFont = QFont(fontName);
    //bmuDebug *w = new bmuDebug();
    MainForm *w = new MainForm();
    this->centralWidget()->deleteLater();
    this->setCentralWidget(w);
    this->centralWidget()->adjustSize();
    // 标题菜单栏
    connect(ui->menuBar, &QMenuBar::triggered, this, [=](QAction* action) {
        qDebug() << action->objectName();
        w->deal_msg(action->objectName());
    });

}

