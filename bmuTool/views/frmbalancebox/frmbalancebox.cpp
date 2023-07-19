#include "frmbalancebox.h"
#include "iconhelper.h"
#include "myhelper.h"
#include "ui_frmbalancebox.h"
//判断值范围
#define CHECK(v, l, h, msg)                                                   \
    if (!(v > l && v <= h)) {                                                 \
        myHelper::ShowMessageBoxError(QString(msg) + "参数不合法！请检查。"); \
        return;                                                               \
    }

frmBalanceBox::frmBalanceBox(QWidget *parent) : QDialog(parent), ui(new Ui::frmBalanceBox) {
    ui->setupUi(this);
    this->initStyle();
    //    myHelper::moveFormToCenter(this);
}

frmBalanceBox::~frmBalanceBox() { delete ui; }
enum BALANCE_MODE {
    BALANCE_STOP = 0x0,
    BALANCE_FORCE = 0x55,
    BALANCE_MANUAL = 0x88,
    BALANCE_AUTO = 0xAA,
};
void frmBalanceBox::initStyle() {
    this->setWindowTitle("均衡控制");
    loadValue();
    //设置窗体标题栏隐藏
    //    this->setWindowFlags(Qt::FramelessWindowHint | Qt::WindowSystemMenuHint | Qt::WindowMinimizeButtonHint);
    this->setWindowFlags(Qt::WindowCloseButtonHint);
    //设置图形字体
    //    IconHelper::Instance()->setIcon(ui->lab_Ico, QChar(0xf015));
    //    IconHelper::Instance()->setIcon(ui->btnMenu_Close, QChar(0xf00d));
    //    //关联关闭按钮
    //    connect(ui->btnMenu_Close, SIGNAL(clicked()), this, SLOT(close()));
    //    connect(ui->btnManually, SIGNAL(clicked()), this, SLOT(close()));
    //    connect(ui->btnForce, SIGNAL(clicked()), this, SLOT(close()));
    ui->cbMode->addItem(tr("停止均衡"), BALANCE_STOP);
    ui->cbMode->addItem(tr("强制均衡"), BALANCE_FORCE);
    ui->cbMode->addItem(tr("自动均衡"), BALANCE_AUTO);
    ui->cbMode->addItem(tr("手动均衡"), BALANCE_MANUAL);
    ui->gManual->hide();
    ui->gForce->hide();
    ui->gAuto->hide();
    connect(ui->cbMode, &QComboBox::currentTextChanged, this, [=]() {
        curMode = ui->cbMode->currentData().toUInt();
        switch (curMode) {
            case BALANCE_FORCE:
                ui->gManual->hide();
                ui->gAuto->hide();
                ui->gForce->show();
                break;
            case BALANCE_MANUAL:
                ui->gManual->show();
                ui->gAuto->hide();
                ui->gForce->hide();
                break;
            case BALANCE_AUTO:
                ui->gAuto->show();
                ui->gManual->hide();
                ui->gForce->hide();
                break;
            default:
                ui->gAuto->hide();
                ui->gManual->hide();
                ui->gForce->hide();
                break;
        }
        this->adjustSize();
//        ui->horizontalLayout->setSizeConstraint(QLayout::SetFixedSize);
    });
}
void frmBalanceBox::saveValue() {
    QSettings *settings = new QSettings("config.ini", QSettings::IniFormat);
    settings->value("balance/BMUID", "1").toInt();
    settings->setValue("balance/BMUID1", ui->BmuID1->value());
    settings->setValue("balance/cellId", ui->CellID->value());
    settings->setValue("balance/chg", ui->cbDirection->currentIndex());
    settings->setValue("balance/Icell", ui->doubleI->value());
    settings->setValue("balance/delay", ui->time->value());

    settings->setValue("balance/BMUID2", ui->BMUID2->value());
    settings->setValue("balance/Ucell", ui->targetU->value());
    delete settings;
}
void frmBalanceBox::loadValue() {
    QSettings *settings = new QSettings("config.ini", QSettings::IniFormat);
    ui->BmuID1->setValue(settings->value("balance/BMUID1", "0").toInt());
    ui->CellID->setValue(settings->value("balance/cellId", "0").toInt());
    ui->cbDirection->setCurrentIndex(settings->value("balance/chg", "1").toInt());
    ui->doubleI->setValue(settings->value("balance/Icell", "2").toDouble());
    ui->time->setValue(settings->value("balance/delay", "10").toInt());

    ui->BMUID2->setValue(settings->value("balance/BMUID2", "0").toInt());
    ui->targetU->setValue(settings->value("balance/Ucell", "3.3").toDouble());

    delete settings;
}
void frmBalanceBox::on_btnManually_clicked() {
    uint16_t val[4] = {0};
    val[0] = 0x1200;
    CHECK(ui->BmuID1->value(), 0, 60, tr("BMU序号"));
    CHECK(ui->CellID->value(), 0, 16, tr("包序号"));
    val[1] = (0x88 << 8) | (((uint16_t)ui->BmuID1->value() - 1) & 0xFF);
    val[2] = ((((uint16_t)ui->CellID->value() - 1) & 0xFF) << 8) | (((uint16_t)(ui->cbDirection->currentIndex() + 1) & 0xFF));
    val[3] = (((uint16_t)(ui->doubleI->value()) & 0xFF) << 8) | (((uint16_t)ui->time->value() & 0xFF));
    Value.clear();
    Value.append(reinterpret_cast<char *>(&val), sizeof(val));
    this->saveValue();
    emit valueChange(Value);
}
bool frmBalanceBox::setMode(uint8_t mode) {
    ui->cbMode->blockSignals(true);
    curMode = mode;
    switch (curMode) {
        case BALANCE_FORCE:
            ui->cbMode->setCurrentIndex(1);
            ui->gForce->show();
            break;
        case BALANCE_AUTO:
            ui->cbMode->setCurrentIndex(2);
            ui->gAuto->show();
            break;
        case BALANCE_MANUAL:
            ui->cbMode->setCurrentIndex(3);
            ui->gManual->show();
            break;
        default:
            curMode = 0;
            ui->cbMode->setCurrentIndex(0);
            break;
    }
    ui->cbMode->blockSignals(false);
    return true;
}
void frmBalanceBox::on_btnForce_clicked() {
    uint16_t val[4] = {0};
    val[0] = 0x1200;
    CHECK(ui->BMUID2->value(), 0, 60, tr("BMU序号"));
    val[1] = (0x55 << 8) | (((uint16_t)ui->BMUID2->value() - 1) & 0xFF);
    val[2] = ui->targetU->value() * 10000;
    val[3] = 0;
    Value.clear();
    Value.append(reinterpret_cast<char *>(&val), sizeof(val));
    this->saveValue();
    emit valueChange(Value);
}

