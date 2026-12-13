/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-gcse -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct SARequestParam {
    int m_0;
};

extern const CHBTraceInfo t09052514 __asm__("d_09d7dd70");
extern const char file09052514[] __asm__("d_09985e18");
extern const char msg09052514[] __asm__("d_099865b8");
extern const char on09052514[] __asm__("d_099865ac");
extern const char off09052514[] __asm__("d_099865b0");

struct M09052514 {
    void send() __asm__("FUN_09052374");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[24];
};
struct C09052514 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_09052514");
};

void C09052514::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t09052514);
    if (!p)
        hbAssertFailed(157, file09052514);
    int value = p->m_0;
    trace.info(msg09052514, name(), value, flag ? on09052514 : off09052514);
    M09052514 m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

extern const CHBTraceInfo t0905db58 __asm__("d_09d7df50");
extern const char file0905db58[] __asm__("d_0998a850");
extern const char msg0905db58[] __asm__("d_0998ae24");
extern const char on0905db58[] __asm__("d_0998ae18");
extern const char off0905db58[] __asm__("d_0998ae1c");

struct M0905db58 {
    void send() __asm__("FUN_0905da5c");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[4];
};
struct C0905db58 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_0905db58");
};

void C0905db58::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t0905db58);
    if (!p)
        hbAssertFailed(166, file0905db58);
    int value = p->m_0;
    trace.info(msg0905db58, name(), value, flag ? on0905db58 : off0905db58);
    M0905db58 m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

extern const CHBTraceInfo t09092cc0 __asm__("d_09d7e6b0");
extern const char file09092cc0[] __asm__("d_09991830");
extern const char msg09092cc0[] __asm__("d_0999293c");
extern const char on09092cc0[] __asm__("d_09992930");
extern const char off09092cc0[] __asm__("d_09992934");

struct M09092cc0 {
    void send() __asm__("FUN_0909294c");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[56];
};
struct C09092cc0 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_09092cc0");
};

void C09092cc0::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t09092cc0);
    if (!p)
        hbAssertFailed(200, file09092cc0);
    int value = p->m_0;
    trace.info(msg09092cc0, name(), value, flag ? on09092cc0 : off09092cc0);
    M09092cc0 m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

extern const CHBTraceInfo t090948dc __asm__("d_09d7e750");
extern const char file090948dc[] __asm__("d_09992d0c");
extern const char msg090948dc[] __asm__("d_0999389c");
extern const char on090948dc[] __asm__("d_09993890");
extern const char off090948dc[] __asm__("d_09993894");

struct M090948dc {
    void send() __asm__("FUN_090946f8");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[24];
};
struct C090948dc {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090948dc");
};

void C090948dc::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t090948dc);
    if (!p)
        hbAssertFailed(172, file090948dc);
    int value = p->m_0;
    trace.info(msg090948dc, name(), value, flag ? on090948dc : off090948dc);
    M090948dc m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

extern const CHBTraceInfo t0909d6b0 __asm__("d_09d7e930");
extern const char file0909d6b0[] __asm__("d_09996ca4");
extern const char msg0909d6b0[] __asm__("d_099976d4");
extern const char on0909d6b0[] __asm__("d_099976c8");
extern const char off0909d6b0[] __asm__("d_099976cc");

struct M0909d6b0 {
    void send() __asm__("FUN_0909d528");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[20];
};
struct C0909d6b0 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_0909d6b0");
};

void C0909d6b0::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t0909d6b0);
    if (!p)
        hbAssertFailed(177, file0909d6b0);
    int value = p->m_0;
    trace.info(msg0909d6b0, name(), value, flag ? on0909d6b0 : off0909d6b0);
    M0909d6b0 m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

extern const CHBTraceInfo t090acb00 __asm__("d_09d7eb10");
extern const char file090acb00[] __asm__("d_0999d9c8");
extern const char msg090acb00[] __asm__("d_0999f11c");
extern const char on090acb00[] __asm__("d_0999f110");
extern const char off090acb00[] __asm__("d_0999f114");

struct M090acb00 {
    void send() __asm__("FUN_090ac73c");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[60];
};
struct C090acb00 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090acb00");
};

void C090acb00::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t090acb00);
    if (!p)
        hbAssertFailed(210, file090acb00);
    int value = p->m_0;
    trace.info(msg090acb00, name(), value, flag ? on090acb00 : off090acb00);
    M090acb00 m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

