#ifndef UPDATE_DIALOG_H
#define UPDATE_DIALOG_H

#include <QDialog>
#include <QElapsedTimer>
#include <QTimer>
namespace Ui {
class UpdateDialog;
}

class UpdateDialog : public QDialog {
    Q_OBJECT
    enum MACHINE_STATE {
        M_BOOTLOADR = 0,
        M_TRIGER,
        M_INFO1,
        M_INFO2,
        M_DATA,
        M_EXIT,
    };

   public:
    explicit UpdateDialog(QWidget* parent = nullptr);
    ~UpdateDialog();
    void ShowWriteStatusError(bool err);

   private slots:
    void on_transmitBrowse_clicked();
    void on_transmitButton_clicked();
    void transmitProgress(int progress);
    void timerUpdate();
    void isBoadcastChanged(int arg);
    void calSpeed();

    void on_cb_UpTypte_currentIndexChanged(int index);

signals:
    /**
     * @brief msg_send 消息发送
     * @param proto 协议号
     * @param b 数据内容
     * @param cnt 是否有后续包
     * @param ptp 是否点对点发送
     */
    void msg_send(uint32_t id, const QByteArray b);

   private:
    Ui::UpdateDialog* ui;
    bool transmitButtonStatus;
    int state;
    int loop_time;
    bool is_ptp;
    QTimer* timer;
    QElapsedTimer timecost;
    QByteArray m_filedata;
    uint32_t m_version;
    uint32_t m_crc32;
    uint32_t m_crc32_send;
    uint32_t m_filelen;
    uint32_t m_fileoffset;
    QTimer* speedCalTimer;
    uint32_t dataSendSum = 0;

    bool comErrorFlag = false;
    //
    int m_bmu_type;
    int m_bmu_id;
    int loadfile(QString fileName);
};

#endif  // UPDATE_DIALOG_H