void frmBalanceBox::on_btnMode_clicked() {
    Value.clear();
    this->saveValue();
    emit valueChange(Value);
}
#define V_SAVE(WIDGET)   QSettings("config.ini", QSettings::IniFormat).setValue("balance/" + WIDGET->objectName(), WIDGET->value());
#define V_LOAD(WIDGET)   WIDGET->setValue(QSettings("config.ini", QSettings::IniFormat).Value("balance/" + WIDGET->objectName()));
#define CHK_SAVE(WIDGET) QSettings("config.ini", QSettings::IniFormat).setValue("balance/" + WIDGET->objectName(), WIDGET->isChecked());
#define CHK_LOAD(WIDGET) WIDGET->setChecked(QSettings("config.ini", QSettings::IniFormat).Value("balance/" + WIDGET->objectName()));
#define AUTO_CHK(i)                                                                                                                                           \
    CHK_SAVE(ui->auto_##i);                                                                                                                                   \
    if (ui->auto_##i->isChecked()) {                                                                                                                          \
        uint16_t val[4] = {0};                                                                                                                                \
        val[0] = 0x1200;                                                                                                                                      \
        CHECK(ui->chgUID_##i->value(), -1, 60, tr("BMU序号"));                                                                                                \
        CHECK(ui->chgCID_##i->value(), 0, 16, tr("BMU序号"));                                                                                                 \
        CHECK(ui->dischgUID_##i->value(), -1, 60, tr("BMU序号"));                                                                                             \
        CHECK(ui->dischgCID_##i->value(), 0, 16, tr("BMU序号"));                                                                                              \
        uint16_t uid_chg = ui->chgUID_##i->value();                                                                                                           \
        uint16_t uid_dischg = ui->dischgUID_##i->value();                                                                                                     \
        val[1] = (BALANCE_AUTO << 8) | ((uid_chg - 1) & 0xFF);                                                                                                \
        val[2] =                                                                                                                                              \
            (((uid_dischg - 1) & 0xFF) << 8) | ((((uint16_t)ui->chgCID_##i->value() - 1) & 0xF) << 4) | ((((uint16_t)ui->dischgCID_##i->value() - 1) & 0xF)); \
        val[3] = (((uint16_t)(ui->setI_##i->value()) & 0xFF) << 8) | (((uint16_t)ui->setTime_##i->value() & 0xFF));                                           \
        Value.clear();                                                                                                                                        \
        Value.append(reinterpret_cast<char *>(&val), sizeof(val));                                                                                            \
        V_SAVE(ui->chgUID_##i);                                                                                                                               \
        V_SAVE(ui->chgCID_##i);                                                                                                                               \
        V_SAVE(ui->dischgUID_##i);                                                                                                                            \
        V_SAVE(ui->dischgCID_##i);                                                                                                                            \
        V_SAVE(ui->setI_##i);                                                                                                                                 \
        V_SAVE(ui->setTime_##i);                                                                                                                              \
        emit valueChange(Value);                                                                                                                              \
    }
void frmBalanceBox::on_btnAuto_clicked() {
    AUTO_CHK(1);
    AUTO_CHK(2);
    AUTO_CHK(3);
    AUTO_CHK(4);
    AUTO_CHK(5);
}