extern const CHBTraceInfo t090b3d28 __asm__("d_09d7ec50");
extern const char file090b3d28[] __asm__("d_099a0f9c");
extern const char msg090b3d28[] __asm__("d_099a23ac");
extern const char on090b3d28[] __asm__("d_099a23a0");
extern const char off090b3d28[] __asm__("d_099a23a4");

struct M090b3d28 {
    void send() __asm__("FUN_090b3a00");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[56];
};
struct C090b3d28 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090b3d28");
};

void C090b3d28::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t090b3d28);
    if (!p)
        hbAssertFailed(201, file090b3d28);
    int value = p->m_0;
    trace.info(msg090b3d28, name(), value, flag ? on090b3d28 : off090b3d28);
    M090b3d28 m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

extern const CHBTraceInfo t090b6d4c __asm__("d_09d7ecf0");
extern const char file090b6d4c[] __asm__("d_099a2774");
extern const char msg090b6d4c[] __asm__("d_099a3c44");
extern const char on090b6d4c[] __asm__("d_099a3c38");
extern const char off090b6d4c[] __asm__("d_099a3c3c");

struct M090b6d4c {
    void send() __asm__("FUN_090b69a0");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[64];
};
struct C090b6d4c {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090b6d4c");
};

void C090b6d4c::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t090b6d4c);
    if (!p)
        hbAssertFailed(208, file090b6d4c);
    int value = p->m_0;
    trace.info(msg090b6d4c, name(), value, flag ? on090b6d4c : off090b6d4c);
    M090b6d4c m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

extern const CHBTraceInfo t090b9af0 __asm__("d_09d7ed90");
extern const char file090b9af0[] __asm__("d_099a407c");
extern const char msg090b9af0[] __asm__("d_099a51a0");
extern const char on090b9af0[] __asm__("d_099a5194");
extern const char off090b9af0[] __asm__("d_099a5198");

struct M090b9af0 {
    void send() __asm__("FUN_090b99f4");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[4];
};
struct C090b9af0 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090b9af0");
};

void C090b9af0::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t090b9af0);
    if (!p)
        hbAssertFailed(206, file090b9af0);
    int value = p->m_0;
    trace.info(msg090b9af0, name(), value, flag ? on090b9af0 : off090b9af0);
    M090b9af0 m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

extern const CHBTraceInfo t090bcd3c __asm__("d_09d7ee30");
extern const char file090bcd3c[] __asm__("d_099a5588");
extern const char msg090bcd3c[] __asm__("d_099a6e80");
extern const char on090bcd3c[] __asm__("d_099a6e74");
extern const char off090bcd3c[] __asm__("d_099a6e78");

struct M090bcd3c {
    void send() __asm__("FUN_090bc98c");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[60];
};
struct C090bcd3c {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090bcd3c");
};

void C090bcd3c::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t090bcd3c);
    if (!p)
        hbAssertFailed(212, file090bcd3c);
    int value = p->m_0;
    trace.info(msg090bcd3c, name(), value, flag ? on090bcd3c : off090bcd3c);
    M090bcd3c m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

extern const CHBTraceInfo t090cc480 __asm__("d_09d7f1f0");
extern const char file090cc480[] __asm__("d_099ad404");
extern const char msg090cc480[] __asm__("d_099ad92c");
extern const char on090cc480[] __asm__("d_099ad920");
extern const char off090cc480[] __asm__("d_099ad924");

struct M090cc480 {
    void send() __asm__("FUN_090cc340");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[12];
};
struct C090cc480 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090cc480");
};

void C090cc480::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t090cc480);
    if (!p)
        hbAssertFailed(160, file090cc480);
    int value = p->m_0;
    trace.info(msg090cc480, name(), value, flag ? on090cc480 : off090cc480);
    M090cc480 m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

extern const CHBTraceInfo t090d7208 __asm__("d_09d7f3d0");
extern const char file090d7208[] __asm__("d_099b1720");
extern const char msg090d7208[] __asm__("d_099b1f14");
extern const char on090d7208[] __asm__("d_099b1f08");
extern const char off090d7208[] __asm__("d_099b1f0c");

struct M090d7208 {
    void send() __asm__("FUN_090d7074");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[12];
};
struct C090d7208 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090d7208");
};

void C090d7208::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t090d7208);
    if (!p)
        hbAssertFailed(170, file090d7208);
    int value = p->m_0;
    trace.info(msg090d7208, name(), value, flag ? on090d7208 : off090d7208);
    M090d7208 m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

