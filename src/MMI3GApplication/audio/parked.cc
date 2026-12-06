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

struct CAudioTableRow {
    int m_id;
    int m_4;
    char m_pad8[16];
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
};

class CAudioTable {
public:
    int getPriority(unsigned index) __asm__("FUN_0837d1e0");
    int getFadeFlag(unsigned index) __asm__("FUN_0837d26c");
    int getStaticFlag(unsigned index) __asm__("FUN_0837d2f4");
    int getAudioGroup(unsigned index) __asm__("FUN_0837d498");
    int getVolLockFlag(unsigned index) __asm__("FUN_0837d520");

private:
    CAudioTableRow *m_rows;
};

int CAudioTable::getPriority(unsigned index)
{
    CHBTrace trace(&traceAudioTable);
    int result = 127;
    if (audioTableCount <= index)
        trace.warning(msgPriorityRange);
    else {
        CAudioTableRow *row = &m_rows[index];
        if (row->m_id == -1)
            trace.error(msgPriorityId);
        else
            result = *(char *)row;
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
        CAudioTableRow *row = &m_rows[index];
        if (row->m_id == -1)
            trace.error(msgFadeFlagId);
        else
            result = row->m_24;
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
        CAudioTableRow *row = &m_rows[index];
        if (row->m_id == -1)
            trace.error(msgStaticFlagId);
        else
            result = row->m_32;
    }
    return result;
}

int CAudioTable::getAudioGroup(unsigned index)
{
    CHBTrace trace(&traceAudioTable);
    int result = 15;
    if (audioTableCount <= index)
        trace.info(msgAudioGroupRange);
    else {
        CAudioTableRow *row = &m_rows[index];
        if (row->m_id == -1)
            trace.error(msgAudioGroupId);
        else
            result = row->m_4;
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
        CAudioTableRow *row = &m_rows[index];
        if (row->m_id == -1)
            trace.error(msgVolLockId);
        else
            result = row->m_48;
    }
    return result;
}
