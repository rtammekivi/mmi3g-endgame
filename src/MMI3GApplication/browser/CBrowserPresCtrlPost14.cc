/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceInfo9cfc2e4 __asm__("d_09cfc2e4");
extern const char text965408c[] __asm__("s_0965408c");
extern const char text96540a8[] __asm__("s_096540a8");
extern const char text96540c8[] __asm__("s_096540c8");
extern const char text96540e4[] __asm__("s_096540e4");
extern const char text9654140[] __asm__("s_09654140");
extern const char text9654158[] __asm__("s_09654158");

class CBrowserPresCtrlPost {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void call5(const CHBString &a);
    virtual void call6(const CHBString &a);
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual void p11();
    virtual void p12();
    virtual void p13();
    virtual void p14();
    virtual void p15();
    virtual void p16();
    virtual void p17();
    virtual void p18();
    virtual void p19();
    virtual void p20();
    virtual void p21();
    virtual void p22();
    virtual void p23();
    virtual void p24();
    virtual void p25();
    virtual void p26();
    virtual void p27();
    virtual void p28();
    virtual void p29();
    virtual void p30();
    virtual void p31();
    virtual void call32(const int &a, const int &b);
    int conv(int x) __asm__("FUN_08811b0c");
    void f08816da0(const int *p) __asm__("FUN_08816da0");
    void f08816e24(const int *p) __asm__("FUN_08816e24");
    void f08816ea8(const int *p) __asm__("FUN_08816ea8");
    void f08816f2c(const int *p) __asm__("FUN_08816f2c");
    void f0881707c(const CHBString &a) __asm__("FUN_0881707c");
    void f088170f4(const CHBString &a) __asm__("FUN_088170f4");
};

void CBrowserPresCtrlPost::f08816da0(const int *p)
{
    CHBTrace trace(&traceInfo9cfc2e4);
    trace.info(text965408c, *p);
    call32(0, conv(*p));
}

void CBrowserPresCtrlPost::f08816e24(const int *p)
{
    CHBTrace trace(&traceInfo9cfc2e4);
    trace.info(text96540a8, *p);
    call32(1, conv(*p));
}

void CBrowserPresCtrlPost::f08816ea8(const int *p)
{
    CHBTrace trace(&traceInfo9cfc2e4);
    trace.info(text96540c8, *p);
    call32(3, conv(*p));
}

void CBrowserPresCtrlPost::f08816f2c(const int *p)
{
    CHBTrace trace(&traceInfo9cfc2e4);
    trace.info(text96540e4, *p);
    call32(4, conv(*p));
}

void CBrowserPresCtrlPost::f0881707c(const CHBString &a)
{
    CHBTrace trace(&traceInfo9cfc2e4);
    if (trace.isEnabled(64))
        trace.debug(text9654140, a.c_str());
    call5(a);
}

void CBrowserPresCtrlPost::f088170f4(const CHBString &a)
{
    CHBTrace trace(&traceInfo9cfc2e4);
    if (trace.isEnabled(64))
        trace.debug(text9654158, a.c_str());
    call6(a);
}

extern const char file96524d0[] __asm__("s_096524d0");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

int CBrowserPresCtrlPost::conv(int x)
{
    if ((unsigned)x > 1)
        hbAssertFailed(416, file96524d0);
    return x != 0;
}
extern const CHBTraceInfo traceInfo9cfc614 __asm__("d_09cfc614");
extern const CHBTraceInfo traceInfo9cfc638 __asm__("d_09cfc638");
extern const char text9652ca0[] __asm__("s_09652ca0");
int getValue(void *p) __asm__("FUN_0881f348");
void sendInt(void *self, const int &v) __asm__("FUN_0913d568");

class CBrowserPresCtrlSend {
public:
    void f08813350() __asm__("FUN_08813350");
    void f0881310c() __asm__("FUN_0881310c");

private:
    char m_pad[1080];
    char m_438[1];
};

void CBrowserPresCtrlSend::f08813350()
{
    CHBTrace trace(&traceInfo9cfc614);
    sendInt(this, 0);
}

void CBrowserPresCtrlSend::f0881310c()
{
    CHBTrace trace(&traceInfo9cfc638);
    if (trace.isEnabled(64))
        trace.debug(text9652ca0, getValue(m_438));
    sendInt(this, 1);
}

