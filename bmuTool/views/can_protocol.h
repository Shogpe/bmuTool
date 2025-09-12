/*******************************************************************************
*         Copyright(c) 2017-2018, GreenPower Technology Co., Ltd.
*                        ALL RIGHTS RESERVED
*
*  PRODUCT  : CMU
*
*  FILENAME : can_protocol.h
*
*  CREATOR  : Summer
*
*  VERSION  : V1.00
*
*  DATE     : 2018-03-05
*
*  PURPOSE	: BMU and SBMS communication protocol module

*  HISTORY	:
   1. Date:
      Author:
      Version:
      Modification:
   2. ...

********************************************************************************/

/*=============================================================================*
 *                                  EXTERNS
 *==============================================================================*/
#ifndef __CAN_PROTOCOL_H__
#define __CAN_PROTOCOL_H__

/*
********************************************************************************
*                               INCLUDE FILES
********************************************************************************
*/
#if 0
#include <stm32f4xx_can.h>
#endif


#include <stdint.h>
// #include "type.h"
#include "drivers/CanAdapter/can_message.h"
#include <QMap>

/*
********************************************************************************
*                            BMS protocol number
********************************************************************************
*/
#define BMSP_PROTNO 0x60U  // CAN通信协议号-BMS
#define RFBP_PROTNO 0xD8U  // CAN协议号-第一包请求
#define RNBP_PROTNO 0xD9U  // CAN协议号-下一包请求
#define BDTP_PROTNO 0xDAU  // 触发升级命令
#define RSNP_PROTNO 0xDBU  // CAN通信协议号-RSNP
#define RBVP_PROTNO 0xDCU  // CAN协议号-请求版本
#define QTBL_PROTNO 0xDDU  // CAN协议号-退出Boot
#define ATUP_PROTNO 0xDEU  // CAN协议号-自动上传boot报文

#define BMSP_PTP_PEER2PEER 0x01  // 点对点通信
#define BMSP_PTP_BROADCAST 0x00  // 广播包

#define BMSP_CNT_LASTFRAME 0x00  // 最后帧
#define BMSP_CNT_MIDDFRAME 0x01  // 中间帧

/*
********************************************************************************
*                                 Address
********************************************************************************
*/
#define BMS_CAN_ADDR 0xF0

/*
********************************************************************************
*                              Message type
********************************************************************************
*/
#define BMSP_MSGTYPE_BYTE_GET       0x00  // 综合命令1 按字节读取数据
#define BMSP_MSGTYPE_BYTE_GET_REPLY 0x08  // 应答请求

#define BMSP_MSGTYPE_BIT_GET       0x01  // 综合命令2 按位读取数据
#define BMSP_MSGTYPE_BIT_GET_REPLY 0x09  // 按位读取数据应答

#define BMSP_MSGTYPE_BYTE_SET       0x02  // 按字节设置数据
#define BMSP_MSGTYPE_BYTE_SET_REPLY 0x0A  // 应答设置

#define BMSP_MSGTYPE_BYTE_READ       0x03  // 读取按字节设置的数据
#define BMSP_MSGTYPE_BYTE_READ_REPLY 0x0B  // 读取按字节设置的数据应答

#define BMSP_MSGTYPE_AUTO_LOAD       0x0F  // BMU主动上传数据


/*
********************************************************************************
*                               Value type
********************************************************************************
*/
#define BMSP_VALUE_BATT_CURR     0x000  // 读取电池包总电流
#define BMSP_VALUE_BUS_VOLT_POLE 0x001  // 读取电池包总电压、极柱温度

#define BMSP_VALUE_TEMP1_3   0x002  // 读取电池包温度1-3
#define BMSP_VALUE_TEMP4_6   0x003  // 读取电池包温度4-6
#define BMSP_VALUE_TEMP7_9   0x004  // 读取电池包温度7-9
#define BMSP_VALUE_TEMP10_12 0x005  // 读取电池包温度10-12

#define BMSP_VALUE_BMU_OW_STATUS 0x006  // 读取BMU 采样线连接状态

