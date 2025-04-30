#ifndef __ECANCLASSH_
#define __ECANCLASSH_

// Inclusion of the ECanVci header file
//
#ifndef _V_ECANVCI_H_
#include "ECanVci.h"
#endif
#include <QLibrary.h>
#include "CanAdapter/can_message.h"

#define TPCANHandle      WORD   // Represents a PCAN hardware channel handle
#define TPCANStatus      DWORD  // Represents a PCAN status/error code
#define TPCANParameter   BYTE   // Represents a PCAN parameter to be read or set
#define TPCANDevice      BYTE   // Represents a PCAN device
#define TPCANMessageType BYTE   // Represents the type of a PCAN message
#define TPCANType        BYTE   // Represents the type of PCAN hardware to be initialized
#define TPCANMode        BYTE   // Represents a PCAN filter mode
#define TPCANBaudrate    WORD   // Represents a PCAN Baud rate register value
#define TPCANBitrateFD   LPSTR  // Represents a PCAN-FD bit rate string

//------PRO-V1------
#define PRO_AP_MOS_16 0 // 主动与被动均衡

//------PRO-V2------
#define PRO_A_PAR_16              1 // 并充 parallel
#define PRO_A_MOS_52              2 // 液冷
#define PRO_A_PAR_64         3 // 64串并充
#define PRO_A_MOS_64          4 // 64串主动均衡

#define ENABLE_DEBUG_CMD           1

//can_proto_ver变量在每一个会用到的类里同名，所以放心用宏
#define BMUPRO(NUM)     (can_proto_ver == NUM)
#define BMUPRO_IS_V2()  (can_proto_ver == PRO_A_PAR_16 \
                      || can_proto_ver == PRO_A_MOS_52 \
                      || can_proto_ver == PRO_A_PAR_64 \
                      || can_proto_ver == PRO_A_MOS_64)
#define BMUPRO_IS_V1()  (can_proto_ver == PRO_AP_MOS_16)

enum CAN_BAUDRATE {
    CAN_10K = 1,  // 10k
    CAN_50K,      // 50K
    CAN_125K,     // 125K
    CAN_250K,     // 250K
    CAN_500K,     // 500K
    CAN_1M        // 1M
};
enum CAN_MODE {
    VCI_MODE_NORMAL = 0,  // 正常模式
    VCI_MODE_LISTEN,      // 只听模式
};
// ECAN dynamic-load class
//
class ECanClass {
   private:
    // DLL ECAN
    QLibrary* m_Library;

    // Function pointers
    OpenDevice* pOpenDevice;
    ResetCAN* pResetCAN;
    CloseDevice* pCloseDevice;
    InitCAN* pInitCAN;
    StartCAN* pStartCAN;
    Receive* pReceive;
    GetReceiveNum* pGetReceiveNum;
    ClearBuffer* pClearBuffer;
    ReadErrInfo* pReadErrInfoCAN;
    ReadCANStatus* pVCI_ReadCANStatus;
    ReadBoardInfo* pReadBoardInfo;
    ReadErrInfo* pReadErrInfo;
    ReadCANStatus* pReadCANStatus;
    GetReference* pGetReference;
    SetReference* pSetReference;
    Transmit* pTransmit;

    INIT_CONFIG config;
    DWORD m_deviceType;
    DWORD m_deviceInd;
    DWORD m_channel;
    // Load flag
    bool m_bWasLoaded;

    // Load API
    void LoadAPI();

    // Releases the loaded API
    //
    void UnloadAPI();

    // Initializes the pointers for the PCANBasic functions
    //
    void InitializePointers();

    // Loads the DLL
    //
    bool LoadDllHandle();

    // Gets the address of a given function name in a loaded DLL
    //
    void* GetFunction(const char* szName);

   public:
    // PCANBasicClass constructor
    //
    ECanClass();
    // PCANBasicClass destructor
    //
    ~ECanClass();

    TPCANStatus Initialize(DWORD DeviceType, DWORD DeviceInd, DWORD CANInd);

    TPCANStatus Uninitialize();

    TPCANStatus Reset();

    TPCANStatus GetStatus(P_CAN_STATUS pCANStatus);
    TPCANStatus GetBufferLen();
    TPCANStatus ClearBuf();

    TPCANStatus Read(can_message_t& msg, INT WaitTime);

    TPCANStatus Write(can_message_t& msg);


    /// <summary>
    /// Configures the reception filter.
    /// </summary>
    /// <remarks>The message filter will be expanded with every call to
    /// this function. If it is desired to reset the filter, please use
    /// the CAN_SetParameter function</remarks>
    /// <param name="Channel">"The handle of a PCAN Channel"</param>
    /// <param name="FromID">"The lowest CAN ID to be received"</param>
    /// <param name="ToID">"The highest CAN ID to be received"</param>
    /// <param name="Mode">"Message type, Standard (11-bit identifier) or
    /// Extended (29-bit identifier)"</param>
    /// <returns>"A TPCANStatus error code"</returns>
    TPCANStatus FilterMessages(TPCANHandle Channel, DWORD FromID, DWORD ToID, TPCANMode Mode);

    TPCANStatus GetErrorText(P_ERR_INFO pErrInfo);
    TPCANStatus canSetBaudRate(CAN_BAUDRATE baud_rate);
    TPCANStatus canSetMode(int mode);
};
#endif
