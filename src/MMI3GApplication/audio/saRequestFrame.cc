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

extern const CHBTraceInfo t0908fad8 __asm__("d_09d7e610");
extern const char file0908fad8[] __asm__("d_0998f4a8");
extern const char msg0908fad8[] __asm__("d_0999145c");
extern const char on0908fad8[] __asm__("d_09991450");
extern const char off0908fad8[] __asm__("d_09991454");

struct M0908fad8 {
    void init() __asm__("FUN_0908e434");
    void fini() __asm__("FUN_0908e508");
    void send() __asm__("FUN_0908efb8");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[868];
};
struct L0908fad8 {
    SARequestTrace trace;
    M0908fad8 m;
};
struct C0908fad8 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_0908fad8");
};

void C0908fad8::f(const SARequestParam *p, int flag)
{
    L0908fad8 l;
    l.trace.init(&t0908fad8);
    if (!p)
        hbAssertFailed(226, file0908fad8);
    int value = p->m_0;
    l.trace.info(msg0908fad8, name(), value, flag ? on0908fad8 : off0908fad8);
    M0908fad8 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t09098b4c __asm__("d_09d7e7f0");
extern const char file09098b4c[] __asm__("d_09993ca8");
extern const char msg09098b4c[] __asm__("d_09995560");
extern const char on09098b4c[] __asm__("d_09995554");
extern const char off09098b4c[] __asm__("d_09995558");

struct M09098b4c {
    void init() __asm__("FUN_09095388");
    void fini() __asm__("FUN_090953fc");
    void send() __asm__("FUN_09098620");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[92];
};
struct L09098b4c {
    SARequestTrace trace;
    M09098b4c m;
};
struct C09098b4c {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_09098b4c");
};

void C09098b4c::f(const SARequestParam *p, int flag)
{
    L09098b4c l;
    l.trace.init(&t09098b4c);
    if (!p)
        hbAssertFailed(215, file09098b4c);
    int value = p->m_0;
    l.trace.info(msg09098b4c, name(), value, flag ? on09098b4c : off09098b4c);
    M09098b4c &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t0909b678 __asm__("d_09d7e890");
extern const char file0909b678[] __asm__("d_09995930");
extern const char msg0909b678[] __asm__("d_099968f4");
extern const char on0909b678[] __asm__("d_099968e8");
extern const char off0909b678[] __asm__("d_099968ec");

struct M0909b678 {
    void init() __asm__("FUN_090994c8");
    void fini() __asm__("FUN_0909950c");
    void send() __asm__("FUN_0909b2b0");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[76];
};
struct L0909b678 {
    SARequestTrace trace;
    M0909b678 m;
};
struct C0909b678 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_0909b678");
};

void C0909b678::f(const SARequestParam *p, int flag)
{
    L0909b678 l;
    l.trace.init(&t0909b678);
    if (!p)
        hbAssertFailed(196, file0909b678);
    int value = p->m_0;
    l.trace.info(msg0909b678, name(), value, flag ? on0909b678 : off0909b678);
    M0909b678 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t090a4598 __asm__("d_09d7e9d0");
extern const char file090a4598[] __asm__("d_09997aa4");
extern const char msg090a4598[] __asm__("d_0999ab1c");
extern const char on090a4598[] __asm__("d_0999ab10");
extern const char off090a4598[] __asm__("d_0999ab14");

struct M090a4598 {
    void init() __asm__("FUN_0909e40c");
    void fini() __asm__("FUN_0909e424");
    void send() __asm__("FUN_090a3764");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[252];
};
struct L090a4598 {
    SARequestTrace trace;
    M090a4598 m;
};
struct C090a4598 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090a4598");
};

void C090a4598::f(const SARequestParam *p, int flag)
{
    L090a4598 l;
    l.trace.init(&t090a4598);
    if (!p)
        hbAssertFailed(293, file090a4598);
    int value = p->m_0;
    l.trace.info(msg090a4598, name(), value, flag ? on090a4598 : off090a4598);
    M090a4598 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t090a991c __asm__("d_09d7ea70");
extern const char file090a991c[] __asm__("d_0999af04");
extern const char msg090a991c[] __asm__("d_0999d5e0");
extern const char on090a991c[] __asm__("d_0999d5d4");
extern const char off090a991c[] __asm__("d_0999d5d8");

struct M090a991c {
    void init() __asm__("FUN_090a5258");
    void fini() __asm__("FUN_090a5284");
    void send() __asm__("FUN_090a9374");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[112];
};
struct L090a991c {
    SARequestTrace trace;
    M090a991c m;
};
struct C090a991c {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090a991c");
};

void C090a991c::f(const SARequestParam *p, int flag)
{
    L090a991c l;
    l.trace.init(&t090a991c);
    if (!p)
        hbAssertFailed(259, file090a991c);
    int value = p->m_0;
    l.trace.info(msg090a991c, name(), value, flag ? on090a991c : off090a991c);
    M090a991c &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t090b1120 __asm__("d_09d7ebb0");
extern const char file090b1120[] __asm__("d_0999f574");
extern const char msg090b1120[] __asm__("d_099a0bd4");
extern const char on090b1120[] __asm__("d_099a0bc8");
extern const char off090b1120[] __asm__("d_099a0bcc");

struct M090b1120 {
    void init() __asm__("FUN_090ad66c");
    void fini() __asm__("FUN_090ad6e0");
    void send() __asm__("FUN_090b0c14");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[200];
};
struct L090b1120 {
    SARequestTrace trace;
    M090b1120 m;
};
struct C090b1120 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090b1120");
};

void C090b1120::f(const SARequestParam *p, int flag)
{
    L090b1120 l;
    l.trace.init(&t090b1120);
    if (!p)
        hbAssertFailed(219, file090b1120);
    int value = p->m_0;
    l.trace.info(msg090b1120, name(), value, flag ? on090b1120 : off090b1120);
    M090b1120 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t090c0be0 __asm__("d_09d7eed0");
extern const char file090c0be0[] __asm__("d_099a72dc");
extern const char msg090c0be0[] __asm__("d_099a87fc");
extern const char on090c0be0[] __asm__("d_099a87f0");
extern const char off090c0be0[] __asm__("d_099a87f4");

struct M090c0be0 {
    void init() __asm__("FUN_090bd814");
    void fini() __asm__("FUN_090bd82c");
    void send() __asm__("FUN_090c05e0");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[76];
};
struct L090c0be0 {
    SARequestTrace trace;
    M090c0be0 m;
};
struct C090c0be0 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090c0be0");
};

void C090c0be0::f(const SARequestParam *p, int flag)
{
    L090c0be0 l;
    l.trace.init(&t090c0be0);
    if (!p)
        hbAssertFailed(217, file090c0be0);
    int value = p->m_0;
    l.trace.info(msg090c0be0, name(), value, flag ? on090c0be0 : off090c0be0);
    M090c0be0 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t090c37e4 __asm__("d_09d7ef70");
extern const char file090c37e4[] __asm__("d_099a8bb0");
extern const char msg090c37e4[] __asm__("d_099a9964");
extern const char on090c37e4[] __asm__("d_099a9958");
extern const char off090c37e4[] __asm__("d_099a995c");

struct M090c37e4 {
    void init() __asm__("FUN_090c2f20");
    void fini() __asm__("FUN_090c2fa0");
    void send() __asm__("FUN_090c3274");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[92];
};
struct L090c37e4 {
    SARequestTrace trace;
    M090c37e4 m;
};
struct C090c37e4 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090c37e4");
};

void C090c37e4::f(const SARequestParam *p, int flag)
{
    L090c37e4 l;
    l.trace.init(&t090c37e4);
    if (!p)
        hbAssertFailed(187, file090c37e4);
    int value = p->m_0;
    l.trace.info(msg090c37e4, name(), value, flag ? on090c37e4 : off090c37e4);
    M090c37e4 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t090c8718 __asm__("d_09d7f0b0");
extern const char file090c8718[] __asm__("d_099aab64");
extern const char msg090c8718[] __asm__("d_099abc94");
extern const char on090c8718[] __asm__("d_099abc88");
extern const char off090c8718[] __asm__("d_099abc8c");

struct M090c8718 {
    void init() __asm__("FUN_090c7958");
    void fini() __asm__("FUN_090c7984");
    void send() __asm__("FUN_090c7db8");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[172];
};
struct L090c8718 {
    SARequestTrace trace;
    M090c8718 m;
};
struct C090c8718 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090c8718");
};

void C090c8718::f(const SARequestParam *p, int flag)
{
    L090c8718 l;
    l.trace.init(&t090c8718);
    if (!p)
        hbAssertFailed(182, file090c8718);
    int value = p->m_0;
    l.trace.info(msg090c8718, name(), value, flag ? on090c8718 : off090c8718);
    M090c8718 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t090cae24 __asm__("d_09d7f150");
extern const char file090cae24[] __asm__("d_099ac0d4");
extern const char msg090cae24[] __asm__("d_099acf94");
extern const char on090cae24[] __asm__("d_099acf88");
extern const char off090cae24[] __asm__("d_099acf8c");

struct M090cae24 {
    void init() __asm__("FUN_090c8ff4");
    void fini() __asm__("FUN_090c9020");
    void send() __asm__("FUN_090ca5f4");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[84];
};
struct L090cae24 {
    SARequestTrace trace;
    M090cae24 m;
};
struct C090cae24 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090cae24");
};

void C090cae24::f(const SARequestParam *p, int flag)
{
    L090cae24 l;
    l.trace.init(&t090cae24);
    if (!p)
        hbAssertFailed(176, file090cae24);
    int value = p->m_0;
    l.trace.info(msg090cae24, name(), value, flag ? on090cae24 : off090cae24);
    M090cae24 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t090d1a68 __asm__("d_09d7f290");
extern const char file090d1a68[] __asm__("d_099adcf4");
extern const char msg090d1a68[] __asm__("d_099afaf0");
extern const char on090d1a68[] __asm__("d_099afae4");
extern const char off090d1a68[] __asm__("d_099afae8");

struct M090d1a68 {
    void init() __asm__("FUN_090cfaf0");
    void fini() __asm__("FUN_090cfb1c");
    void send() __asm__("FUN_090d10a8");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[208];
};
struct L090d1a68 {
    SARequestTrace trace;
    M090d1a68 m;
};
struct C090d1a68 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090d1a68");
};

void C090d1a68::f(const SARequestParam *p, int flag)
{
    L090d1a68 l;
    l.trace.init(&t090d1a68);
    if (!p)
        hbAssertFailed(250, file090d1a68);
    int value = p->m_0;
    l.trace.info(msg090d1a68, name(), value, flag ? on090d1a68 : off090d1a68);
    M090d1a68 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t090d565c __asm__("d_09d7f330");
extern const char file090d565c[] __asm__("d_099afe88");
extern const char msg090d565c[] __asm__("d_099b1318");
extern const char on090d565c[] __asm__("d_099b130c");
extern const char off090d565c[] __asm__("d_099b1310");

struct M090d565c {
    void init() __asm__("FUN_090d422c");
    void fini() __asm__("FUN_090d4258");
    void send() __asm__("FUN_090d5088");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[148];
};
struct L090d565c {
    SARequestTrace trace;
    M090d565c m;
};
struct C090d565c {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090d565c");
};

void C090d565c::f(const SARequestParam *p, int flag)
{
    L090d565c l;
    l.trace.init(&t090d565c);
    if (!p)
        hbAssertFailed(215, file090d565c);
    int value = p->m_0;
    l.trace.info(msg090d565c, name(), value, flag ? on090d565c : off090d565c);
    M090d565c &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t090e75dc __asm__("d_09d7f470");
extern const char file090e75dc[] __asm__("d_099b22c8");
extern const char msg090e75dc[] __asm__("d_099b8708");
extern const char on090e75dc[] __asm__("d_099b86fc");
extern const char off090e75dc[] __asm__("d_099b8700");

struct M090e75dc {
    void init() __asm__("FUN_090e3e6c");
    void fini() __asm__("FUN_090e4104");
    void send() __asm__("FUN_090e55cc");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[2520];
};
struct L090e75dc {
    SARequestTrace trace;
    M090e75dc m;
};
struct C090e75dc {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090e75dc");
};

void C090e75dc::f(const SARequestParam *p, int flag)
{
    L090e75dc l;
    l.trace.init(&t090e75dc);
    if (!p)
        hbAssertFailed(413, file090e75dc);
    int value = p->m_0;
    l.trace.info(msg090e75dc, name(), value, flag ? on090e75dc : off090e75dc);
    M090e75dc &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t090e9ff8 __asm__("d_09d7f5b0");
extern const char file090e9ff8[] __asm__("d_099b9518");
extern const char msg090e9ff8[] __asm__("d_099b9a14");
extern const char on090e9ff8[] __asm__("d_099b9a08");
extern const char off090e9ff8[] __asm__("d_099b9a0c");

struct M090e9ff8 {
    void init() __asm__("FUN_090e9404");
    void fini() __asm__("FUN_090e941c");
    void send() __asm__("FUN_090e9edc");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[4];
};
struct L090e9ff8 {
    SARequestTrace trace;
    M090e9ff8 m;
};
struct C090e9ff8 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090e9ff8");
};

void C090e9ff8::f(const SARequestParam *p, int flag)
{
    L090e9ff8 l;
    l.trace.init(&t090e9ff8);
    if (!p)
        hbAssertFailed(153, file090e9ff8);
    int value = p->m_0;
    l.trace.info(msg090e9ff8, name(), value, flag ? on090e9ff8 : off090e9ff8);
    M090e9ff8 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t090ed71c __asm__("d_09d7f650");
extern const char file090ed71c[] __asm__("d_099b9dd0");
extern const char msg090ed71c[] __asm__("d_099bb05c");
extern const char on090ed71c[] __asm__("d_099bb050");
extern const char off090ed71c[] __asm__("d_099bb054");

struct M090ed71c {
    void init() __asm__("FUN_090ebe28");
    void fini() __asm__("FUN_090ebe84");
    void send() __asm__("FUN_090ecb8c");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[248];
};
struct L090ed71c {
    SARequestTrace trace;
    M090ed71c m;
};
struct C090ed71c {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090ed71c");
};

void C090ed71c::f(const SARequestParam *p, int flag)
{
    L090ed71c l;
    l.trace.init(&t090ed71c);
    if (!p)
        hbAssertFailed(191, file090ed71c);
    int value = p->m_0;
    l.trace.info(msg090ed71c, name(), value, flag ? on090ed71c : off090ed71c);
    M090ed71c &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t090f1d24 __asm__("d_09d7f790");
extern const char file090f1d24[] __asm__("d_099bbe34");
extern const char msg090f1d24[] __asm__("d_099bd340");
extern const char on090f1d24[] __asm__("d_099bd334");
extern const char off090f1d24[] __asm__("d_099bd338");

struct M090f1d24 {
    void init() __asm__("FUN_090f0ae4");
    void fini() __asm__("FUN_090f0b1c");
    void send() __asm__("FUN_090f1910");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[72];
};
struct L090f1d24 {
    SARequestTrace trace;
    M090f1d24 m;
};
struct C090f1d24 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090f1d24");
};

void C090f1d24::f(const SARequestParam *p, int flag)
{
    L090f1d24 l;
    l.trace.init(&t090f1d24);
    if (!p)
        hbAssertFailed(204, file090f1d24);
    int value = p->m_0;
    l.trace.info(msg090f1d24, name(), value, flag ? on090f1d24 : off090f1d24);
    M090f1d24 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t090f75e4 __asm__("d_09d7f8d0");
extern const char file090f75e4[] __asm__("d_099be644");
extern const char msg090f75e4[] __asm__("d_099bf6b0");
extern const char on090f75e4[] __asm__("d_099bf6a4");
extern const char off090f75e4[] __asm__("d_099bf6a8");

struct M090f75e4 {
    void init() __asm__("FUN_090f4d48");
    void fini() __asm__("FUN_090f4d80");
    void send() __asm__("FUN_090f7198");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[64];
};
struct L090f75e4 {
    SARequestTrace trace;
    M090f75e4 m;
};
struct C090f75e4 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090f75e4");
};

void C090f75e4::f(const SARequestParam *p, int flag)
{
    L090f75e4 l;
    l.trace.init(&t090f75e4);
    if (!p)
        hbAssertFailed(194, file090f75e4);
    int value = p->m_0;
    l.trace.info(msg090f75e4, name(), value, flag ? on090f75e4 : off090f75e4);
    M090f75e4 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t090fd4b4 __asm__("d_09d7f970");
extern const char file090fd4b4[] __asm__("d_099bfa28");
extern const char msg090fd4b4[] __asm__("d_099c1bd0");
extern const char on090fd4b4[] __asm__("d_099c1bc4");
extern const char off090fd4b4[] __asm__("d_099c1bc8");

struct M090fd4b4 {
    void init() __asm__("FUN_090f813c");
    void fini() __asm__("FUN_090f8170");
    void send() __asm__("FUN_090fc32c");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[272];
};
struct L090fd4b4 {
    SARequestTrace trace;
    M090fd4b4 m;
};
struct C090fd4b4 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090fd4b4");
};

void C090fd4b4::f(const SARequestParam *p, int flag)
{
    L090fd4b4 l;
    l.trace.init(&t090fd4b4);
    if (!p)
        hbAssertFailed(253, file090fd4b4);
    int value = p->m_0;
    l.trace.info(msg090fd4b4, name(), value, flag ? on090fd4b4 : off090fd4b4);
    M090fd4b4 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t090fed44 __asm__("d_09d7fa10");
extern const char file090fed44[] __asm__("d_099c1f68");
extern const char msg090fed44[] __asm__("d_099c25cc");
extern const char on090fed44[] __asm__("d_099c25c0");
extern const char off090fed44[] __asm__("d_099c25c4");

struct M090fed44 {
    void init() __asm__("FUN_090fdd8c");
    void fini() __asm__("FUN_090fddb8");
    void send() __asm__("FUN_090febf8");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[8];
};
struct L090fed44 {
    SARequestTrace trace;
    M090fed44 m;
};
struct C090fed44 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090fed44");
};

void C090fed44::f(const SARequestParam *p, int flag)
{
    L090fed44 l;
    l.trace.init(&t090fed44);
    if (!p)
        hbAssertFailed(168, file090fed44);
    int value = p->m_0;
    l.trace.info(msg090fed44, name(), value, flag ? on090fed44 : off090fed44);
    M090fed44 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t09105394 __asm__("d_09d7fbf0");
extern const char file09105394[] __asm__("d_099c4dd0");
extern const char msg09105394[] __asm__("d_099c56f4");
extern const char on09105394[] __asm__("d_099c56e8");
extern const char off09105394[] __asm__("d_099c56ec");

struct M09105394 {
    void init() __asm__("FUN_09103e74");
    void fini() __asm__("FUN_09103e8c");
    void send() __asm__("FUN_091051f0");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[16];
};
struct L09105394 {
    SARequestTrace trace;
    M09105394 m;
};
struct C09105394 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_09105394");
};

void C09105394::f(const SARequestParam *p, int flag)
{
    L09105394 l;
    l.trace.init(&t09105394);
    if (!p)
        hbAssertFailed(163, file09105394);
    int value = p->m_0;
    l.trace.info(msg09105394, name(), value, flag ? on09105394 : off09105394);
    M09105394 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t09107498 __asm__("d_09d7fc90");
extern const char file09107498[] __asm__("d_099c5adc");
extern const char msg09107498[] __asm__("d_099c650c");
extern const char on09107498[] __asm__("d_099c6500");
extern const char off09107498[] __asm__("d_099c6504");

struct M09107498 {
    void init() __asm__("FUN_09105ce4");
    void fini() __asm__("FUN_09105d10");
    void send() __asm__("FUN_091072f8");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[16];
};
struct L09107498 {
    SARequestTrace trace;
    M09107498 m;
};
struct C09107498 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_09107498");
};

void C09107498::f(const SARequestParam *p, int flag)
{
    L09107498 l;
    l.trace.init(&t09107498);
    if (!p)
        hbAssertFailed(176, file09107498);
    int value = p->m_0;
    l.trace.info(msg09107498, name(), value, flag ? on09107498 : off09107498);
    M09107498 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t0910c2a4 __asm__("d_09d7fd30");
extern const char file0910c2a4[] __asm__("d_099c68f8");
extern const char msg0910c2a4[] __asm__("d_099c8b1c");
extern const char on0910c2a4[] __asm__("d_099c8b10");
extern const char off0910c2a4[] __asm__("d_099c8b14");

struct M0910c2a4 {
    void init() __asm__("FUN_0910a350");
    void fini() __asm__("FUN_0910a3e0");
    void send() __asm__("FUN_0910b9d4");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[160];
};
struct L0910c2a4 {
    SARequestTrace trace;
    M0910c2a4 m;
};
struct C0910c2a4 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_0910c2a4");
};

void C0910c2a4::f(const SARequestParam *p, int flag)
{
    L0910c2a4 l;
    l.trace.init(&t0910c2a4);
    if (!p)
        hbAssertFailed(237, file0910c2a4);
    int value = p->m_0;
    l.trace.info(msg0910c2a4, name(), value, flag ? on0910c2a4 : off0910c2a4);
    M0910c2a4 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t09111f7c __asm__("d_09d7fdd0");
extern const char file09111f7c[] __asm__("d_099c8f24");
extern const char msg09111f7c[] __asm__("d_099cb0fc");
extern const char on09111f7c[] __asm__("d_099cb0f0");
extern const char off09111f7c[] __asm__("d_099cb0f4");

struct M09111f7c {
    void init() __asm__("FUN_0910fcb8");
    void fini() __asm__("FUN_0910fd30");
    void send() __asm__("FUN_091116f0");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[160];
};
struct L09111f7c {
    SARequestTrace trace;
    M09111f7c m;
};
struct C09111f7c {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_09111f7c");
};

void C09111f7c::f(const SARequestParam *p, int flag)
{
    L09111f7c l;
    l.trace.init(&t09111f7c);
    if (!p)
        hbAssertFailed(248, file09111f7c);
    int value = p->m_0;
    l.trace.info(msg09111f7c, name(), value, flag ? on09111f7c : off09111f7c);
    M09111f7c &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t09116c18 __asm__("d_09d7ff10");
extern const char file09116c18[] __asm__("d_099cc09c");
extern const char msg09116c18[] __asm__("d_099ccef0");
extern const char on09116c18[] __asm__("d_099ccee4");
extern const char off09116c18[] __asm__("d_099ccee8");

struct M09116c18 {
    void init() __asm__("FUN_0911494c");
    void fini() __asm__("FUN_09114984");
    void send() __asm__("FUN_091168e8");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[44];
};
struct L09116c18 {
    SARequestTrace trace;
    M09116c18 m;
};
struct C09116c18 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_09116c18");
};

void C09116c18::f(const SARequestParam *p, int flag)
{
    L09116c18 l;
    l.trace.init(&t09116c18);
    if (!p)
        hbAssertFailed(200, file09116c18);
    int value = p->m_0;
    l.trace.info(msg09116c18, name(), value, flag ? on09116c18 : off09116c18);
    M09116c18 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t0911cd84 __asm__("d_09d80050");
extern const char file0911cd84[] __asm__("d_099cdd18");
extern const char msg0911cd84[] __asm__("d_099cf664");
extern const char on0911cd84[] __asm__("d_099cf658");
extern const char off0911cd84[] __asm__("d_099cf65c");

struct M0911cd84 {
    void init() __asm__("FUN_0911b2e8");
    void fini() __asm__("FUN_0911b300");
    void send() __asm__("FUN_0911c710");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[104];
};
struct L0911cd84 {
    SARequestTrace trace;
    M0911cd84 m;
};
struct C0911cd84 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_0911cd84");
};

void C0911cd84::f(const SARequestParam *p, int flag)
{
    L0911cd84 l;
    l.trace.init(&t0911cd84);
    if (!p)
        hbAssertFailed(234, file0911cd84);
    int value = p->m_0;
    l.trace.info(msg0911cd84, name(), value, flag ? on0911cd84 : off0911cd84);
    M0911cd84 &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

extern const CHBTraceInfo t0911f9fc __asm__("d_09d800f0");
extern const char file0911f9fc[] __asm__("d_099cfa14");
extern const char msg0911f9fc[] __asm__("d_099d092c");
extern const char on0911f9fc[] __asm__("d_099d0920");
extern const char off0911f9fc[] __asm__("d_099d0924");

struct M0911f9fc {
    void init() __asm__("FUN_0911e9ac");
    void fini() __asm__("FUN_0911e9e4");
    void send() __asm__("FUN_0911f488");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[112];
};
struct L0911f9fc {
    SARequestTrace trace;
    M0911f9fc m;
};
struct C0911f9fc {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_0911f9fc");
};

void C0911f9fc::f(const SARequestParam *p, int flag)
{
    L0911f9fc l;
    l.trace.init(&t0911f9fc);
    if (!p)
        hbAssertFailed(194, file0911f9fc);
    int value = p->m_0;
    l.trace.info(msg0911f9fc, name(), value, flag ? on0911f9fc : off0911f9fc);
    M0911f9fc &m = l.m;
    m.init();
    l.m.m_p = p;
    l.m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
    m.fini();
    l.trace.fini();
}