extern const CHBTraceInfo traceInfo9cfc3d4 __asm__("d_09cfc3d4");
extern const CHBTraceInfo traceInfo9cfc3e0 __asm__("d_09cfc3e0");
extern const CHBTraceInfo traceInfo9cfc494 __asm__("d_09cfc494");
extern const char text9652998[] __asm__("s_09652998");
extern const char text96529a0[] __asm__("s_096529a0");
extern const char text9653b34[] __asm__("s_09653b34");
extern const char text9653af8[] __asm__("s_09653af8");
int getValue(void *p) __asm__("FUN_0881f348");
void call1e4e0(void *o, int a, int b) __asm__("FUN_0881e4e0");
void call94afc(void *o, int a, int b) __asm__("FUN_08094afc");

class CBrowserPresCtrlB {
public:
    void f08815eb0(const int *a) __asm__("FUN_08815eb0");
    void f08815e34(int unused, const int &b, const CHBString &a) __asm__("FUN_08815e34");
    void f088147d0() __asm__("FUN_088147d0");

private:
    char m_pad0[456];
    char m_1c8[1];
    char m_pad1c9[479];
    int m_3a8;
    char m_pad3ac[140];
    char m_438[1];
    char m_pad439[175];
    char m_4e8[1];
    char m_pad4e9[15];
    int m_4f8;
};

void CBrowserPresCtrlB::f08815eb0(const int *a)
{
    CHBTrace trace(&traceInfo9cfc3d4);
    if (trace.isEnabled(64))
        trace.debug(text9653b34, getValue(m_438), *a ? text9652998 : text96529a0);
}

void CBrowserPresCtrlB::f08815e34(int unused, const int &b, const CHBString &a)
{
    CHBTrace trace(&traceInfo9cfc3e0);
    if (trace.isEnabled(64))
    {
        int value = getValue(m_438);
        trace.debug(text9653af8, value, b, a.c_str());
    }
}

void CBrowserPresCtrlB::f088147d0()
{
    CHBTrace trace(&traceInfo9cfc494);
    register int one __asm__("r6") = 1;
    if (m_3a8 == 0)
        call1e4e0(m_1c8, 8, one);
    else
        call94afc(m_4e8, m_4f8, one);
}

extern const CHBTraceInfo traceInfo9cfc5f0 __asm__("d_09cfc5f0");
extern const CHBTraceInfo traceInfo9cfc428 __asm__("d_09cfc428");
extern const char text9653930[] __asm__("s_09653930");
extern const char text96539e8[] __asm__("s_096539e8");
int getValue(void *p) __asm__("FUN_0881f348");
void call14abc(void *o, CHBString s) __asm__("FUN_08814abc");
void callda24(void *o) __asm__("FUN_0881da24");

class CBrowserPresCtrlC {
public:
    void f088157e0() __asm__("FUN_088157e0");
    void f08815a9c() __asm__("FUN_08815a9c");

private:
    char m_pad0[456];
    char m_1c8[1];
    char m_pad1c9[375];
    CHBString m_340;
    char m_pad344[244];
    char m_438[1];
    char m_pad439[11];
    CHBString m_444;
    char m_pad448[28];
    CHBString m_464;
};

void CBrowserPresCtrlC::f088157e0()
{
    CHBTrace trace(&traceInfo9cfc5f0);
    if (trace.isEnabled(64))
    {
        int value = getValue(m_438);
        trace.debug(text9653930, value, m_464.c_str());
    }
    call14abc(this, m_464);
}

void CBrowserPresCtrlC::f08815a9c()
{
    CHBTrace trace(&traceInfo9cfc428);
    if (trace.isEnabled(64))
    {
        int value = getValue(m_438);
        trace.debug(text96539e8, value, m_340.c_str());
    }
    m_444 = m_340;
    callda24(m_1c8);
}

extern const CHBTraceInfo traceInfo9cfc68c __asm__("d_09cfc68c");
extern const CHBTraceInfo traceInfo9cfc674 __asm__("d_09cfc674");
extern const char text9652738[] __asm__("s_09652738");
extern const char text96526f0[] __asm__("s_096526f0");
int findIndex(void *o) __asm__("FUN_08820f6c");
CHBString fallback(void *o, int a) __asm__("FUN_088216e0");
void *current(void *o) __asm__("FUN_088225c4");
CHBString nameOf(void *o) __asm__("FUN_0881f864");
CHBString nameOf2(void *o) __asm__("FUN_0881f8ac");

