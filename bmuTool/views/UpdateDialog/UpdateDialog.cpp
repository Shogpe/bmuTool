#include "UpdateDialog.h"
#include <QDebug>
#include <QFileDialog>
#include <QMenu>
#include <QMessageBox>
#include "crc32.h"
#include "myhelper.h"
#include "ui_UpdateDialog.h"

#define UP_ACTIVE_APP  0 // 升级主动均衡板卡APP
#define UP_WATER_APP   1 // 升级液冷并充板卡APP
#define UP_ACTIVE_BOOT 2 // 升级主动均衡板卡BOOT
#define UP_WATER_BOOT  3 // 升级液冷并从板卡BOOT

#define red_Style   "min-width: 16px; min-height: 16px;max-width:16px; max-height: 16px;border-radius: 8px;  border:none;background:red"
#define green_Style "min-width: 16px; min-height: 16px;max-width:16px; max-height: 16px;border-radius: 8px;  border:none;background:green"

static uint32_t gen_id(uint32_t proto_no = 0x60, uint8_t saddr = 0xF0, uint8_t daddr = 0, uint8_t err_type = 0x0, bool cnt = 0x0, bool ptp = 0x1) {
    daddr = ptp == 0 ? 0xFF : daddr;
    return (((proto_no & 0xFF) << 21) | ((err_type & 0x07) << 18) | ((ptp & 0x01) << 17) | ((cnt & 0x01) << 16) | ((saddr & 0xFF) << 8) | (daddr & 0xFF));
}
UpdateDialog::UpdateDialog(QWidget *parent) : QDialog(parent), ui(new Ui::UpdateDialog) {
    transmitButtonStatus = false;
    state = 0;
    ui->setupUi(this);

    ui->cb_UpTypte->addItem(tr("主动均衡 APP"),0);
    ui->cb_UpTypte->addItem(tr("液冷PLUS、并充、液冷 APP"),1);
    ui->cb_UpTypte->addItem(tr("主动均衡 Boot"),2);
    ui->cb_UpTypte->addItem(tr("液冷PLUS、并充、液冷 Boot"),3);
    ui->cb_UpTypte->setCurrentIndex(0);
    m_bmu_type = ui->cb_UpTypte->currentData().toInt();


    QWidget::setAttribute(Qt::WA_DeleteOnClose);
    // remove question mark from the title bar
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    timer = new QTimer();
    timer->setInterval(200);
    connect(timer, &QTimer::timeout, this, &UpdateDialog::timerUpdate);
    connect(ui->isBoadcast,&QCheckBox::stateChanged,this,&UpdateDialog::isBoadcastChanged);

    speedCalTimer = new QTimer();
    speedCalTimer->setInterval(1000);
    connect(speedCalTimer, &QTimer::timeout, this, &UpdateDialog::calSpeed);
    speedCalTimer->start();

    if(ui->isBoadcast->checkState() == Qt::Checked){
        ui->label_DstAddr->hide();
        ui->le_DstAddr->hide();
    }else{
        ui->label_DstAddr->show();
        ui->le_DstAddr->show();
        ui->le_DstAddr->setText("0");
    }
}
UpdateDialog::~UpdateDialog() {
    delete ui;
    delete timer;
}

void UpdateDialog::ShowWriteStatusError(bool err)
{
    if(err)
    {
        ui->com->setStyleSheet(red_Style);
        comErrorFlag = true;
    }
    else
    {
        if(comErrorFlag)
        {
            ui->com->setStyleSheet(red_Style);
            comErrorFlag = false;
        }
    }
}
//

