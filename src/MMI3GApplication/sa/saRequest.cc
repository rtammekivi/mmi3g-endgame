/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-gcse -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct SARequestParam {
    int m_0;
};

struct SARequestTrace {
    void init(const CHBTraceInfo *info) __asm__("FUN_08079758");
    void fini() __asm__("FUN_0807970c");
    void info(const char *fmt, ...) __asm__("FUN_08079ddc");
    int m_0;
};

extern const CHBTraceInfo t090599c4 __asm__("d_09d7de10");
extern const char file090599c4[] __asm__("d_099869b8");
extern const char msg090599c4[] __asm__("d_09989598");
extern const char on090599c4[] __asm__("d_0998958c");
extern const char off090599c4[] __asm__("d_09989590");

struct M090599c4 {
    void init() __asm__("FUN_09056b30");
    void fini() __asm__("FUN_09056bf8");
    void send() __asm__("FUN_09058a74");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[740];
};
struct L090599c4 {
    SARequestTrace trace;
    M090599c4 m;
};
struct C090599c4 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090599c4");
};

void C090599c4::f(const SARequestParam *p, int flag)
{
    L090599c4 l;
    l.trace.init(&t090599c4);
    if (!p)
        hbAssertFailed(281, file090599c4);
    int value = p->m_0;
    l.trace.info(msg090599c4, name(), value, flag ? on090599c4 : off090599c4);
    M090599c4 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t0905c51c __asm__("d_09d7deb0");
extern const char file0905c51c[] __asm__("d_09989954");
extern const char msg0905c51c[] __asm__("d_0998a4d8");
extern const char on0905c51c[] __asm__("d_0998a4cc");
extern const char off0905c51c[] __asm__("d_0998a4d0");

struct M0905c51c {
    void init() __asm__("FUN_0905bd90");
    void fini() __asm__("FUN_0905bdc8");
    void send() __asm__("FUN_0905c0bc");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[76];
};
struct L0905c51c {
    SARequestTrace trace;
    M0905c51c m;
};
struct C0905c51c {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_0905c51c");
};

void C0905c51c::f(const SARequestParam *p, int flag)
{
    L0905c51c l;
    l.trace.init(&t0905c51c);
    if (!p)
        hbAssertFailed(184, file0905c51c);
    int value = p->m_0;
    l.trace.info(msg0905c51c, name(), value, flag ? on0905c51c : off0905c51c);
    M0905c51c &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