#define BMSP_VALUE_V_CELL1_3   0x007  // 读取单体电池1-3电压
#define BMSP_VALUE_V_CELL4_6   0x008  // 读取单体电池4-6电压
#define BMSP_VALUE_V_CELL7_9   0x009  // 读取单体电池7-9电压
#define BMSP_VALUE_V_CELL10_12 0x00A  // 读取单体电池10-12电压
#define BMSP_VALUE_V_CELL13_15 0x00B  // 读取单体电池13-15电压
#define BMSP_VALUE_V_CELL16_18 0x00C  // 读取单体电池16-18电压
#define BMSP_VALUE_V_CELL19_21 0x00D  // 读取单体电池19-21电压
#define BMSP_VALUE_V_CELL22_24 0x00E  // 读取单体电池22-24电压
#define BMSP_VALUE_V_CELL25_27 0x00F  // 读取单体电池25-27电压
#define BMSP_VALUE_V_CELL28_30 0x010  // 读取单体电池28-30电压

#define BMSP_VALUE_CHG_CELL1_3      0x011  // 读取单体电池1-3充电量
#define BMSP_VALUE_CHG_CELL4_6      0x012  // 读取单体电池4-6充电量
#define BMSP_VALUE_CHG_CELL7_9      0x013  // 读取单体电池7-9充电量
#define BMSP_VALUE_CHG_CELL10_12    0x014  // 读取单体电池10-12充电量
#define BMSP_VALUE_CHG_CELL13_15    0x015  // 读取单体电池13-15充电量
#define BMSP_VALUE_CHG_CELL16_18    0x016  // 读取单体电池16-18充电量
#define BMSP_VALUE_DISCHG_CELL1_3   0x017  // 读取单体电池1-3放电电量
#define BMSP_VALUE_DISCHG_CELL4_6   0x018  // 读取单体电池4-6放电电量
#define BMSP_VALUE_DISCHG_CELL7_9   0x019  // 读取单体电池7-9放电电量
#define BMSP_VALUE_DISCHG_CELL10_12 0x01A  // 读取单体电池10-12放电电量
#define BMSP_VALUE_DISCHG_CELL13_15 0x01B  // 读取单体电池13-15放电电量
#define BMSP_VALUE_DISCHG_CELL16_18 0x01C  // 读取单体电池16-18放电电量

#define BMSP_VALUE_FAN_FB           0x030  // 读取风扇回读信息
#define BMSP_VALUE_PTEMP_EXPEND     0x031  // 读取极柱温度扩展信息
#define BMSP_VALUE_PCB_TEMP         0x032  // 读取pcb温度


#define BMSP_VALUE_BALANCE_STATUS    0x101  // 读取电池均衡状态
#define BMSP_VALUE_BMU_VERSION       0x102  // 读取BMU硬软件版本
#define BMSP_VALUE_BMU_RUN_STATE     0x103  // 读取BMU运行状态
#define BMSP_VALUE_BALANCE_INFOR     0x104  // 读取BMU均衡信息
#define BMSP_VALUE_BMU_BOOT_VERSION  0x105  // 读取Boot版本

#define BMSP_VALUE_BMU_BARCODE       0x160  // 读取BMU条码

#define BMSP_VALUE_BMU_SLEEP_STATE     0x204  // 读写BMU休眠状态
#define BMSP_VALUE_BALANCE_MODE_SETUP  0x200  // 均衡模式设置、CELL32~CELL1均衡控制
#define BMSP_VALUE_READ_ADDR_TRIGGER   0xFE0  // 广播读取编码+地址
#define BMSP_VALUE_CODE_UPDATE_TRIGGER 0xFDD  // 触发升级控制
#define BMSP_VALUE_AUTO_UPLOAD_DATA    0xFF0  // Boot自动上传报文

/*
********************************************************************************
*                                 Error type
********************************************************************************
*/
#define BMSP_ERR_OK                0x00  // 无错误，正常响应
#define BMSP_ERR_FRAME_WRONG       0x01  // 帧格式不正确
#define BMSP_ERR_NODE_INVALID      0x02  // 节点地址无效
#define BMSP_ERR_COMMAND_INCORRECT 0x03  // 命令无效
#define BMSP_ERR_CRC_FAILED        0x04  // 数据校验错误

