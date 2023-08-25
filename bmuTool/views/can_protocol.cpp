/*******************************************************************************
*	         Copyright(c) 2017-2018, GreenPower Technology Co., Ltd.
*					               ALL RIGHTS RESERVED
*
*  PRODUCT	: CMU
*
*  FILENAME : can_protocol.c
*
*  CREATOR	: Summer
*
*  VERSION	: V1.00
*
*  DATE 	  : 2018-03-05
*
*  PURPOSE	: CAN protocol module

*  HISTORY	:
   1. Date:
      Author:
      Version:
      Modification:
   2. ...
********************************************************************************/

/*=============================================================================*
 *								                   INCLUDE FILES
 *==============================================================================*/
#include <stdbool.h>
#include <string.h>
//#include <stm32f4xx.h>
//#include "Comm/bsp_can.h"
//#include "Manager/app_bmumng.h"
#include "can_protocol.h"

/*=============================================================================*
 *								                   LOCAL DEFINES
 *==============================================================================*/
BMSProtocol_TypeDef dv_BMSProtocol;

/*
********************************************************************************
*                             LOCAL FUNCTION PROTOTYPES
********************************************************************************
*/

/*=============================================================================*
 *  FUNCTION: ConvertMessageToId
 *  PURPOSE : convert data to CAN message id
 *  INPUT   : ProtoNo: protocol number
 *            SrcAddr: Controller address
 *            DstAddr: Rectifier address
 * RETURN   : message id
 * CALLS    :
 *
 * CALLED BY:
 *            gs_CANComm.TxBuff
 *=============================================================================*/
uint32_t ConvertMsg2id(Msg_ID_Typedef id) {
    uint32_t u32MsgId = 0;

    u32MsgId |= id.ProtoNo;

    u32MsgId = (u32MsgId << 3) | id.ErrType;
    u32MsgId = (u32MsgId << 1) | id.PTP;
    u32MsgId = (u32MsgId << 1) | id.CNT;
    u32MsgId = (u32MsgId << 8) | id.SrcAddr;
    u32MsgId = (u32MsgId << 8) | id.DstAddr;

    return u32MsgId;
}
uint32_t J1939Toid(J1939_ID_Typedef id) {
    uint32_t u32MsgId = 0;

    u32MsgId |= id.Priority;

    u32MsgId = (u32MsgId << 1) | id.EDP;
    u32MsgId = (u32MsgId << 1) | id.DP;
    u32MsgId = (u32MsgId << 8) | id.PF;
    u32MsgId = (u32MsgId << 8) | id.PS;
    u32MsgId = (u32MsgId << 8) | id.SA;

    return u32MsgId;
}
/*=============================================================================*
 *  FUNCTION: ConvertIdToMessage
 *  PURPOSE : convert CAN message id to data
 *  INPUT   : ProtoNo: protocol number
 *            SrcAddr: Controller address
 *            DstAddr: Rectifier address
 *            ProductDay: Rectifier product day
 *            SerialNum: Rectifier serial number low part bit
 * RETURN   : None
 * CALLS    :
 *
 * CALLED BY:
 *            gs_CANComm.TxBuff
 *=============================================================================*/
void Convertid2Msg(uint32_t u32id, Msg_ID_Typedef* id) {
    id->DstAddr = (uint8_t)u32id;
    id->SrcAddr = (uint8_t)(u32id >> 8);

    id->CNT = ((uint8_t)(u32id >> 16)) & 0x01;
    id->PTP = ((uint8_t)(u32id >> 17)) & 0x01;
    id->ErrType = ((uint8_t)(u32id >> 18)) & 0x07;
    id->ProtoNo = (uint8_t)(u32id >> 21);
}
void J1939FromId(uint32_t u32id, J1939_ID_Typedef* id) {
    id->SA = (uint8_t)u32id;
    id->PS = (uint8_t)(u32id >> 8);
    id->PF = (uint8_t)(u32id >> 16);
    id->DP = ((uint8_t)(u32id >> 24)) & 0x01;
    id->EDP = ((uint8_t)(u32id >> 25)) & 0x01;
    id->Priority = (uint8_t)(u32id >> 26);
}
/*=============================================================================*
 *	FUNCTION:BMSP_PacketPack
 *	PURPOSE :终端设备的CAN通信协议组包程序
 *	INPUT   :
 *	DstAddr :整流模块地址
 *  MsgType :信息类型
 *	FrameNum:后续帧个数
 *	CmdType :命令类型
 *	pdta    :要发送的数据,4字节
 *  RETURN  :None
 * CALLS    :
 *		       CharToFloat
 * CALLED BY:
 *		       TaskofCANComm
 *=============================================================================*/