void UpdateDialog::on_transmitBrowse_clicked() {
    ui->transmitPath->setText(QFileDialog::getOpenFileName(this, u8"打开文件", "", u8"任意文件 (*.*)"));
    if (ui->transmitPath->text().isEmpty()) return;
    if (ui->transmitPath->text().isEmpty() != true && (loadfile(ui->transmitPath->text()) > 0)) {
        ui->transmitButton->setEnabled(true);
    } else {
        ui->transmitButton->setDisabled(true);
        myHelper::ShowMessageBoxError("文件加载失败！");
    }
}
int UpdateDialog::loadfile(QString fileName) {
    //检查文件合法
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << qPrintable(file.errorString());
        return -1;
    }
    //读取文件至缓存
    m_filedata = file.readAll();
    int origin_filelen = m_filedata.size();
    if (origin_filelen < 1024 || origin_filelen > (1 * 1024 * 1024)) {
        qDebug() << "file length error!";
        return -2;
    }
    m_filelen = origin_filelen - 8;
    m_version = *(uint32_t *)m_filedata.mid(m_filelen, 4).data();
    m_crc32 = *(uint32_t *)m_filedata.mid(m_filelen + 4, 4).data();
    uint32_t crc32_calc = crc32_buf(0, m_filedata.mid(0, m_filelen + 4).data(), m_filelen + 4);
    if (crc32_calc != m_crc32) {
        qDebug() << "file checksum error!";
        return -3;
    }
    m_crc32_send = CRC32Stm32((uint32_t *)m_filedata.mid(0, m_filelen).data(), m_filelen / 4);
    ui->info->setText(tr("文件版本：%1, 长度 %2 字节(%3)").arg(myHelper::IntegerToHexString(m_version)).arg(m_filelen).arg(m_crc32_send, 8, 16));
    return 1;
}

void UpdateDialog::on_transmitButton_clicked() {
    if (transmitButtonStatus == false) {
        ui->transmitBrowse->setDisabled(true);
        ui->transmitButton->setText(u8"取消");
        ui->transmitProgress->setValue(0);
        transmitButtonStatus = true;
        state = M_BOOTLOADR;
        is_ptp = !ui->isBoadcast->isChecked();  // 取反
        loop_time = 1000;

        bool ok;
        m_bmu_id = ui->le_DstAddr->text().toInt(&ok);
        if(!ui->isBoadcast->isChecked())
        {
            if(ok){
                if(0<=m_bmu_id && m_bmu_id<=31){
                    timer->start(loop_time);
                }else{
                    myHelper::ShowMessageBoxError(tr("目标地址设置错误"),tr("目标地址范围为(0-31)"));
                }
            }else{
                myHelper::ShowMessageBoxError(tr("目标地址设置错误"),tr("目标地址范围为解析失败"));
            }
        }
        else
        {
            timer->start(loop_time);
        }

    } else {
        transmitButtonStatus = false;
        ui->transmitProgress->setValue(0);
        ui->transmitButton->setText(u8"开始");
        ui->transmitBrowse->setDisabled(false);
        state = M_EXIT;
    }
}

void UpdateDialog::transmitProgress(int progress) { ui->transmitProgress->setValue(progress); }
QByteArray u32ToByte(uint32_t i) {
    QByteArray result;
    result.resize(4);
    result[3] = (uchar)(0x000000ff & i);
    result[2] = (uchar)((0x0000ff00 & i) >> 8);
    result[1] = (uchar)((0x00ff0000 & i) >> 16);
    result[0] = (uchar)((0xff000000 & i) >> 24);
    return result;
}