#define BMSP_KEY_TRIGGER_CODE1 0xAA55  // 触发升级 确认码1
#define BMSP_KEY_TRIGGER_CODE2 0xFFDD  // 触发升级 确认码2
#define BMSP_KEY_TRIGGER_CODE3 0x55AA  // 触发升级 确认码3

/* CAN ID结构体
 * ---------------------------------------------------------------*/
typedef struct {
    uint8_t ProtoNo;  // 协议号
    uint8_t ErrType;  // 错误类型3bit
    uint8_t PTP;      // PTP=1点对点通信，0:广播通信 1bit
    uint8_t CNT;      // CNT=1还有后续帧,0:最后1帧数据 1bit
    uint8_t SrcAddr;  // 源地址
    uint8_t DstAddr;  // 目的地址
} Msg_ID_Typedef;
typedef struct {
    uint8_t Priority;  // 3bit 优先级
    uint8_t EDP;       // 1bit 扩展数据页
    uint8_t DP;        // 1bit 数据页
    uint8_t PF;        // 8bit PDU格式
    uint8_t PS;        // 8bit PDU特定域,目标地址/
    uint8_t SA;        // 8bit 源地址
} J1939_ID_Typedef;
/* CAN消息结构体(包括CAN-ID和Message)
 * -----------------------------------------*/
typedef struct {
    Msg_ID_Typedef id;

    uint8_t u8MsgType;      // 信息类型4bit
    uint16_t u16ValueType;  // 命令信息类型 4bit+8bit
    uint8_t u8Data[6];      // 数据缓存区6字节
} Packet_Typedef;
typedef struct {
    J1939_ID_Typedef id;
    uint8_t u8Data[8];  // 数据缓存区8字节
} J1939_Packet_Typedef;

// 系统支持的最大BMU模拟量个数(用于存储长度定义)
#define SYS_MAX_BmuNum       60  // 最大支持60个
#define SYS_MAX_CANxBmuNum   30  // 每个CAN最大支持数(CAN2起始序号)
#define SYS_MAX_BMU_CellNum  64  // 最大单体个数
#define SYS_MAX_BMU_PackTNum 64  // 最大模组温度个数
#define SYS_MAX_BMU_PoleTNum 4   // 最大极柱温度个数
#define SYS_MAX_BMU_PCBTEMP  4   // 最大pcb温度个数
#define SYS_Modules_WATER    4       // 液冷协议最大模块数
#define SYS_ModuleCellNum_WATER  (bmu_data.u8_NcellU)  // 液冷协议模块内电池数
#define SYS_MAX_BMU_TempNum  (SYS_MAX_BMU_PackTNum + SYS_MAX_BMU_PoleTNum)
// 数据结构体
typedef struct
{
    uint8_t u8_CurrentBomaAddr;   // 当前拨码地址
    uint8_t u8_CurrentConnectAddr;// 当前通信地址
    uint16_t u16_StatusInfor;     // 当前板卡通信地址
    uint16_t u16_MCU_ID;          // MCUID
    bool    bl_initFlag;          // 字典初始化标志
}BMU_STATUS_T;

typedef struct
{
    uint8_t EnterBootCnt;        // 进入boot心跳计数
    uint16_t PrjNum;             // 项目名
    uint16_t BootVersion;        // boot版本信息
    bool    bl_initFlag;         // 字典初始化标志
}BMU_BOOT_T;



