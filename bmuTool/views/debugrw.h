#ifndef DEBUGRW_H
#define DEBUGRW_H

#include <QWidget>

namespace Ui {
class DebugRW;
}

class DebugRW : public QWidget {
    Q_OBJECT

   public:
    explicit DebugRW(QWidget *parent = nullptr);
    ~DebugRW();

    void dealReceiveMsg(uint8_t msgType, uint8_t* data);
    void logOut(bool bRWFlag);//bRWFlag: 0-R,1-W
    void logOut(QString str);

   signals:
    void cmdSend(QByteArray b, uint8_t msgType);

   private slots:
    void on_chk_wBytes_stateChanged(int arg1);

    void on_chk_wBits_stateChanged(int arg1);

    void on_pb_read_clicked();

    void on_pb_write_clicked();



    void on_pb_clear_clicked();

   private:
    Ui::DebugRW *ui;
    uint32_t rAddr;
    uint32_t wAddr;
    QByteArray rData;
    QByteArray wData;

    uint8_t wMask;
    uint8_t wBits;
    bool    wDoneFlag = false;
    uint16_t wDoneCnt = 0;


};

#endif  // DEBUGRW_H
