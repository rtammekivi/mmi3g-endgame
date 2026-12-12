/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioTable __asm__("d_09cd9514");
extern unsigned audioTableCount __asm__("d_094990e4");

extern const char msgPriorityRange[] __asm__("s_094dff3c");
extern const char msgPriorityId[] __asm__("s_094dff74");
extern const char msgFadeFlagRange[] __asm__("s_094e0024");
extern const char msgFadeFlagId[] __asm__("s_094e0064");
extern const char msgStaticFlagRange[] __asm__("s_094e0188");
extern const char msgStaticFlagId[] __asm__("s_094e01c0");
extern const char msgAudioGroupRange[] __asm__("s_094e02ec");
extern const char msgAudioGroupId[] __asm__("s_094e0318");
extern const char msgVolLockRange[] __asm__("s_094e0354");
extern const char msgVolLockId[] __asm__("s_094e0390");
extern const char msgBlackSourceRange[] __asm__("s_094e01fc");
extern const char msgBlackSourceId[] __asm__("s_094e0234");
extern const char msgDefaultSourceRange[] __asm__("s_094e0270");
extern const char msgDefaultSourceId[] __asm__("s_094e02ac");

struct CAudioTableRow {
    int m_id;
    int m_4;
    char m_priority;
    char m_pad9[15];
    int m_24;
    int m_28;
    int m_32;
    int m_black;
    int m_defaultSource;
    int m_44;
    int m_48;
    int m_52;
};

class CAudioTable {
public:
    unsigned char getPriority(unsigned index) __asm__("FUN_0837d1e0");
    int getFadeFlag(unsigned index) __asm__("FUN_0837d26c");
    int getStaticFlag(unsigned index) __asm__("FUN_0837d2f4");
    int isBlackSource(unsigned index) __asm__("FUN_0837d37c");
    int getDefaultSource(const unsigned &index) __asm__("FUN_0837d408");
    int getAudioGroup(unsigned index) __asm__("FUN_0837d498");
    int getVolLockFlag(unsigned index) __asm__("FUN_0837d520");

private:
    CAudioTableRow *m_rows;
};

unsigned char CAudioTable::getPriority(unsigned index)
{
    CHBTrace trace(&traceAudioTable);
    int result = 127;
    if (audioTableCount <= index)
        trace.warning(msgPriorityRange);
    else {
        if (m_rows[index].m_id == -1)
            trace.error(msgPriorityId);
        else
            result = m_rows[index].m_priority;
    }
    return result;
}

int CAudioTable::getFadeFlag(unsigned index)
{
    CHBTrace trace(&traceAudioTable);
    int result = 0;
    if (audioTableCount <= index)
        trace.warning(msgFadeFlagRange);
    else {
        if (m_rows[index].m_id == -1)
            trace.error(msgFadeFlagId);
        else
            result = m_rows[index].m_24;
    }
    return result;
}

int CAudioTable::getStaticFlag(unsigned index)
{
    CHBTrace trace(&traceAudioTable);
    int result = 0;
    if (audioTableCount <= index)
        trace.warning(msgStaticFlagRange);
    else {
        if (m_rows[index].m_id == -1)
            trace.error(msgStaticFlagId);
        else
            result = m_rows[index].m_32;
    }
    return result;
}

int CAudioTable::isBlackSource(unsigned index)
{
    CHBTrace trace(&traceAudioTable);
    int result = 0;
    if (audioTableCount <= index) {
        trace.warning(msgBlackSourceRange);
        return 0;
    }
    if (m_rows[index].m_id == -1)
        trace.error(msgBlackSourceId);
    else
        result = m_rows[index].m_black;
    return result;
}

int CAudioTable::getDefaultSource(const unsigned &index)
{
    CHBTrace trace(&traceAudioTable);
    int result = -1;
    if (audioTableCount <= index) {
        trace.warning(msgDefaultSourceRange);
        return -1;
    }
    if (m_rows[index].m_id == -1)
        trace.error(msgDefaultSourceId);
    else
        result = m_rows[index].m_defaultSource;
    return result;
}

int CAudioTable::getAudioGroup(unsigned index)
{
    CHBTrace trace(&traceAudioTable);
    int result = 15;
    if (audioTableCount <= index)
        trace.info(msgAudioGroupRange);
    else {
        if (m_rows[index].m_id == -1)
            trace.error(msgAudioGroupId);
        else
            result = m_rows[index].m_4;
    }
    return result;
}

int CAudioTable::getVolLockFlag(unsigned index)
{
    CHBTrace trace(&traceAudioTable);
    int result = 0;
    if (audioTableCount <= index)
        trace.warning(msgVolLockRange);
    else {
        if (m_rows[index].m_id == -1)
            trace.error(msgVolLockId);
        else
            result = m_rows[index].m_48;
    }
    return result;
}
