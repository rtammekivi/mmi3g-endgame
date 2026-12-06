/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace085d28e0 __asm__("d_09ce1c24");
extern const char msgA085d28e0[] __asm__("s_0958c680");
extern const char msgB085d28e0[] __asm__("s_0958c69c");
extern const char msgC085d28e0[] __asm__("s_0958c6d0");
extern const CHBTraceInfo trace085d29a0 __asm__("d_09ce1c18");
extern const char msgA085d29a0[] __asm__("s_0958c6fc");
extern const char msgB085d29a0[] __asm__("s_0958c720");
extern const char msgC085d29a0[] __asm__("s_0958c758");
extern const CHBTraceInfo trace085d2a60 __asm__("d_09ce1c0c");
extern const char msgA085d2a60[] __asm__("s_0958c774");
extern const char msgB085d2a60[] __asm__("s_0958c798");
extern const char msgC085d2a60[] __asm__("s_0958c7d0");
extern const CHBTraceInfo trace085d2b20 __asm__("d_09ce1c00");
extern const char msgA085d2b20[] __asm__("s_0958c7ec");
extern const char msgB085d2b20[] __asm__("s_0958c80c");
extern const char msgC085d2b20[] __asm__("s_0958c840");
extern const CHBTraceInfo trace085d2be0 __asm__("d_09ce1bf4");
extern const char msgA085d2be0[] __asm__("s_0958c85c");
extern const char msgB085d2be0[] __asm__("s_0958c87c");
extern const char msgC085d2be0[] __asm__("s_0958c8b0");

class CPExternalMediaPlayerTarget {
public:
    int test085d1e9c(int mode) __asm__("FUN_085d1e9c");
    int test085d1f4c(int mode) __asm__("FUN_085d1f4c");
    int test085d1fa4(int mode) __asm__("FUN_085d1fa4");
};

CPExternalMediaPlayerTarget *get0874fdea(void *p) __asm__("FUN_0874fdea");
CPExternalMediaPlayerTarget *get0874fe12(void *p) __asm__("FUN_0874fe12");
int check8c6d43a(CPExternalMediaPlayerTarget *p) __asm__("FUN_08c6d43a");

class CPExternalMediaPlayer {
public:
    int request085d28e0() __asm__("FUN_085d28e0");
    int request085d29a0() __asm__("FUN_085d29a0");
    int request085d2a60() __asm__("FUN_085d2a60");
    int request085d2b20() __asm__("FUN_085d2b20");
    int request085d2be0() __asm__("FUN_085d2be0");

private:
    char m_0[44];
    void *m_44;
    int &word(int off) { return *(int *)((char *)this + off); }
};

int CPExternalMediaPlayer::request085d28e0()
{
    CHBTrace trace(&trace085d28e0);
    trace.info(msgA085d28e0);
    if (m_44) {
        if (word(0x134) == 0) {
            trace.info(msgB085d28e0);
            return 0;
        }
        if (!get0874fdea(m_44)->test085d1e9c(1) || !check8c6d43a(get0874fdea(m_44))) {
            trace.error(msgC085d28e0);
            return 70;
        }
        return 0;
    }
    return 70;
}

int CPExternalMediaPlayer::request085d29a0()
{
    CHBTrace trace(&trace085d29a0);
    trace.info(msgA085d29a0);
    if (m_44) {
        if (word(0x134) == 0) {
            trace.info(msgB085d29a0);
            return 0;
        }
        if (!get0874fe12(m_44)->test085d1f4c(1) || !check8c6d43a(get0874fe12(m_44))) {
            trace.error(msgC085d29a0);
            return 70;
        }
        return 0;
    }
    return 70;
}

int CPExternalMediaPlayer::request085d2a60()
{
    CHBTrace trace(&trace085d2a60);
    trace.info(msgA085d2a60);
    if (m_44) {
        if (word(0x134) == 0) {
            trace.info(msgB085d2a60);
            return 0;
        }
        if (!get0874fe12(m_44)->test085d1fa4(1) || !check8c6d43a(get0874fe12(m_44))) {
            trace.error(msgC085d2a60);
            return 70;
        }
        return 0;
    }
    return 70;
}

int CPExternalMediaPlayer::request085d2b20()
{
    CHBTrace trace(&trace085d2b20);
    trace.info(msgA085d2b20);
    if (m_44) {
        if (word(0x134) == 0) {
            trace.info(msgB085d2b20);
            return 0;
        }
        if (!get0874fdea(m_44)->test085d1e9c(5) || !check8c6d43a(get0874fdea(m_44))) {
            trace.error(msgC085d2b20);
            return 70;
        }
        return 0;
    }
    return 70;
}

int CPExternalMediaPlayer::request085d2be0()
{
    CHBTrace trace(&trace085d2be0);
    trace.info(msgA085d2be0);
    if (m_44) {
        if (word(0x134) == 0) {
            trace.info(msgB085d2be0);
            return 0;
        }
        if (!get0874fdea(m_44)->test085d1e9c(6) || !check8c6d43a(get0874fdea(m_44))) {
            trace.error(msgC085d2be0);
            return 70;
        }
        return 0;
    }
    return 70;
}
