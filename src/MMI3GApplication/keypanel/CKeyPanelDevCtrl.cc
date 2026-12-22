/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CKeyEventC1Ev=0x087078f4 _ZN9CKeyEventD1Ev=0x08707940 _ZN13CEncoderEventC1Ev=0x0870794e _ZN13CEncoderEventD1Ev=0x087079a4 _ZN10CHBChannelC1Ev=0x0807ff34 _ZN10CHBChannelD1Ev=0x0807ff4c memcpy=0x08049910 */
#include "CKeyPanelDevCtrl.h"

enum { OPEN_WRITE = 2, WRITE_TIMEOUT = 2000, MODE_ILLUMINATION = 34 };

void logKey(int key, int source, int type, int time, int flags) __asm__("FUN_09027ab0");

extern const CHBTraceInfo traceMFL __asm__("d_09ce2a38");
extern const CHBTraceInfo traceRoller __asm__("d_09ce2a2c");
extern const CHBTraceInfo traceSlider1 __asm__("d_09ce2a50");
extern const CHBTraceInfo traceSlider2 __asm__("d_09ce2a44");
extern const CHBTraceInfo traceJoystick __asm__("d_09ce2a20");
extern const CHBTraceInfo traceKeyboardData __asm__("d_09ce2a68");
extern const CHBTraceInfo traceIllumination __asm__("d_09ce2a74");
extern const char sMFL[] __asm__("s_0959ab88");
extern const char sRoller[] __asm__("s_0959abc8");
extern const char sSlider1[] __asm__("s_0959ac0c");
extern const char sSlider2[] __asm__("s_0959ac50");
extern const char sJoystick[] __asm__("s_0959ac94");
extern const char sChannel[] __asm__("s_0959acd8");
extern const char sFile[] __asm__("s_0959ace8");
extern const char sKeyboardData[] __asm__("s_0959ad00");
extern const char sKeyFound[] __asm__("s_0959ad50");
extern const char sSendData[] __asm__("s_0959ad94");
extern const char sIllumination[] __asm__("s_0959ade4");

static inline int getKeySource(unsigned code)
{
    if (code >> 16 == 0)
        return KEYSOURCE_FRONT;
    return KEYSOURCE_REAR;
}

void CKeyPanelDevCtrl::requestMFLInputAvailable(unsigned code, unsigned type)
{
    CHBTrace trace(&traceMFL);
    trace.info(sMFL, code, type);
    CKeyEvent event;
    event.m_key = (unsigned short)code;
    event.m_type = (unsigned short)type;
    event.m_source = KEYSOURCE_MFL;
    updateKey(event);
    logKey(event.m_key, event.m_source, event.m_type, 0, 0);
}

void CKeyPanelDevCtrl::requestRollerInputAvailable(unsigned code, int increments)
{
    CHBTrace trace(&traceRoller);
    int index = (unsigned short)code;
    trace.info(sRoller, code, increments);
    CEncoderEvent event;
    event.m_index = index;
    event.m_source = KEYSOURCE_MFL;
    event.m_increments = increments;
    updateEncoder(event);
}

void CKeyPanelDevCtrl::requestSlider1InputAvailable(unsigned code, int increments)
{
    CHBTrace trace(&traceSlider1);
    int index = (unsigned short)code;
    trace.info(sSlider1, index, increments);
    CEncoderEvent event;
    event.m_index = index;
    event.m_source = getKeySource(code);
    event.m_increments = increments;
    updateEncoder(event);
}

void CKeyPanelDevCtrl::requestSlider2InputAvailable(unsigned code, int increments)
{
    CHBTrace trace(&traceSlider2);
    int index = (unsigned short)code;
    trace.info(sSlider2, index, increments);
    CEncoderEvent event;
    event.m_index = index;
    event.m_source = getKeySource(code);
    event.m_increments = increments;
    updateEncoder(event);
}

void CKeyPanelDevCtrl::requestJoystickInputAvailable(unsigned code, unsigned type)
{
    CHBTrace trace(&traceJoystick);
    trace.info(sJoystick, code, type);
    CKeyEvent event;
    event.m_key = code;
    event.m_type = KEY_PRESSED;
    event.m_source = KEYSOURCE_JOYSTICK;
    updateKey(event);
}

void CKeyPanelDevCtrl::sendDataToIPC(CIlluminationMessage message)
{
    CHBChannel channel;
    if (!channel.open(sChannel, OPEN_WRITE))
        hbAssertFailed(351, sFile);
    else if (!channel.write(&message, sizeof message, WRITE_TIMEOUT))
        hbAssertFailed(353, sFile);
}

void CKeyPanelDevCtrl::processKeyboardData(const unsigned &keyboard, const unsigned &key, const int &light)
{
    CHBTrace trace(&traceKeyboardData);
    trace.info(sKeyboardData, keyboard, key, light);
    int byte = 0;
    int mask = 0;
    for (unsigned i = 0; i < 4; i++) {
        for (unsigned j = 0; j < 8; j++) {
            unsigned code = binaryKeys[i][j].m_key;
            if (key == code) {
                trace.info(sKeyFound);
                byte = i & 7;
                mask = binaryKeys[i][j].m_mask;
            }
        }
    }
    CIlluminationMessage message;
    message.m_bytes[0] = MODE_ILLUMINATION;
    message.m_bytes[1] = light;
    if (byte == 0)
        message.m_bytes[2] = mask;
    else
        message.m_bytes[2] = 0;
    if (byte == 1)
        message.m_bytes[3] = mask;
    else
        message.m_bytes[3] = 0;
    message.m_bytes[4] = 0;
    message.m_bytes[5] = 0;
    message.m_bytes[6] = 1;
    message.m_bytes[7] = 2;
    trace.info(sSendData, message.m_bytes[1], message.m_bytes[2], message.m_bytes[3], message.m_bytes[4], message.m_bytes[5]);
    sendDataToIPC(message);
}

void CKeyPanelDevCtrl::requestSetIllumination(const int &keyboard, const int &key, const int &light)
{
    CHBTrace trace(&traceIllumination);
    trace.info(sIllumination, keyboard, key, light);
    processKeyboardData(keyboard, key, light);
}