typedef struct {
    // 1.0协议数据
    double Udc;                                 // 总电压
    double Ucell[SYS_MAX_BMU_CellNum];          // 单体电压
    double Tcell[SYS_MAX_BMU_PackTNum];         // 电池温度
    double Tpole[SYS_MAX_BMU_PoleTNum];         // 极柱温度
    double Tpcb[SYS_MAX_BMU_PCBTEMP];         // 极柱温度
    double Trise;                               // 温升
    double BalanceIa;                           // 均衡电流
    double Balance24;                           // 均衡24V电压
    uint64_t Ubreak;
//    uint8_t Ubreak2;
    uint16_t TriseID;
    uint16_t Echg[SYS_MAX_BMU_CellNum];
    uint16_t Edischg[SYS_MAX_BMU_CellNum];

    double CaliPara[SYS_MAX_BMU_CellNum];          // 单体电压校准参数

    uint8_t BalanceMode;
    int8_t BalanceIset;
    uint8_t BalanceNchg;  // 充电均衡通道数
    uint8_t BalanceNdischg;
    uint64_t BalanceStatus;


    uint16_t BarCode[3];  // 条形码源数据
    uint8_t BMUVersionInfor[6];
    uint8_t BMU_BOOTVersion[4];

    uint16_t BalanceErr;  // 均衡故障

    uint16_t Err;
    uint16_t Status;

//    //uint8_t SN[8];        // SN 序列号
//    //uint8_t UniqueID[8];  // CPU ID

    uint16_t NcellU;
    uint16_t NcellT;

    uint16_t Sleep;

    // 非协议全局数据
    double UcellMax[SYS_MAX_BMU_CellNum];
    double UcellMin[SYS_MAX_BMU_CellNum];
    double UcellDiff[SYS_MAX_BMU_CellNum];

    double UcellMaxHisId;
    double UcellMaxHis;
    double UcellMinHisId;
    double UcellMinHis;

    uint8_t u8Fan1Stat;
    uint8_t u8Fan1Pwm;
    uint8_t u8Fan1Frq;

    uint8_t u8Fan2Stat;
    uint8_t u8Fan2Pwm;
    uint8_t u8Fan2Frq;
} BMU_DATA_T;


typedef struct
{
    uint8_t  u8_BomaAddr;          // 当前拨码地址
    uint8_t  u8_ConnectAddr;       // 当前通信地址
    uint16_t u16_StatusInfor;      // 状态信息
    uint16_t u16_AlarmInfor;       // 告警信息
    uint16_t u16_MCU_ID;           // MCUID低2字节
    bool     bl_initFlag;          // 字典初始化标志
}APP_AutoUPLoad_WM;

typedef struct
{
    uint8_t  u8_EnterBootCnt;        // 进入boot心跳计数
    uint16_t u16_PrjNum;             // 项目名
    uint16_t u16_BootVersion;        // boot版本信息
    bool     bl_initFlag;            // 字典初始化标志
}BOOT_AutoUPLoad_WM;


