/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc strlen=0x0804cc08 __movstrSI12_i4=0x0804d180 _ZN10CRGIPDLockC1EP6CRGIPD=0x0829a450 _ZN10CRGIPDLockD1Ev=0x0829a46c _ZN9CNavPointC1ERK9SNavPoint=0x082c30bc */
#include "CRGIPD.h"
#include "rgTrace.h"

extern "C" void *memset(void *s, int c, unsigned int n);
extern "C" unsigned int strlen(const char *s);

extern SMatchMessage lastMatch __asm__("d_09cafe6c");
extern const char s_newExit[] __asm__("s_0945cd3c");
extern const char s_ignoreExit[] __asm__("s_0945cd60");
extern const char s_waitOff[] __asm__("s_0945c850");
extern const char s_waitOn[] __asm__("s_0945c864");
extern const char s_waitIsOn[] __asm__("s_0945c878");
extern const char s_waitIsOff[] __asm__("s_0945c88c");
extern const char s_simulate[] __asm__("s_0945cbb0");

void CRGIPD::setExit(const SNavPoint *position)
{
    if (hasPoint(&m_exit)) {
        m_exit = *position;
        rgTrace(&traceInfo, s_newExit, m_exit.m_x, m_exit.m_y);
    } else {
        rgTrace(&traceInfo, s_ignoreExit, position->m_x, position->m_y);
    }
}

const char *CRGIPD::setCorridorWait(const char *command)
{
    if (!command)
        return 0;
    int length = strlen(command);
    if (length > 0) {
        switch (command[length - 1]) {
        case '0':
            m_corridorWait = 0;
            return s_waitOff;
        case '1':
            m_corridorWait = 1;
            return s_waitOn;
        }
    }
    return m_corridorWait ? s_waitIsOn : s_waitIsOff;
}

void CRGIPD::simulateMove(const SNavPoint *target, short heading)
{
    if (m_running && m_mode == 2) {
        CRGIPDLock lock(this);
        CNavPoint position(m_message.m_position);
        position.move(*target, heading);
        m_message.m_position = position;
        m_match.m_position = m_message.m_position;
        m_message.m_counter++;
        m_match.m_heading = heading;
        lastMatch.m_position = m_message.m_position;
        lastMatch.m_heading = heading;
        lastMatch.m_quality = m_match.m_quality;
    }
}

void CRGIPD::simulateStart(const SNavPoint *position)
{
    if (m_mode != 2) {
        rgTrace(&traceDebug, s_simulate, position->m_x, position->m_y);
        m_mode = 2;
        if (position->m_x || position->m_y) {
            CRGIPDLock lock(this);
            m_message.m_source = 8;
            m_message.m_position = *position;
            m_message.m_heading = 0;
            m_match.m_type = 3;
            m_match.m_position = *position;
            lastMatch.m_type = 3;
            lastMatch.m_position = *position;
        }
    }
}

void CRGIPD::initMatch()
{
    CRGIPDLock lock(this);
    memset(&m_match, 0, sizeof(m_match));
    m_match.m_type = 4;
    m_match.m_speed = m_speed;
    m_match.m_quality = 35;
}

void CRGIPD::initPosition()
{
    CRGIPDLock lock(this);
    memset(&m_message, 0, sizeof(m_message));
    m_message.m_kind = 4;
    m_message.m_source = 6;
    m_message.m_quality = 12;
    m_message.m_accuracy = 0x400;
    m_message.m_speed = m_speed;
    m_message.m_heading = 1;
    m_message.m_valid = 1;
    m_message.m_available = 1;
}