static uint8_t BMSP_PacketPack(can_message_t* Msg, Packet_Typedef send_frame) {
    memset(Msg, 0, sizeof(can_message_t));

    Msg->id = ConvertMsg2id(send_frame.id);
    Msg->IDE = 1;
    Msg->RTR = 0;

    Msg->data[0] = (Msg->data[0] & 0x0F) | send_frame.u8MsgType;
    Msg->data[0] = (Msg->data[0] << 4) | (send_frame.u16ValueType >> 8);
    Msg->data[1] = (uint8_t)send_frame.u16ValueType;
    Msg->dlc = 8;

#if BUILD_MODE
    //由于CAN协议支持的是浮点型字节顺序
    //当数据位字节型数据时需要调换字节顺序
    Msg->Data[2] = send_frame.u8Data[1];
    Msg->Data[3] = send_frame.u8Data[0];

    Msg->Data[4] = send_frame.u8Data[3];
    Msg->Data[5] = send_frame.u8Data[2];

    Msg->Data[6] = send_frame.u8Data[5];
    Msg->Data[7] = send_frame.u8Data[4];
#else
    memcpy(&Msg->data[2], send_frame.u8Data, 6);
#endif

    return true;
}
uint8_t J1939Pack(can_message_t* Msg, J1939_Packet_Typedef send_frame) {
    memset(Msg, 0, sizeof(can_message_t));

    Msg->id = J1939Toid(send_frame.id);
    Msg->IDE = 1;
    Msg->RTR = 0;
    Msg->dlc = 8;

#if BUILD_MODE
    //由于CAN协议支持的是浮点型字节顺序
    //当数据位字节型数据时需要调换字节顺序
    Msg->Data[0] = send_frame.u8Data[1];
    Msg->Data[1] = send_frame.u8Data[0];

    Msg->Data[2] = send_frame.u8Data[3];
    Msg->Data[3] = send_frame.u8Data[2];

    Msg->Data[4] = send_frame.u8Data[5];
    Msg->Data[5] = send_frame.u8Data[4];

    Msg->Data[6] = send_frame.u8Data[7];
    Msg->Data[7] = send_frame.u8Data[6];
#else
    memcpy(&Msg->data[0], send_frame.u8Data, 8);
#endif

    return true;
}
/*=============================================================================*
 *	FUNCTION : BMSP_MasterPacketUnpack
 *	PURPOSE  : 终端设备的CAN通信协议解包程序
 *	INPUT    :
 *	Packet_Typedef: CAN协议数据包
 *  RETURN   :
 *	true     : 收到数据
 *  false    : 接收超时
 *  CALLED BY: TaskofCANComm
 *=============================================================================*/
static bool BMSP_PacketUnpack(can_message_t* Msg, Packet_Typedef* recv_frame) {
    Convertid2Msg(Msg->id, &recv_frame->id);

    if (Msg->IDE != 1) return false;
    if (Msg->RTR != 0) return false;

    recv_frame->u8MsgType = Msg->data[0] >> 4 & 0x0F;
    recv_frame->u16ValueType = Msg->data[0] & 0x0F;
    recv_frame->u16ValueType = (recv_frame->u16ValueType << 8) | Msg->data[1];

#if BUILD_MODE
    recv_frame->u8Data[0] = Msg->data[3];
    recv_frame->u8Data[1] = Msg->data[2];

    recv_frame->u8Data[2] = Msg->data[5];
    recv_frame->u8Data[3] = Msg->data[4];

    recv_frame->u8Data[4] = Msg->data[7];
    recv_frame->u8Data[5] = Msg->data[6];
#else
    memcpy(recv_frame->u8Data, &Msg->data[2], 6);
#endif

    return true;
}
bool J1939_Unpack(can_message_t* Msg, J1939_Packet_Typedef* recv_frame) {
    J1939FromId(Msg->id, &recv_frame->id);

    if (Msg->IDE != 1) return false;
    if (Msg->RTR != 0) return false;

#if BUILD_MODE
    recv_frame->u8Data[0] = Msg->data[1];
    recv_frame->u8Data[1] = Msg->data[0];

    recv_frame->u8Data[2] = Msg->data[3];
    recv_frame->u8Data[3] = Msg->data[2];

    recv_frame->u8Data[4] = Msg->data[5];
    recv_frame->u8Data[5] = Msg->data[4];

    recv_frame->u8Data[6] = Msg->data[7];
    recv_frame->u8Data[7] = Msg->data[6];
#else
    memcpy(recv_frame->u8Data, &Msg->data[0], 8);
#endif

    return true;
}
/*=============================================================================*
 *	FUNCTION : Init_dv_BMSProtocol
 *	PURPOSE  : 初始化CAN协议转换接口
 *	INPUT    : None
 *  RETURN   : None
 *  CALLED BY: Application
 *=============================================================================*/
void Init_dv_BMSProtocol(void) {
    dv_BMSProtocol.packet_pack = BMSP_PacketPack;
    dv_BMSProtocol.packet_unpack = BMSP_PacketUnpack;
}
/**
 *
 *
 **/
uint32_t U32FromU8(uint8_t* u8data) {
    uint32_t v = 0;
    if (!u8data) return 0;
    int i = 0;
    do {
        v = v << 8 | u8data[i++];
    } while (i < sizeof(v));
    return v;
}
uint16_t U16FromU8(uint8_t* u8data) {
    uint16_t v = 0;
    if (!u8data) return 0;
    int i = 0;
    do {
        v = v << 8 | u8data[i++];
    } while (i < sizeof(v));
    return v;
}
/*******************************************************************************
                                   end file
********************************************************************************/