extern const CHBTraceInfo t090eebf0 __asm__("d_09d7f6f0");
extern const char file090eebf0[] __asm__("d_099bb444");
extern const char msg090eebf0[] __asm__("d_099bba28");
extern const char on090eebf0[] __asm__("d_099bba1c");
extern const char off090eebf0[] __asm__("d_099bba20");

struct M090eebf0 {
    void send() __asm__("FUN_090eeb18");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[4];
};
struct C090eebf0 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090eebf0");
};

void C090eebf0::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t090eebf0);
    if (!p)
        hbAssertFailed(159, file090eebf0);
    int value = p->m_0;
    trace.info(msg090eebf0, name(), value, flag ? on090eebf0 : off090eebf0);
    M090eebf0 m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

extern const CHBTraceInfo t090f439c __asm__("d_09d7f830");
extern const char file090f439c[] __asm__("d_099bd760");
extern const char msg090f439c[] __asm__("d_099be25c");
extern const char on090f439c[] __asm__("d_099be250");
extern const char off090f439c[] __asm__("d_099be254");

struct M090f439c {
    void send() __asm__("FUN_090f4240");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[12];
};
struct C090f439c {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_090f439c");
};

void C090f439c::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t090f439c);
    if (!p)
        hbAssertFailed(185, file090f439c);
    int value = p->m_0;
    trace.info(msg090f439c, name(), value, flag ? on090f439c : off090f439c);
    M090f439c m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

extern const CHBTraceInfo t09100ce8 __asm__("d_09d7fab0");
extern const char file09100ce8[] __asm__("d_099c2944");
extern const char msg09100ce8[] __asm__("d_099c3494");
extern const char on09100ce8[] __asm__("d_099c3488");
extern const char off09100ce8[] __asm__("d_099c348c");

struct M09100ce8 {
    void send() __asm__("FUN_09100bc8");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[8];
};
struct C09100ce8 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_09100ce8");
};

void C09100ce8::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t09100ce8);
    if (!p)
        hbAssertFailed(186, file09100ce8);
    int value = p->m_0;
    trace.info(msg09100ce8, name(), value, flag ? on09100ce8 : off09100ce8);
    M09100ce8 m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

extern const CHBTraceInfo t09103628 __asm__("d_09d7fb50");
extern const char file09103628[] __asm__("d_099c3844");
extern const char msg09103628[] __asm__("d_099c49b0");
extern const char on09103628[] __asm__("d_099c49a4");
extern const char off09103628[] __asm__("d_099c49a8");

struct M09103628 {
    void send() __asm__("FUN_09103408");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[24];
};
struct C09103628 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_09103628");
};

void C09103628::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t09103628);
    if (!p)
        hbAssertFailed(189, file09103628);
    int value = p->m_0;
    trace.info(msg09103628, name(), value, flag ? on09103628 : off09103628);
    M09103628 m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

extern const CHBTraceInfo t091183d4 __asm__("d_09d7ffb0");
extern const char file091183d4[] __asm__("d_099cd268");
extern const char msg091183d4[] __asm__("d_099cd8ec");
extern const char on091183d4[] __asm__("d_099cd8e0");
extern const char off091183d4[] __asm__("d_099cd8e4");

struct M091183d4 {
    void send() __asm__("FUN_0911829c");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[4];
};
struct C091183d4 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_091183d4");
};

void C091183d4::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t091183d4);
    if (!p)
        hbAssertFailed(165, file091183d4);
    int value = p->m_0;
    trace.info(msg091183d4, name(), value, flag ? on091183d4 : off091183d4);
    M091183d4 m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

extern const CHBTraceInfo t091211ec __asm__("d_09d80190");
extern const char file091211ec[] __asm__("d_099d0d34");
extern const char msg091211ec[] __asm__("d_099d1460");
extern const char on091211ec[] __asm__("d_099d1454");
extern const char off091211ec[] __asm__("d_099d1458");

struct M091211ec {
    void send() __asm__("FUN_09121090");
    short m_id;
    short m_code;
    const SARequestParam *m_p;
    char m_8[12];
};
struct C091211ec {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const SARequestParam *p, int flag) __asm__("FUN_091211ec");
};

void C091211ec::f(const SARequestParam *p, int flag)
{
    CHBTrace trace(&t091211ec);
    if (!p)
        hbAssertFailed(166, file091211ec);
    int value = p->m_0;
    trace.info(msg091211ec, name(), value, flag ? on091211ec : off091211ec);
    M091211ec m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}