#define CHG_Module_IDLE 0U
#define CHG_Module_DSG 1U
#define CHG_Module_CHG 2U
#define CHG_Module_ERR 3U
typedef struct
{
    double d_TotalVol;                            // 总电压V
    double d_Tpole[SYS_MAX_BMU_PoleTNum];         // 极柱温度℃
    double d_TpoleMax;                            // 最高极柱温度℃

    uint16_t u16_BmuStatus;                       // BMU状态
    uint16_t u16_BmuError;                        // BMU告警
    uint16_t u16_BalAlarm;                        // 均衡告警

    uint16_t u16_BmuErrorEx;                      // BMU告警扩展
    uint16_t u16_BalAlarmEx;                      // 均衡告警扩展

    double   d_PCBT1;                             // PCB均衡温度1
    double   d_PCBT2;                             // PCB均衡温度2

    uint8_t  u8_UMaxId;                           // 单体最高位置
    double   d_UMax;                              // 单体最高值
    uint8_t  u8_UMinId;                           // 单体最低位置
    double   d_UMin;                              // 单体最低值
    uint8_t  u8_NcellU;                           // 单体数量

    uint8_t u8_TMaxId;                            // 最高温度编号
    double  d_TMax;                               // 最高温度值
    uint8_t u8_TMinId;                            // 最低温度编号
    double  d_TMin;                               // 最低温度
    uint8_t u8_NcellT;                            // 电池包温度数量

    struct
    {
        uint8_t  u8_Mode;                // 均衡模式
        uint8_t  u8_MaxTPose;            // 最高均衡温度位置
        double   d_MaxTValue;            // 最高均衡温度值
        uint8_t  u8_TNum;                // 均衡温度数量
        uint8_t  u8_ChlNum;              // 均衡开启通道数量
        uint16_t u16_Alarm;              // 均衡告警信息
    }P_BlcInfo;
    struct
    {
        uint8_t  u8_Mode;                // 均衡模式
        double   d_TotalCur;             // 均衡总电流
        double   d_Vol;                  // 均衡电压
        uint8_t  u8_DisChlN;             // 放电通道数量
        uint8_t  u8_ChgChlN;             // 充电通道数量
    }A_BlcInfo;

    uint16_t u16_BalAlarm_Mod[4];
    // windows是小端模式bit56-1对应ch56_1
    uint64_t u64_ChlLockStatus;                   // 通道故障状态

    double d_BalanceCur[SYS_MAX_BMU_PackTNum];    // 均衡电流
    double d_BalanceCurWater[SYS_Modules_WATER];  // 液冷版本均衡电流


    struct
    {
        uint8_t stat;
        double curr;
    }chgModuleInfo[SYS_Modules_WATER];//0-A,1-B,2-C,3-D

    double d_Ucell[SYS_MAX_BMU_CellNum];          // 单体电压

    double d_Tcell[SYS_MAX_BMU_PackTNum];         // 电池温度

    uint64_t u64_BalanceStatus;                   // 单体均衡状态bit56-1对应ch56_1

    uint64_t u64_OpenLineCH;                      // 断线通道bit56-1对应ch56_1
    uint8_t  u8_OpenLineCH;                       // 断线通道bit3对应ch43 bit2对应ch29 bit1对应ch15 bit0对应ch1-0
    uint64_t u64_BalStep;                         // 均衡阶段bit60-1对应DCBA
    uint64_t u64_BalAlert;                        // 均衡告警bit32-1对应DCBA

    double d_CaliPara[SYS_MAX_BMU_CellNum];          // 单体电压校准参数
    uint8_t u8_BMUVerInfor[8];                // BMU版本信息

    uint8_t u8_BMU_BOOTVer[8];                // BMUboot版本信息

    uint8_t u8_BMU_BarCode[8];                // BMU条码信息

    double u16_ChgCcell[SYS_MAX_BMU_CellNum]; // 单体充电容量

    double u16_DisCcell[SYS_MAX_BMU_CellNum]; // 单体放电容量

    // 非协议全局数据
    double UcellMax[SYS_MAX_BMU_CellNum];
    double UcellMin[SYS_MAX_BMU_CellNum];
    double UcellDiff[SYS_MAX_BMU_CellNum];

    uint8_t u8_UcellMaxHisId;
    double  d_UcellMaxHis;
    uint8_t u8_UcellMinHisId;
    double  d_UcellMinHis;

    bool bl_isWaterVersion;

    uint8_t u8Fan1Stat;
    uint8_t u8Fan1Pwm;
    uint8_t u8Fan1Frq;

    uint8_t u8Fan2Stat;
    uint8_t u8Fan2Pwm;
    uint8_t u8Fan2Frq;

}WM_BMU_DATA_T;






#ifdef __cplusplus
extern "C" {
#endif
/* CAN协议接口
 * ----------------------------------------------------------------*/
typedef struct {
    uint8_t (*packet_pack)(can_message_t*, Packet_Typedef);
    bool (*packet_unpack)(can_message_t*, Packet_Typedef*);
} BMSProtocol_TypeDef;

/*******************************************************************************
 * 设置编译器的模拟(0 大端模式：高字节在前， 低字节在后；1 小端模式：低字节在前,
 * 高字节在后)
 ********************************************************************************/
#define BUILD_MODE 0

/*******************************************************************************
 *				                      外部函数的声明
 ********************************************************************************/
extern BMSProtocol_TypeDef dv_BMSProtocol;
extern void Init_dv_BMSProtocol(void);
uint16_t U16FromU8(uint8_t* u8data);
// J1939
uint32_t J1939Toid(J1939_ID_Typedef id);
void J1939FromId(uint32_t u32id, J1939_ID_Typedef* id);
uint8_t J1939Pack(can_message_t* Msg, J1939_Packet_Typedef send_frame);
bool J1939_Unpack(can_message_t* Msg, J1939_Packet_Typedef* recv_frame);

/*******************************************************************************
 *                               End Of File
 ********************************************************************************/
#ifdef __cplusplus
}
#endif
#endif  //__CAN_PROTOCOL_H__
