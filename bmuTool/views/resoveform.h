#ifndef RESOVEFORM_H
#define RESOVEFORM_H

#include <QWidget>

extern const QString modBalErrHeader[4];

#define STR_HEADER_BMU_STAT       (tr("BMU状态"))
#define STR_HEADER_BAL_ERR        (tr("均衡告警"))
#define STR_HEADER_BMU_ERR        (tr("BMU告警"))
#define STR_HEADER_BAL_ERR_EX     (tr("扩展均衡告警"))
#define STR_HEADER_BMU_ERR_EX     (tr("扩展BMU告警"))
#define STR_HEADER_BAL_MOD_ERR(i) (modBalErrHeader[i])

namespace Ui {
class ResoveForm;
}

class ResoveForm : public QWidget {
    Q_OBJECT

   public:
    explicit ResoveForm(QWidget *parent = nullptr);
    ~ResoveForm();

    void tableSizeFix();
   private:
    Ui::ResoveForm *ui;

    //主动均衡
    QList<QString> BmuStateStr_a = {tr("存储地址与拨码地址不一致"),tr("地址锁定/使用自动地址"),tr("干接点开路"),tr("风机开机"),
                                 tr("+5V 辅源状态正常"),tr(""),tr(""),tr(""),
                                 tr("自动寻址完成"),tr("地址未锁定/使用拨码地址"),tr("干接点闭合"),tr("风机关机"),
                                 tr("+5V 辅源状态异常"),tr(""),tr(""),tr("")};

    QList<QString> BmuBalErrStr_a = {tr("1.25V 参考电压错误"),tr("均衡前正母线电压错误"),tr("均衡电流异常"),tr("24V母线电压超范围"),
                                 tr("单体电压超范围"),tr("均衡参数错误"),tr("极性Mos故障"),tr("均衡前副边电压错误")};

    QList<QString> BmuErrStr_a = {tr("采样芯片处于配置状态"),tr("BMU处于均衡状态"),tr("采样芯片时钟异常"),tr("温度低温异常"),
                               tr("温度过温异常"),tr("单体过压故障汇总"),tr("单体欠压故障汇总"),tr("单体断线故障汇总(B1-,B1+~B16+)"),
                               tr("采样线总正断线故障"),tr("采样线总负断线故障"),tr("采样芯片寄存器校验异常"),tr("采样芯片参考电压异常"),
                               tr("采样芯片校准电压异常"),tr("采样芯片复用采样通道异常"),tr("采样芯片故障1"),tr("采样芯片故障2")};

    //并充
    QList<QString> BmuStateStr_m = {tr("自动寻址过程中"),tr("地址锁定"),tr("干接点开路"),tr("风机开机"),
                                 tr("均衡母线关闭"),tr(""),tr(""),tr(""),
                                 tr("自动寻址完成"),tr("地址未锁定"),tr("干接点闭合"),tr("风机关机"),
                                 tr("均衡母线打开"),tr(""),tr(""),tr("")};

    QList<QString> BmuBalErrStr_m = {tr("均衡设置参数错误"),tr("均衡母线零点电流异常"),tr("均衡母线均衡电流异常"),tr("通道均衡电流异常"),
                                 tr("均衡母线电压异常"),tr("均衡通道DCDC模块开启失败"),tr("均衡通道DCDC模块关闭失败"),tr("均衡通道DCDC输出电压异常")};

    QList<QString> BmuErrStr_m = {tr("采样芯片故障"),tr("采样芯片参考电压异常(VREF)"),tr("采样芯片参数配置异常"),tr("单体电压断线故障汇总(B1+~B56+)"),
                               tr("电池温度断线故障汇总"),tr("采样线总正断线故障"),tr("采样线总负断线故障"),tr("采样芯片电压采样通道异常"),
                               tr("采样芯片温度采样通道异常"),tr("PCB板温度异常"),tr("EEPROM故障"),tr("G03离线告警"),
                               tr("bit12"),tr("bit13"),tr("bit14"),tr("bit15")};