QByteArray u32ToByteR(uint32_t i) {
    QByteArray result;
    result.resize(4);
    result[0] = (uchar)(0x000000ff & i);
    result[1] = (uchar)((0x0000ff00 & i) >> 8);
    result[2] = (uchar)((0x00ff0000 & i) >> 16);
    result[3] = (uchar)((0xff000000 & i) >> 24);
    return result;
}
void UpdateDialog::timerUpdate() {
    //    qDebug() << "timer..." << state;
    timer->stop();
    if (!transmitButtonStatus) state = M_EXIT;  //取消后退出升级
    // qDebug() << QTime::currentTime();
    QByteArray data;
    switch (state) {
        case M_BOOTLOADR:  //进入BOOT
            timecost.start();
            loop_time = 1000;
            state = M_TRIGER;
            m_fileoffset = 0;

            if (m_bmu_type == UP_ACTIVE_APP) {
                data = QByteArray::fromHex("2FDDAA55FFDD55AA");
                emit msg_send(gen_id(0x60, 0xF0, m_bmu_id, 0, 0, is_ptp), data);
            } else if (m_bmu_type == UP_WATER_APP){
                data = QByteArray::fromHex("A4AA55FFDD55AA00");
                emit msg_send(0x18D0F100 | (is_ptp ? m_bmu_id : 0xFF), data);
            }else if (m_bmu_type == UP_ACTIVE_BOOT){
                loop_time = 100;
            }else if (m_bmu_type == UP_WATER_BOOT){
                loop_time = 100;
            }else{
                state = M_EXIT;
            }

            break;
        case M_TRIGER:  //协议触发升级
            loop_time = 1000;
            state = M_INFO1;

            if(m_bmu_type == UP_ACTIVE_APP || m_bmu_type == UP_WATER_APP){
                data = QByteArray::fromHex("AA55AA5555AA55AA");
                emit msg_send(gen_id(0xDA, 0xF0, m_bmu_id, 0, 0, is_ptp), data);
            }else if(m_bmu_type == UP_ACTIVE_BOOT){
                data = QByteArray::fromHex("A55AA55AA55AA55A");
                emit msg_send(gen_id(0x65, 0xF0, m_bmu_id, 0, 0, is_ptp), data);
            }else if(m_bmu_type == UP_WATER_BOOT){
                if(is_ptp)state = M_EXIT;
                else{
                    data = QByteArray::fromHex("A55AA55AA55AA55A");
                    emit msg_send(0x1865F0FF, data);
                }
            }else{
                state = M_EXIT;
            }

            break;
        case M_INFO1:  //首帧
            loop_time = 10;
            state = M_INFO2;

            if(m_bmu_type == UP_ACTIVE_APP || m_bmu_type == UP_WATER_APP){
                data = QByteArray::fromRawData("BMU", 3);
                data.append(QByteArray::fromHex("FF"));
                data.append(u32ToByte(m_version));
                emit msg_send(gen_id(0xD8, 0xF0, m_bmu_id, 0, 1, is_ptp), data);
            }else if(m_bmu_type == UP_ACTIVE_BOOT){
                data = QByteArray::fromRawData("BTB", 3);
                data.append(QByteArray::fromHex("FF"));
                data.append(u32ToByte(m_version));
                emit msg_send(gen_id(0x63, 0xF0, m_bmu_id, 0, 1, is_ptp), data);
            }else if(m_bmu_type == UP_WATER_BOOT){
                if(is_ptp)state = M_EXIT;
                else{
                    data = QByteArray::fromRawData("BTB", 3);
                    data.append(QByteArray::fromHex("FF"));
                    data.append(u32ToByte(m_version));
                    emit msg_send(0x1963F0FF, data);
                }
            }else{
                state = M_EXIT;
            }

            break;
        case M_INFO2:  //信息2帧
            loop_time = 2000;
            state = M_DATA;

            if(m_bmu_type == UP_ACTIVE_APP || m_bmu_type == UP_WATER_APP){
                data.clear();
                data.append(u32ToByte(m_filelen));
                data.append(u32ToByte(m_crc32_send));
                emit msg_send(gen_id(0xD8, 0xF0, m_bmu_id, 0, 0, is_ptp), data);
            }else if(m_bmu_type == UP_ACTIVE_BOOT){
                data.clear();
                data.append(u32ToByte(m_filelen));
                data.append(u32ToByte(m_crc32_send));
                emit msg_send(gen_id(0x63, 0xF0, m_bmu_id, 0, 0, is_ptp), data);
            }else if(m_bmu_type == UP_WATER_BOOT){
                if(is_ptp)state = M_EXIT;
                else{
                    data.clear();
                    data.append(u32ToByte(m_filelen));
                    data.append(u32ToByte(m_crc32_send));
                    emit msg_send(0x1863F0FF, data);
                }
            }else{
                state = M_EXIT;
            }

            break;
        case M_DATA: {  //数据帧，发1024k之后需要暂停500ms
            loop_time = 1;
            data = m_filedata.mid(m_fileoffset, 8);
            data.resize(8);
            m_fileoffset += 8;
            dataSendSum += 8;
            int cnt = 1;
            if (m_fileoffset % 1024 == 0) {
                loop_time = 110;
                cnt = 0;
            }
            ui->transmitProgress->setValue(m_fileoffset * 100 / m_filedata.size());
            //            qDebug() << m_fileoffset << m_filedata.size() << timecost.elapsed();
            if (m_fileoffset >= m_filelen) {
                ui->transmitProgress->setValue(100);
                loop_time = 200;
                cnt = 0;
                state = M_EXIT;
            }

            if(m_bmu_type == UP_ACTIVE_APP || m_bmu_type == UP_WATER_APP){
                emit msg_send(gen_id(0xD9, 0xF0, m_bmu_id, 0, cnt, is_ptp), data);
            }else if(m_bmu_type == UP_ACTIVE_BOOT){
                emit msg_send(gen_id(0x64, 0xF0, m_bmu_id, 0, cnt, is_ptp), data);
            }else if(m_bmu_type == UP_WATER_BOOT){
                if(is_ptp)state = M_EXIT;
                else{
                    if(cnt == 0){
                        emit msg_send(0x1864F0FF, data);
                    }
                    else{
                        emit msg_send(0x1964F0FF, data);
                    }
                }
            }else{
                state = M_EXIT;
            }
        } break;
        case M_EXIT:
        default:           
            if(m_bmu_type == UP_ACTIVE_APP || m_bmu_type == UP_WATER_APP){
                data = QByteArray::fromHex("AA55AA5555AA55AA");
                emit msg_send(gen_id(0xDD, 0xF0, m_bmu_id, 0, 0, is_ptp), data);
            }else if(m_bmu_type == UP_ACTIVE_BOOT){
                data = QByteArray::fromHex("A55AA55AA55AA55A");
                emit msg_send(gen_id(0x68, 0xF0, m_bmu_id, 0, 0, is_ptp), data);
            }else if(m_bmu_type == UP_WATER_BOOT){
                data = QByteArray::fromHex("A55AA55AA55AA55A");
                emit msg_send(0x1868F0FF, data);
            }else{
                ;
            }
            transmitButtonStatus = false;
            ui->transmitButton->setText(u8"开始");
            ui->transmitBrowse->setDisabled(false);
            break;
    }
    if (transmitButtonStatus) timer->start(loop_time);
    qint64 t = timecost.elapsed()/1000;
    uint8_t min = t/60;
    uint8_t sec = t%60;
    uint16_t mSec = timecost.elapsed()%1000;
//    ui->info_2->setText(tr("耗时：%1分%2秒%3ms").arg(min).arg(sec).arg(mSec));
    ui->info_2->setText(tr("耗时：%1分%2秒").arg(min).arg(sec));
}

void UpdateDialog::on_cb_UpTypte_currentIndexChanged(int index)
{
    Q_UNUSED(index);
    m_bmu_type = ui->cb_UpTypte->currentData().toInt();
    qDebug()<<m_bmu_type;
}
void UpdateDialog::isBoadcastChanged(int arg)
{
    if(arg == Qt::Checked){
        ui->label_DstAddr->hide();
        ui->le_DstAddr->hide();
    }else{
        ui->label_DstAddr->show();
        ui->le_DstAddr->show();
    }
}

void UpdateDialog::calSpeed(void)
{
    double speed = 0;
    if(dataSendSum > 1000000){
        speed = double(dataSendSum)/1000000;
        ui->lbspeed->setText(tr("%1MBytes/s").arg(QString::number(speed,'f',2)));
    }else if(dataSendSum > 1000){
        speed = double(dataSendSum)/1000;
        ui->lbspeed->setText(tr("%1KBytes/s").arg(QString::number(speed,'f',2)));
    }else{
        ui->lbspeed->setText(tr("%1Bytes/s").arg(dataSendSum));
    }
    dataSendSum = 0;
}
