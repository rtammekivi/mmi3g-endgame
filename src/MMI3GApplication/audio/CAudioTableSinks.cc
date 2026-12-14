/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioTable __asm__("d_09cd9514");
extern unsigned audioTableCount __asm__("d_094990e4");
extern const char msgSinkNumbersInvalid[] __asm__("s_094e03cc");
extern const char msgSinkNumbersNotFound[] __asm__("s_094e0408");

struct CAudioTableRow {
    int m_id;
    int m_4;
    int m_sinks;
    int m_sources;
    char m_16[40];
};

class CAudioTableName {
public:
    unsigned char *at(unsigned short i) __asm__("FUN_0835cd80");

private:
    char m_0[16];
};

class CAudioTable {
public:
    int isBlocked(const int &conn) __asm__("FUN_0837d600");
    int getParam0(const int &conn) __asm__("FUN_0837dd48");
    int getParam1(const int &conn) __asm__("FUN_0837dd74");
    int getSource(const int &conn) __asm__("FUN_0837dda0");
    int sameTransition(const int &a, const int &b) __asm__("FUN_0837ddcc");

private:
    CAudioTableRow *m_rows;
    CAudioTableName *m_names;
};

int CAudioTable::isBlocked(const int &conn)
{
    int ok = 1;
    CHBTrace t(&traceAudioTable);
    unsigned i = conn;
    if (audioTableCount <= i)
        t.warning(msgSinkNumbersInvalid);
    else if (m_rows[i].m_id == -1)
        t.error(msgSinkNumbersNotFound);
    else if ((m_rows[i].m_sinks & ~0xff) == ~0xff && (m_rows[i].m_sources & 0xffff) == 0xffff) {
        if (*m_names[i].at(0) != 32)
            ok = 0;
    }
    return ok;
}

int CAudioTable::sameTransition(const int &a, const int &b)
{
    int r = 0;
    unsigned i = a;
    if (audioTableCount > i && audioTableCount > (unsigned)b) {
        if (getParam0(a) == getParam0(b) && getParam1(a) == getParam1(b) && getSource(a) == getSource(b))
            r = 1;
        else
            r = 0;
    }
    return r;
}