    //液冷
    QList<QString> BmuStateStr_w = {tr("自动寻址过程中"),tr("地址锁定"),tr("干接点开路"),tr("地址输入状态H"),
                                 tr("AFE_A_5V辅源有效"),tr("AFE_B_5V辅源有效"),tr("AFE_C_5V辅源有效"),tr("AFE_D_5V辅源有效"),
                                 tr("自动寻址完成"),tr("地址未锁定"),tr("干接点闭合"),tr("地址输入状态L"),
                                 tr("AFE_A_5V辅源无效"),tr("AFE_B_5V辅源无效"),tr("AFE_C_5V辅源无效"),tr("AFE_D_5V辅源无效")};

    QList<QString> BmuBalErrStr_w = {tr("24V母线电流过流"),tr("均衡前1.25V参考电压故障"),tr("均衡前总线正对地电压故障"),tr("均衡中电流与目标电流差值过大"),
                                 tr("均衡前24V母线电压故障"),tr("均衡前单体电压越界"),tr("均衡中VP,VB,IP异常"),tr("均衡前副边电压检测异常")};

    QList<QString> BmuBalErrStrEx_w = {tr("bit0"),tr("bit1"),tr("bit2"),tr("bit3"),
                                   tr("bit4"),tr("bit5"),tr("bit6"),tr("bit7"),
                                   tr("bit8"),tr("bit9"),tr("bit10"),tr("bit11"),
                                   tr("bit12"),tr("bit13"),tr("bit14"),tr("bit15")};

    QList<QString> BmuErrStr_w = {tr("采样芯片故障"),tr("采样芯片参考电压异常(VREF)"),tr("采样芯片参数配置异常"),tr("单体电压断线故障汇总(B1+~B56+)"),
                               tr("电池温度断线故障汇总"),tr("采样线总正断线故障"),tr("采样线总负断线故障"),tr("采样芯片电压采样通道异常"),
                               tr("采样芯片温度采样通道异常"),tr("PCB板温度异常"),tr("EEPROM故障"),tr("G03离线告警"),
                               tr("运行前片选I0控制异常"),tr("均衡过程中片选I0控制异常"),tr("bit14"),tr("bit15")};

    QList<QString> BmuErrStrEx_w = {tr("bit0"),tr("bit1"),tr("bit2"),tr("bit3"),
                               tr("bit4"),tr("bit5"),tr("bit6"),tr("bit7"),
                               tr("bit8"),tr("bit9"),tr("bit10"),tr("bit11"),
                               tr("bit12"),tr("bit13"),tr("bit14"),tr("bit15")};

    //液冷Plus
    QList<QString> BmuStateStr_wp = {tr("自动寻址过程中 H"),tr("CAN通信地址锁定"),tr("气溶胶干接点 H"),tr("地址输入状态 H"),
                                     tr("AFE_A_5V辅源状态 H"),tr("AFE_B_5V辅源状态 H"),tr("AFE_C_5V辅源状态 H"),tr("AFE_D_5V辅源状态 H"),
                                     tr(" "),tr(" "),tr(" "),tr(" "),
                                     tr(" "),tr(" "),tr(" "),tr(" "),
                                     tr("自动寻址过程中 L"),tr("CAN地址由自动寻址分配"),tr("气溶胶干接点 L"),tr("地址输入状态 L"),
                                     tr("AFE_A_5V辅源状态 L"),tr("AFE_B_5V辅源状态 L"),tr("AFE_C_5V辅源状态 L"),tr("AFE_D_5V辅源状态 L"),
                                     tr(" "),tr(" "),tr(" "),tr(" "),
                                     tr(" "),tr(" "),tr(" "),tr(" ")};

    QList<QString> BmuBalErrStr_wp = {tr("均衡前5V开关未开启"),tr("均衡前模块总线开关未开启"),tr("均衡前模组电压采集错误"),tr("均衡前单体原边电流采集错误"),
                                   tr("均衡中模组电压采集错误"),tr("均衡中单体原边电流采集错误"),tr("均衡中通道DCDC闭合异常"),tr("均衡中单体过压"),
                                   tr("均衡结束通道DCDC断开异常 "),tr("bit9 "),tr("bit10"),tr("bit11"),
                                   tr("bit12"),tr("bit13"),tr("bit14"),tr("bit15")};