class CBrowserPresCtrlD {
public:
    CHBString f08812188() __asm__("FUN_08812188");
    CHBString f088123a0() __asm__("FUN_088123a0");

private:
    char m_pad[948];
    char m_3b4[1];
};

CHBString CBrowserPresCtrlD::f08812188()
{
    CHBTrace trace(&traceInfo9cfc68c);
    if (findIndex(m_3b4) == -1) {
        trace.warning(text9652738);
        return fallback(m_3b4, 0);
    }
    return nameOf(current(m_3b4));
}

CHBString CBrowserPresCtrlD::f088123a0()
{
    CHBTrace trace(&traceInfo9cfc674);
    if (findIndex(m_3b4) == -1) {
        trace.warning(text9652738);
        return CHBString(text96526f0);
    }
    return nameOf2(current(m_3b4));
}
extern const CHBTraceInfo traceInfo9cfc584 __asm__("d_09cfc584");
extern const CHBTraceInfo traceInfo9cfc578 __asm__("d_09cfc578");
extern const char text9652ea0[] __asm__("s_09652ea0");
extern const char text9652eb8[] __asm__("s_09652eb8");
int getValue(void *p) __asm__("FUN_0881f348");
void call1189c(void *o, int a) __asm__("FUN_0881189c");
void call11904(void *o, int a) __asm__("FUN_08811904");

class CBrowserPresCtrlF {
public:
    void f088139f4(const unsigned *n) __asm__("FUN_088139f4");
    void f08813ab8(const unsigned *n) __asm__("FUN_08813ab8");

private:
    char m_pad0[204];
    char m_cc[1];
    char m_padcd[463];
    int m_29c;
    char m_pad2a0[484];
    int m_484;
};

void CBrowserPresCtrlF::f088139f4(const unsigned *n)
{
    CHBTrace trace(&traceInfo9cfc584);
    if (trace.isEnabled(64))
        trace.debug(text9652ea0, getValue((char *)this + 0x438));
    for (unsigned i = 0; i < *n; i++) {
        if (m_484)
            call1189c(m_cc, m_29c);
        else
            call11904(m_cc, m_29c);
    }
}

void CBrowserPresCtrlF::f08813ab8(const unsigned *n)
{
    CHBTrace trace(&traceInfo9cfc578);
    if (trace.isEnabled(64))
        trace.debug(text9652eb8, getValue((char *)this + 0x438));
    for (unsigned i = 0; i < *n; i++) {
        if (m_484)
            call11904(m_cc, m_29c);
        else
            call1189c(m_cc, m_29c);
    }
}
extern const CHBTraceInfo traceInfo9cfc338 __asm__("d_09cfc338");
extern const CHBTraceInfo traceInfo9cfc3ec __asm__("d_09cfc3ec");
extern const char text9653d80[] __asm__("s_09653d80");
extern const char text9653db0[] __asm__("s_09653db0");
extern const char text9653aac[] __asm__("s_09653aac");
extern const char text9653ac8[] __asm__("s_09653ac8");
int getValue(void *p) __asm__("FUN_0881f348");
void call1d0a0(void *o) __asm__("FUN_0881d0a0");

class CBrowserPresCtrlG {
public:
    void f0881663c(int flag) __asm__("FUN_0881663c");
    void f08815d88() __asm__("FUN_08815d88");

private:
    char m_pad0[456];
    char m_1c8[1];
    char m_pad1c9[179];
    struct Sub {
        char m_pad[56];
        int m_38;
        int m_3c;
    } m_27c;
    char m_pad284[380];
    char m_438[1];
};

void CBrowserPresCtrlG::f0881663c(int flag)
{
    CHBTrace trace(&traceInfo9cfc338);
    if (flag == 0)
        trace.error(text9653d80, getValue(m_438));
    else if (trace.isEnabled(64))
        trace.debug(text9653db0, getValue(m_438));
}

void CBrowserPresCtrlG::f08815d88()
{
    CHBTrace trace(&traceInfo9cfc3ec);
    if (trace.isEnabled(64))
        trace.debug(text9653aac, getValue(m_438));
    int v = m_27c.m_38;
    if (v == 1) {
        trace.info(text9653ac8);
        m_27c.m_3c = v;
        return;
    }
    call1d0a0(m_1c8);
}
