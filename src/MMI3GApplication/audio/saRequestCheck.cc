/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo t090b8924 __asm__("d_09d7ed78");
extern const char msg090b8924[] __asm__("d_099a4ac4");
extern const char file090b8924[] __asm__("d_099a407c");

struct H090b8924 {
    short m_0;
    short m_code;
    int m_4;
    int m_8;
};
struct R090b8924 {
    char m_0[20];
    H090b8924 m_head;
};
struct T090b8924 {
    void put(int v) __asm__("FUN_091623f0");
};
struct C090b8924 {
    int check(const H090b8924 &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R090b8924 &p) __asm__("FUN_090b8924");
    char m_0[180];
    T090b8924 *m_stub;
};

void C090b8924::f(const R090b8924 &p)
{
    CHBTrace trace(&t090b8924);
    const H090b8924 &h = p.m_head;
    if (check(h))
        return;
    if (p.m_head.m_code == 1000) {
        trace.info(msg090b8924, name());
        if (!m_stub)
            hbAssertFailed(1194, file090b8924);
        m_stub->put(h.m_8);
    }
}

extern const CHBTraceInfo t090cbe2c __asm__("d_09d7f1d8");
extern const char msg090cbe2c[] __asm__("d_099ad7f0");
extern const char file090cbe2c[] __asm__("d_099ad404");

struct V090cbe2c {
    int m_0;
};
struct H090cbe2c {
    short m_0;
    short m_code;
    int m_4;
    V090cbe2c m_8;
    V090cbe2c m_12;
    int m_16;
};
struct R090cbe2c {
    char m_0[20];
    H090cbe2c m_head;
};
struct T090cbe2c {
    void put(const V090cbe2c &a, const V090cbe2c &b, int c) __asm__("FUN_08708268");
};
struct C090cbe2c {
    int check(const H090cbe2c &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R090cbe2c &p) __asm__("FUN_090cbe2c");
    char m_0[180];
    T090cbe2c *m_stub;
};

void C090cbe2c::f(const R090cbe2c &p)
{
    CHBTrace trace(&t090cbe2c);
    const H090cbe2c &h = p.m_head;
    if (check(h))
        return;
    if (p.m_head.m_code == 1000) {
        trace.info(msg090cbe2c, name());
        if (!m_stub)
            hbAssertFailed(507, file090cbe2c);
        m_stub->put(p.m_head.m_8, p.m_head.m_12, h.m_16);
    }
}

extern const CHBTraceInfo t090e9a1c __asm__("d_09d7f598");
extern const char msg090e9a1c[] __asm__("d_099b98fc");
extern const char file090e9a1c[] __asm__("d_099b9518");

struct V090e9a1c {
    int m_0;
};
struct H090e9a1c {
    short m_0;
    short m_code;
    int m_4;
    V090e9a1c m_8;
    V090e9a1c m_12;
};
struct R090e9a1c {
    char m_0[20];
    H090e9a1c m_head;
};
struct T090e9a1c {
    void put(const V090e9a1c &a) __asm__("FUN_091987bc");
};
struct C090e9a1c {
    int check(const H090e9a1c &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R090e9a1c &p) __asm__("FUN_090e9a1c");
    char m_0[180];
    T090e9a1c *m_stub;
};

void C090e9a1c::f(const R090e9a1c &p)
{
    CHBTrace trace(&t090e9a1c);
    if (check(p.m_head))
        return;
    if (p.m_head.m_code == 1000) {
        trace.info(msg090e9a1c, name());
        if (!m_stub)
            hbAssertFailed(380, file090e9a1c);
        m_stub->put(p.m_head.m_8);
    }
}

extern const CHBTraceInfo t09100134 __asm__("d_09d7fa98");
extern const char msg09100134[] __asm__("d_099c3068");
extern const char file09100134[] __asm__("d_099c2944");

struct V09100134 {
    int m_0;
};
struct H09100134 {
    short m_0;
    short m_code;
    int m_4;
    V09100134 m_8;
    V09100134 m_12;
};
struct R09100134 {
    char m_0[20];
    H09100134 m_head;
};
struct T09100134 {
    void put(const V09100134 &a, const V09100134 &b) __asm__("FUN_0871df08");
};
struct C09100134 {
    int check(const H09100134 &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R09100134 &p) __asm__("FUN_09100134");
    char m_0[180];
    T09100134 *m_stub;
};

void C09100134::f(const R09100134 &p)
{
    CHBTrace trace(&t09100134);
    if (check(p.m_head))
        return;
    if (p.m_head.m_code == 1000) {
        trace.info(msg09100134, name());
        if (!m_stub)
            hbAssertFailed(506, file09100134);
        m_stub->put(p.m_head.m_8, p.m_head.m_12);
    }
}

extern const CHBTraceInfo t090e84ec __asm__("d_09d7f4f8");
extern const char msg090e84ec[] __asm__("s_099b8f5c");
extern const char file090e84ec[] __asm__("s_099b8af0");

struct H090e84ec {
    short m_0;
    short m_code;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
};
struct R090e84ec {
    char m_0[20];
    H090e84ec m_head;
};
struct T090e84ec {
    void put(const int &a, const int &b, const int &c) __asm__("FUN_0919727c");
};
struct C090e84ec {
    int check(const H090e84ec &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R090e84ec &p) __asm__("FUN_090e84ec");
    char m_0[180];
    T090e84ec *m_stub;
};

void C090e84ec::f(const R090e84ec &p)
{
    CHBTrace trace(&t090e84ec);
    if (check(p.m_head))
        return;
    if (p.m_head.m_code == 1000) {
        trace.info(msg090e84ec, name());
        if (!m_stub)
            hbAssertFailed(0x184, file090e84ec);
        m_stub->put(p.m_head.m_8, p.m_head.m_12, p.m_head.m_16);
    }
}

extern const CHBTraceInfo t090eeb38 __asm__("d_09d7f6cc");
extern const char file090eeb38[] __asm__("s_099bb444");
extern const char msg090eeb38[] __asm__("s_099bb9f0");

struct Msg090eeb38 {
    short m_0;
    short m_2;
    int m_4;
    int m_8;
    void send() __asm__("FUN_090eeb18");
};
struct Req090eeb38 {
    char m_pad[36];
    short m_code;
};
struct C090eeb38 {
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int respond(const Req090eeb38 *p) __asm__("FUN_090eeb38");
};

int C090eeb38::respond(const Req090eeb38 *p)
{
    CHBTrace trace(&t090eeb38);
    if (!p)
        hbAssertFailed(0x1ab, file090eeb38);
    short code = p->m_code;
    Msg090eeb38 m;
    Msg090eeb38 *pm = &m;
    pm->m_0 = id();
    m.m_2 = code;
    if (code == 1000) goto ok;
    if (code == 1001) goto ok;
    if (code == 1002) goto ok;
    trace.error(msg090eeb38, name(), code);
    return 0;
ok:
    pm->send();
    return 1;
}
