/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo trace08972b74 __asm__("d_09d05f94");
extern const char *const names08972b74[] __asm__("d_096f1c2c");
extern const char fmt08972b74[] __asm__("s_096f195c");
extern const char file08972b74[] __asm__("s_096f1944");
extern const char msg08972b74[] __asm__("s_096f1970");

class Fsm08972b74 {
public:
    void exitState(int s) __asm__("FUN_08972b74");

private:
    char m_0[20];
    int m_sub[8];
};

void Fsm08972b74::exitState(int s)
{
    CHBTrace trace(&trace08972b74);
    if (m_sub[s] != 6)
        exitState(m_sub[s]);
    trace.info(fmt08972b74, names08972b74[s]);
    switch (s) {
    case 0:
        m_sub[0] = 1;
        break;
    case 2:
        m_sub[2] = 3;
        break;
    case 6:
        hbErrorMsg(0x2f7, file08972b74, msg08972b74);
        break;
    }
}

extern const char fmt089730cc[] __asm__("s_096f1a50");
extern const char file089730cc[] __asm__("s_096f1944");
extern const char msg089730cc[] __asm__("s_096f1970");

class Obj089730cc {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};

class Fsm089730cc {
public:
    void enterState(int s) __asm__("FUN_089730cc");
    void setActive(int a) __asm__("FUN_08973098");

private:
    char m_0[16];
    Obj089730cc *m_obj;
    int m_sub[7];
    int m_48;
};

void Fsm089730cc::enterState(int s)
{
    CHBTrace trace(&trace08972b74);
    trace.info(fmt089730cc, names08972b74[s]);
    switch (s) {
    case 3:
        m_obj->v6();
        setActive(1);
        break;
    case 6:
        hbErrorMsg(0x2ba, file089730cc, msg089730cc);
        break;
    }
    if (m_sub[s] == 6)
        m_48 = s;
    else
        enterState(m_sub[s]);
}

extern const CHBTraceInfo trace08973c14 __asm__("d_09d05fb0");
extern const char *const names08973c14[] __asm__("d_096f235c");
extern const char fmt08973c14[] __asm__("s_096f1ee0");
extern const char file08973c14[] __asm__("s_096f1ecc");
extern const char msg08973c14[] __asm__("s_096f1ef4");

class Fsm08973c14 {
public:
    void exitState(int s) __asm__("FUN_08973c14");

private:
    char m_0[20];
    int m_sub[24];
};

void Fsm08973c14::exitState(int s)
{
    CHBTrace trace(&trace08973c14);
    if (m_sub[s] != 23)
        exitState(m_sub[s]);
    trace.info(fmt08973c14, names08973c14[s]);
    switch (s) {
    case 0:
        m_sub[0] = 21;
        break;
    case 2:
        m_sub[2] = 5;
        break;
    case 7:
        m_sub[7] = 8;
        break;
    case 13: {
        register char *p __asm__("r2") = (char *)this;
        __asm__ volatile("add #72,%0" : "+r"(p));
        *(int *)p = 14;
        break;
    }
    case 17: {
        register char *p __asm__("r2") = (char *)this;
        __asm__ volatile("add #88,%0" : "+r"(p));
        *(int *)p = 18;
        break;
    }
    case 23:
        hbErrorMsg(0x75b, file08973c14, msg08973c14);
        break;
    }
}

extern const CHBTraceInfo trace0881a774 __asm__("d_09cfc728");
extern const char *const names0881a774[] __asm__("d_096570c8");
extern const char fmt0881a774[] __asm__("s_0965684c");
extern const char file0881a774[] __asm__("s_09656800");
extern const char msg0881a774[] __asm__("s_09656824");

class Fsm0881a774 {
public:
    void exitState(int s) __asm__("FUN_0881a774");

private:
    char m_0[36];
    int m_sub[32];
};

void Fsm0881a774::exitState(int s)
{
    CHBTrace trace(&trace0881a774);
    if (m_sub[s] != 31)
        exitState(m_sub[s]);
    trace.info(fmt0881a774, names0881a774[s]);
    switch (s) {
    case 0:
        m_sub[0] = 1;
        break;
    case 6:
        m_sub[6] = 7;
        break;
    case 8: {
        register char *p __asm__("r2") = (char *)this;
        __asm__ volatile("add #68,%0" : "+r"(p));
        *(int *)p = 9;
        break;
    }
    case 10: {
        register char *p __asm__("r2") = (char *)this;
        __asm__ volatile("add #76,%0" : "+r"(p));
        *(int *)p = 11;
        break;
    }
    case 13: {
        register char *p __asm__("r2") = (char *)this;
        __asm__ volatile("add #88,%0" : "+r"(p));
        *(int *)p = 16;
        break;
    }
    case 31:
        hbErrorMsg(0xe26, file0881a774, msg0881a774);
        break;
    }
}
