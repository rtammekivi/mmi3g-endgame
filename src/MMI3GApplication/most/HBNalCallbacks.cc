/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
struct CGNalMhpConfig {
    int m_isRxDisabled;
    int m_isTxDisabled;
    int m_isControlDisabled;
};

typedef void (*CGNalHandler)();

struct CGNalHandlers {
    CGNalHandler m_onReady;
    CGNalHandler m_onStart;
    CGNalHandler m_8;
    CGNalHandler m_onStop;
    CGNalHandler m_16;
    CGNalHandler m_onStartTimer;
    CGNalHandler m_onStopTimer;
    CGNalHandler m_28;
    CGNalHandler m_32;
    short m_rxChannel;
    short m_txChannel;
    int m_40;
    CGNalHandler m_lldStart;
    CGNalHandler m_lldReset;
    CGNalHandler m_lldStop;
    CGNalHandler m_lldTransmitI2c;
    CGNalHandler m_lldTransmitControl;
    CGNalHandler m_lldSendMlb;
    unsigned char m_isRxEnabled;
    unsigned char m_isTxEnabled;
    unsigned char m_isControlEnabled;
    int m_72[7];
    CGNalHandler m_onMhpReceived;
    CGNalHandler m_onMhpSent;
    CGNalHandler m_onMhpError;
};

CGNalHandlers *nalHandlers() __asm__("FUN_093b7cbc");
const CGNalMhpConfig *nalMhpConfig() __asm__("FUN_0921770c");
void nalOnReady() __asm__("FUN_093733c8");
void nalOnStart() __asm__("FUN_09373354");
void nalOnStop() __asm__("FUN_093733dc");
void nalOnStartTimer() __asm__("FUN_09373624");
void nalOnStopTimer() __asm__("FUN_0937363c");
void nalSysLldStart() __asm__("FUN_093725ac");
void nalSysLldReset() __asm__("FUN_09372660");
void nalSysLldStop() __asm__("FUN_09372ca8");
void nalSysLldTransmitI2c() __asm__("FUN_09372788");
void nalSysLldTransmitControl() __asm__("FUN_09372778");
void nalSysLldSendMlb() __asm__("FUN_09372d60");
void nalOnMhpReceived() __asm__("FUN_09373654");
void nalOnMhpSent() __asm__("FUN_093736a0");
void nalOnMhpError() __asm__("FUN_09373740");
void nalInstallCallbacks() __asm__("FUN_0937326c");

void nalInstallCallbacks()
{
    CGNalHandlers *handlers = nalHandlers();
    const CGNalMhpConfig *config = nalMhpConfig();
    handlers->m_onReady = nalOnReady;
    handlers->m_onStart = nalOnStart;
    handlers->m_onStop = nalOnStop;
    handlers->m_16 = 0;
    handlers->m_onStartTimer = nalOnStartTimer;
    handlers->m_onStopTimer = nalOnStopTimer;
    handlers->m_28 = 0;
    handlers->m_32 = 0;
    handlers->m_rxChannel = -1;
    handlers->m_txChannel = -1;
    handlers->m_lldStart = nalSysLldStart;
    handlers->m_lldReset = nalSysLldReset;
    handlers->m_lldStop = nalSysLldStop;
    handlers->m_lldTransmitI2c = nalSysLldTransmitI2c;
    handlers->m_lldTransmitControl = nalSysLldTransmitControl;
    handlers->m_lldSendMlb = nalSysLldSendMlb;
    if (!config->m_isRxDisabled)
        handlers->m_isRxEnabled = 1;
    else
        handlers->m_isRxEnabled = 0;
    if (!config->m_isTxDisabled)
        handlers->m_isTxEnabled = 1;
    else
        handlers->m_isTxEnabled = 0;
    if (!config->m_isControlDisabled)
        handlers->m_isControlEnabled = 1;
    else
        handlers->m_isControlEnabled = 0;
    handlers->m_onMhpReceived = nalOnMhpReceived;
    handlers->m_onMhpSent = nalOnMhpSent;
    handlers->m_onMhpError = nalOnMhpError;
}