    QList<QString> BmuErrStr_wp =   {tr("AFE故障"),tr("AFE参数配置故障"),tr("单体断线故障"),tr("电池温度断线故障"),
                                     tr("电池PACK正断线"),tr("电池PACK负断线"),tr("单体电压采集异常"),tr("电池温度采集异常"),
                                     tr("PCB温度异常"),tr("系统参数写故障"),tr("系统参数读故障"),tr("单体电压校准参数写故障"),
                                     tr("单体电压校准参数读故障"),tr("运行参数写故障"),tr("运行参数读故障"),tr("G03离线故障")};

    //液冷64串主动均衡 full
    QList<QString> BmuStateStr_wf = {tr("硬件版本号b1 1"),tr("硬件版本号b2 1"),tr("硬件版本号b3 1"),tr("硬件版本号b4 1"),tr("硬件版本号b5 1"),
                                     tr("ADDR_IN电平状态 H"),
                                     tr("AFE_A_5V辅源状态 H"),tr("AFE_B_5V辅源状态 H"),tr("AFE_C_5V辅源状态 H"),tr("AFE_D_5V辅源状态 H"),
                                     tr("AFE_A_4.096V温度辅源状态H"),tr("AFE_B_4.096V温度辅源状态H"),tr("AFE_C_4.096V温度辅源状态H"),tr("AFE_D_4.096V温度辅源状态H"),
                                     tr("备用 1"),tr(" "),
                                     tr("硬件版本号b1 0"),tr("硬件版本号b2 0"),tr("硬件版本号b3 0"),tr("硬件版本号b4 0"),tr("硬件版本号b5 0"),
                                     tr("ADDR_IN电平状态 L"),
                                     tr("AFE_A_5V辅源状态 L"),tr("AFE_B_5V辅源状态 L"),tr("AFE_C_5V辅源状态 L"),tr("AFE_D_5V辅源状态 L"),
                                     tr("AFE_A_4.096V温度辅源状态L"),tr("AFE_B_4.096V温度辅源状态L"),tr("AFE_C_4.096V温度辅源状态L"),tr("AFE_D_4.096V温度辅源状态L"),
                                     tr("备用 0"),tr(" ")};

    QList<QString> BmuBalErrStr_wf = {tr("24V母线电流过流"),tr("均衡前1.25V参考电压故障"),tr("均衡前总线正对地电压故障"),tr("均衡中电流与目标电流差值过大"),
                                   tr("均衡前24V母线电压故障"),tr("均衡前单体电压越界"),tr("均衡中VP,VB,IP异常"),tr("均衡前副边电压检测异常"),
                                   tr("均衡前电流异常"),tr("bit9 "),tr("bit10"),tr("bit11"),
                                   tr("bit12"),tr("bit13"),tr("bit14"),tr("bit15")};

    QList<QString> BmuErrStr_wf =   {tr("AFE故障"),tr("AFE参数配置故障"),tr("单体断线故障"),tr("电池温度断线故障"),
                                  tr("电池PACK正断线"),tr("电池PACK负断线"),tr("单体电压采集异常"),tr("电池温度采集异常"),
                                  tr("PCB温度异常"),tr("系统参数写故障"),tr("系统参数读故障"),tr("单体电压校准参数写故障"),
                                  tr("单体电压校准参数读故障"),tr("运行参数写故障"),tr("运行参数读故障"),tr("rsv")};

    int canProVerCache = 9999;

    int stateBitSize = 0;
    int balErrSize   = 0;
    int bmuErrSize   = 0;

    int balErrExSize   = 0;
    int bmuErrExSize   = 0;

    int maxSize(void) {
        int max = stateBitSize;
        if(max < balErrSize)
        {
            max = balErrSize;
        }

        if(max < bmuErrSize)
        {
            max = bmuErrSize;
        }
        return max;
    };

    QList<QString>* stateStr  = nullptr;
    QList<QString>* balErrStr = nullptr;
    QList<QString>* bmuErrStr = nullptr;
    QList<QString>* balErrExStr = nullptr;
    QList<QString>* bmuErrExStr = nullptr;

   public:
    void refreashStdTable(int can_proto_ver);
    void refreashResTable(int can_proto_ver);

   public slots:
    void refreashValue(QString value, int can_proto_ver);


   private slots:
    void on_pb_expend_clicked();
    void on_chk_keepTop_stateChanged(int arg1);
};

#endif  // RESOVEFORM_H
