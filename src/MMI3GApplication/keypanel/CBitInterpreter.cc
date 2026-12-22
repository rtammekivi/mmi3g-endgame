/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CBitInterpreter.h"

enum { BYTE_JOYSTICK = 8, BYTE_KEY_SOURCE = 9, BYTE_MFL_FIRST = 20, BYTE_MFL_ROLLER = 22, BYTE_MFL_LAST = 23 };

extern const CKeyMapping joystickKeys[] __asm__("d_0959bbb0");
extern const CKeyMapping mflRollers[] __asm__("d_0959bc1c");
extern const CKeyMapping mflKeys[] __asm__("d_0959bc34");
extern const CKeyMapping slider2Keys[] __asm__("d_0959bc7c");
extern const CKeyMapping slider1Keys[] __asm__("d_0959bc88");
extern const CHBTraceInfo traceBinaryKeys __asm__("d_09ce2af8");
extern const CHBTraceInfo traceSlider1 __asm__("d_09ce2aec");
extern const CHBTraceInfo traceSlider2 __asm__("d_09ce2ae0");
extern const CHBTraceInfo traceMFLKeys __asm__("d_09ce2ad4");
extern const CHBTraceInfo traceMFLRoller __asm__("d_09ce2ac8");
extern const CHBTraceInfo traceJoystick __asm__("d_09ce2abc");
extern const CHBTraceInfo traceProcess __asm__("d_09ce2b04");
extern const char sBinaryKeys[] __asm__("s_0959b6e8");
extern const char sBinaryKey[] __asm__("s_0959b710");
extern const char sSlider1Up[] __asm__("s_0959b764");
extern const char sSlider1Down[] __asm__("s_0959b798");
extern const char sSlider2Up[] __asm__("s_0959b7d0");
extern const char sSlider2Down[] __asm__("s_0959b804");
extern const char sMFLKeys[] __asm__("s_0959b83c");
extern const char sMFLKey[] __asm__("s_0959b860");
extern const char sMFLRoller[] __asm__("s_0959b8b0");
extern const char sMFLRollerByte[] __asm__("s_0959b8d8");
extern const char sJoystick[] __asm__("s_0959b92c");
extern const char sJoystickByte[] __asm__("s_0959b954");

static inline unsigned getKeyCode(unsigned source, unsigned key)
{
    return (unsigned short)key | source << 16;
}

void CBitInterpreter::processBinaryKeys(const CKeyPanelBuffer &buffer)
{
    CHBTrace trace(&traceBinaryKeys);
    for (unsigned i = 0; i < 4; i++) {
        int current = buffer.get(i);
        int previous = m_previous.get(i);
        trace.info(sBinaryKeys, current);
        if (current != previous) {
            for (unsigned j = 0; j < 8; j++) {
                int pressed = (current & binaryKeys[i][j].m_mask) != 0;
                int wasPressed = (previous & binaryKeys[i][j].m_mask) != 0;
                if (pressed != wasPressed) {
                    unsigned code = (unsigned short)binaryKeys[i][j].m_key | buffer.get(BYTE_KEY_SOURCE) << 16;
                    unsigned type;
                    if (pressed)
                        type = KEY_PRESSED;
                    else
                        type = KEY_RELEASED;
                    trace.info(sBinaryKey, code, type, buffer.get(BYTE_KEY_SOURCE));
                    m_devCtrl->requestKeyInputAvailable(code, type);
                }
            }
        }
    }
}

void CBitInterpreter::processSlider1(const CKeyPanelBuffer &buffer)
{
    CHBTrace trace(&traceSlider1);
    for (unsigned i = 4; i <= 5; i++) {
        int increments = buffer.get(i);
        if (i == 4) {
            trace.info(sSlider1Up, increments);
            unsigned code = (unsigned short)slider1Keys[0].m_key | buffer.get(BYTE_KEY_SOURCE) << 16;
            if (increments)
                m_devCtrl->requestSlider1InputAvailable(code, increments);
        } else if (i == 5) {
            trace.info(sSlider1Down, increments);
            unsigned code = (unsigned short)slider1Keys[0].m_key | buffer.get(BYTE_KEY_SOURCE) << 16;
            int decrements = -increments;
            if (decrements)
                m_devCtrl->requestSlider1InputAvailable(code, decrements);
        }
    }
}

