/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t085d26d0 __asm__("d_09ce1c3c");
extern const char a085d26d0[] __asm__("s_0958c510");
extern const char b085d26d0[] __asm__("s_0958c530");
extern const char c085d26d0[] __asm__("s_0958c558");
extern const char d085d26d0[] __asm__("s_0958c58c");
extern const CHBTraceInfo t085d27d4 __asm__("d_09ce1c30");
extern const char a085d27d4[] __asm__("s_0958c5b8");
extern const char b085d27d4[] __asm__("s_0958c5d8");
extern const char c085d27d4[] __asm__("s_0958c618");
extern const char d085d27d4[] __asm__("s_0958c64c");

class CPExternalMediaPlayerDeck {
public:
    int setDeckStatus(int status) __asm__("FUN_085d1e9c");
};

struct CPExternalMediaPlayerLink {
    int m_0;
    short m_4;
    short m_6;
};

CPExternalMediaPlayerDeck *deck0874fdea(CPExternalMediaPlayerLink *p) __asm__("FUN_0874fdea");
int send8c6d43a(CPExternalMediaPlayerDeck *p) __asm__("FUN_08c6d43a");

class CPExternalMediaPlayerPauseResume {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();

    int requestPause() __asm__("FUN_085d26d0");
    int requestResume() __asm__("FUN_085d27d4");

private:
    char m_4[40];
    CPExternalMediaPlayerLink *m_44;
    char m_48[44];
    int m_92;
    int &word(int off) { return *(int *)((char *)this + off); }
};

int CPExternalMediaPlayerPauseResume::requestPause()
{
    CHBTrace trace(&t085d26d0);
    trace.info(a085d26d0);
    if (m_44) {
        int connected = m_44->m_6 != 0x7fff;
        if (!connected) {
            trace.info(b085d26d0);
            m_92 = 2;
            v28();
            v29();
            return 0;
        }
        if (word(0x134) == 0) {
            trace.info(c085d26d0);
            return 0;
        }
        if (!deck0874fdea(m_44)->setDeckStatus(2) || !send8c6d43a(deck0874fdea(m_44))) {
            trace.error(d085d26d0);
            return 70;
        }
        return 0;
    }
    return 70;
}

int CPExternalMediaPlayerPauseResume::requestResume()
{
    CHBTrace trace(&t085d27d4);
    trace.info(a085d27d4);
    if (m_44) {
        int connected = m_44->m_6 != 0x7fff;
        if (!connected) {
            trace.info(b085d27d4);
            m_92 = 2;
            v28();
            v29();
            return 0;
        }
        if (word(0x134) == 0) {
            trace.info(c085d27d4);
            return 0;
        }
        if (!deck0874fdea(m_44)->setDeckStatus(0) || !send8c6d43a(deck0874fdea(m_44))) {
            trace.error(d085d27d4);
            return 70;
        }
        word(0x13c) = 0;
        return 0;
    }
    return 70;
}