void CBitInterpreter::processSlider2(const CKeyPanelBuffer &buffer)
{
    CHBTrace trace(&traceSlider2);
    for (unsigned i = 6; i <= 7; i++) {
        int increments = buffer.get(i);
        if (i == 6) {
            trace.info(sSlider2Up, increments);
            unsigned code = (unsigned short)slider2Keys[0].m_key | buffer.get(BYTE_KEY_SOURCE) << 16;
            if (increments)
                m_devCtrl->requestSlider2InputAvailable(code, increments);
        } else if (i == 7) {
            trace.info(sSlider2Down, increments);
            unsigned code = (unsigned short)slider2Keys[0].m_key | buffer.get(BYTE_KEY_SOURCE) << 16;
            int decrements = -increments;
            if (decrements)
                m_devCtrl->requestSlider2InputAvailable(code, decrements);
        }
    }
}

void CBitInterpreter::processMFLKeys(const CKeyPanelBuffer &buffer)
{
    CHBTrace trace(&traceMFLKeys);
    for (unsigned i = BYTE_MFL_FIRST; i <= BYTE_MFL_LAST; i++) {
        if (i == BYTE_MFL_ROLLER)
            continue;
        if (trace.isEnabled(64))
            trace.debug(sMFLKeys, buffer.get(i));
        for (unsigned j = 0; j < 2; j++) {
            int index;
            if (i > 21)
                index = 2 * i + j - 42;
            else
                index = 2 * i + j - 40;
            unsigned char current;
            unsigned char previous;
            if (j == 0) {
                current = buffer.get(i) >> 4;
                previous = m_previous.get(i) >> 4;
            } else {
                current = buffer.get(i) & 15;
                previous = m_previous.get(i) & 15;
            }
            if (current != previous) {
                unsigned key = mflKeys[index].m_key;
                unsigned source = mflKeys[index].m_source;
                trace.info(sMFLKey, current, i, j, key, source);
                unsigned code = getKeyCode(source, key);
                unsigned type = current == 4 ? 3 : current == 3 ? 2 : current == 1;
                m_devCtrl->requestMFLInputAvailable(code, type);
            }
        }
    }
}

void CBitInterpreter::processMFLRoller(const CKeyPanelBuffer &buffer)
{
    CHBTrace trace(&traceMFLRoller);
    if (trace.isEnabled(64))
        trace.debug(sMFLRoller, buffer.get(BYTE_MFL_ROLLER));
    for (unsigned j = 0; j < 2; j++) {
        unsigned char current;
        unsigned char previous;
        if (j == 0) {
            current = buffer.get(BYTE_MFL_ROLLER) >> 4;
            previous = m_previous.get(BYTE_MFL_ROLLER) >> 4;
        } else {
            current = buffer.get(BYTE_MFL_ROLLER) & 15;
            previous = m_previous.get(BYTE_MFL_ROLLER) & 15;
        }
        if (current != previous) {
            unsigned key = mflRollers[j].m_key;
            unsigned source = mflRollers[j].m_source;
            trace.info(sMFLRollerByte, current, BYTE_MFL_ROLLER, j, key, source);
            unsigned code = getKeyCode(source, key);
            int increments = current;
            if (current >= 8 && current <= 15)
                increments -= 16;
            if (increments)
                m_devCtrl->requestRollerInputAvailable(code, increments);
        }
    }
}

void CBitInterpreter::processJoystick(const CKeyPanelBuffer &buffer)
{
    CHBTrace trace(&traceJoystick);
    if (trace.isEnabled(64))
        trace.debug(sJoystick, buffer.get(BYTE_JOYSTICK));
    for (unsigned j = 0; j < 2; j++) {
        unsigned char current;
        unsigned char previous;
        if (j == 0) {
            current = buffer.get(BYTE_JOYSTICK) >> 4;
            previous = m_previous.get(BYTE_JOYSTICK) >> 4;
        } else {
            current = buffer.get(BYTE_JOYSTICK) & 15;
            previous = m_previous.get(BYTE_JOYSTICK) & 15;
        }
        if (current != previous) {
            unsigned key = joystickKeys[current].m_key;
            trace.info(sJoystickByte, current, BYTE_JOYSTICK, j, key, buffer.get(BYTE_KEY_SOURCE));
            m_devCtrl->requestJoystickInputAvailable(key, KEY_RELEASED);
        }
    }
}

void CBitInterpreter::process(const CKeyPanelMessage &message)
{
    CHBTrace trace(&traceProcess);
    const CKeyPanelBuffer &buffer = message.m_buffer;
    processBinaryKeys(buffer);
    processSlider1(buffer);
    processSlider2(buffer);
    processMFLKeys(buffer);
    processMFLRoller(buffer);
    processJoystick(buffer);
    m_previous = buffer;
}
