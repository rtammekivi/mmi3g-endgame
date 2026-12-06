/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0908a178 __asm__("d_09d7e658");
extern const char msg0908a178[] __asm__("s_0998f4c0");

struct Y0908a178 {
    void destroy() __asm__("FUN_09125808");
};

struct S0908a178 {
    void f() __asm__("FUN_0908a178");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y0908a178 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0908a178::f()
{
    CHBTrace trace(&trace0908a178);
    trace.info(msg0908a178, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace09090134 __asm__("d_09d7e6f8");
extern const char msg09090134[] __asm__("s_09991844");

struct Y09090134 {
    void destroy() __asm__("FUN_0912bc80");
};

struct S09090134 {
    void f() __asm__("FUN_09090134");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y09090134 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09090134::f()
{
    CHBTrace trace(&trace09090134);
    trace.info(msg09090134, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090932e8 __asm__("d_09d7e798");
extern const char msg090932e8[] __asm__("s_09992cf8");

struct Y090932e8 {
    void destroy() __asm__("FUN_09131d80");
};

struct S090932e8 {
    void f() __asm__("FUN_090932e8");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090932e8 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090932e8::f()
{
    CHBTrace trace(&trace090932e8);
    trace.info(msg090932e8, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace09094f04 __asm__("d_09d7e838");
extern const char msg09094f04[] __asm__("s_09993cbc");

struct Y09094f04 {
    void destroy() __asm__("FUN_09135dd4");
};

struct S09094f04 {
    void f() __asm__("FUN_09094f04");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y09094f04 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09094f04::f()
{
    CHBTrace trace(&trace09094f04);
    trace.info(msg09094f04, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace0909bcd0 __asm__("d_09d7e978");
extern const char msg0909bcd0[] __asm__("s_09996c90");

struct Y0909bcd0 {
    void destroy() __asm__("FUN_09142bc8");
};

struct S0909bcd0 {
    void f() __asm__("FUN_0909bcd0");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y0909bcd0 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0909bcd0::f()
{
    CHBTrace trace(&trace0909bcd0);
    trace.info(msg0909bcd0, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace0909dcd8 __asm__("d_09d7ea18");
extern const char msg0909dcd8[] __asm__("s_09997a90");

struct Y0909dcd8 {
    void destroy() __asm__("FUN_09148164");
};

struct S0909dcd8 {
    void f() __asm__("FUN_0909dcd8");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y0909dcd8 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0909dcd8::f()
{
    CHBTrace trace(&trace0909dcd8);
    trace.info(msg0909dcd8, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090a4bf4 __asm__("d_09d7eab8");
extern const char msg090a4bf4[] __asm__("s_0999aef0");

struct Y090a4bf4 {
    void destroy() __asm__("FUN_0914ea60");
};

struct S090a4bf4 {
    void f() __asm__("FUN_090a4bf4");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090a4bf4 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090a4bf4::f()
{
    CHBTrace trace(&trace090a4bf4);
    trace.info(msg090a4bf4, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090a9f74 __asm__("d_09d7eb58");
extern const char msg090a9f74[] __asm__("s_0999d9b4");

struct Y090a9f74 {
    void destroy() __asm__("FUN_09152628");
};

struct S090a9f74 {
    void f() __asm__("FUN_090a9f74");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090a9f74 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090a9f74::f()
{
    CHBTrace trace(&trace090a9f74);
    trace.info(msg090a9f74, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090ad128 __asm__("d_09d7ebf8");
extern const char msg090ad128[] __asm__("s_0999f560");

struct Y090ad128 {
    void destroy() __asm__("FUN_0915795c");
};

struct S090ad128 {
    void f() __asm__("FUN_090ad128");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090ad128 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090ad128::f()
{
    CHBTrace trace(&trace090ad128);
    trace.info(msg090ad128, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090b177c __asm__("d_09d7ec98");
extern const char msg090b177c[] __asm__("s_099a0f88");

struct Y090b177c {
    void destroy() __asm__("FUN_0915b260");
};

struct S090b177c {
    void f() __asm__("FUN_090b177c");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090b177c *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090b177c::f()
{
    CHBTrace trace(&trace090b177c);
    trace.info(msg090b177c, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090b4350 __asm__("d_09d7ed38");
extern const char msg090b4350[] __asm__("s_099a2760");

struct Y090b4350 {
    void destroy() __asm__("FUN_0915e268");
};

struct S090b4350 {
    void f() __asm__("FUN_090b4350");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090b4350 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090b4350::f()
{
    CHBTrace trace(&trace090b4350);
    trace.info(msg090b4350, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090b7374 __asm__("d_09d7edd8");
extern const char msg090b7374[] __asm__("s_099a4068");

struct Y090b7374 {
    void destroy() __asm__("FUN_09162300");
};

struct S090b7374 {
    void f() __asm__("FUN_090b7374");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090b7374 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090b7374::f()
{
    CHBTrace trace(&trace090b7374);
    trace.info(msg090b7374, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090ba118 __asm__("d_09d7ee78");
extern const char msg090ba118[] __asm__("s_099a5574");

struct Y090ba118 {
    void destroy() __asm__("FUN_09165014");
};

struct S090ba118 {
    void f() __asm__("FUN_090ba118");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090ba118 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090ba118::f()
{
    CHBTrace trace(&trace090ba118);
    trace.info(msg090ba118, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090bd364 __asm__("d_09d7ef18");
extern const char msg090bd364[] __asm__("s_099a72f0");

struct Y090bd364 {
    void destroy() __asm__("FUN_0916a49c");
};

struct S090bd364 {
    void f() __asm__("FUN_090bd364");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090bd364 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090bd364::f()
{
    CHBTrace trace(&trace090bd364);
    trace.info(msg090bd364, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090c1290 __asm__("d_09d7efb8");
extern const char msg090c1290[] __asm__("s_099a8bc8");

struct Y090c1290 {
    void destroy() __asm__("FUN_09172088");
};

struct S090c1290 {
    void f() __asm__("FUN_090c1290");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090c1290 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090c1290::f()
{
    CHBTrace trace(&trace090c1290);
    trace.info(msg090c1290, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090c3e3c __asm__("d_09d7f058");
extern const char msg090c3e3c[] __asm__("s_099a9d38");

struct Y090c3e3c {
    void destroy() __asm__("FUN_091755e8");
};

struct S090c3e3c {
    void f() __asm__("FUN_090c3e3c");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090c3e3c *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090c3e3c::f()
{
    CHBTrace trace(&trace090c3e3c);
    trace.info(msg090c3e3c, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090c5c88 __asm__("d_09d7f0f8");
extern const char msg090c5c88[] __asm__("s_099aab80");

struct Y090c5c88 {
    void destroy() __asm__("FUN_0917b3e8");
};

struct S090c5c88 {
    void f() __asm__("FUN_090c5c88");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090c5c88 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090c5c88::f()
{
    CHBTrace trace(&trace090c5c88);
    trace.info(msg090c5c88, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090c8d74 __asm__("d_09d7f198");
extern const char msg090c8d74[] __asm__("s_099ac0c0");

struct Y090c8d74 {
    void destroy() __asm__("FUN_0917e35c");
};

struct S090c8d74 {
    void f() __asm__("FUN_090c8d74");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090c8d74 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090c8d74::f()
{
    CHBTrace trace(&trace090c8d74);
    trace.info(msg090c8d74, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090cb47c __asm__("d_09d7f238");
extern const char msg090cb47c[] __asm__("s_099ad3f0");

struct Y090cb47c {
    void destroy() __asm__("FUN_08708190");
};

struct S090cb47c {
    void f() __asm__("FUN_090cb47c");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090cb47c *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090cb47c::f()
{
    CHBTrace trace(&trace090cb47c);
    trace.info(msg090cb47c, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090ccaa8 __asm__("d_09d7f2d8");
extern const char msg090ccaa8[] __asm__("s_099adce0");

struct Y090ccaa8 {
    void destroy() __asm__("FUN_091854c0");
};

struct S090ccaa8 {
    void f() __asm__("FUN_090ccaa8");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090ccaa8 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090ccaa8::f()
{
    CHBTrace trace(&trace090ccaa8);
    trace.info(msg090ccaa8, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090d20c4 __asm__("d_09d7f378");
extern const char msg090d20c4[] __asm__("s_099afe74");

struct Y090d20c4 {
    void destroy() __asm__("FUN_09190fcc");
};

struct S090d20c4 {
    void f() __asm__("FUN_090d20c4");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090d20c4 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090d20c4::f()
{
    CHBTrace trace(&trace090d20c4);
    trace.info(msg090d20c4, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090d5cb8 __asm__("d_09d7f418");
extern const char msg090d5cb8[] __asm__("s_099b170c");

struct Y090d5cb8 {
    void destroy() __asm__("FUN_0919504c");
};

struct S090d5cb8 {
    void f() __asm__("FUN_090d5cb8");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090d5cb8 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090d5cb8::f()
{
    CHBTrace trace(&trace090d5cb8);
    trace.info(msg090d5cb8, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090d7830 __asm__("d_09d7f4b8");
extern const char msg090d7830[] __asm__("s_099b22e0");

struct Y090d7830 {
    void destroy() __asm__("FUN_087110ac");
};

struct S090d7830 {
    void f() __asm__("FUN_090d7830");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090d7830 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090d7830::f()
{
    CHBTrace trace(&trace090d7830);
    trace.info(msg090d7830, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090e7c38 __asm__("d_09d7f558");
extern const char msg090e7c38[] __asm__("s_099b8adc");

struct Y090e7c38 {
    void destroy() __asm__("FUN_091971bc");
};

struct S090e7c38 {
    void f() __asm__("FUN_090e7c38");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090e7c38 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090e7c38::f()
{
    CHBTrace trace(&trace090e7c38);
    trace.info(msg090e7c38, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090e91e0 __asm__("d_09d7f5f8");
extern const char msg090e91e0[] __asm__("s_099b9504");

struct Y090e91e0 {
    void destroy() __asm__("FUN_091986fc");
};

struct S090e91e0 {
    void f() __asm__("FUN_090e91e0");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090e91e0 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090e91e0::f()
{
    CHBTrace trace(&trace090e91e0);
    trace.info(msg090e91e0, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090ea650 __asm__("d_09d7f698");
extern const char msg090ea650[] __asm__("s_099b9de8");

struct Y090ea650 {
    void destroy() __asm__("FUN_08719590");
};

struct S090ea650 {
    void f() __asm__("FUN_090ea650");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090ea650 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090ea650::f()
{
    CHBTrace trace(&trace090ea650);
    trace.info(msg090ea650, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090edd78 __asm__("d_09d7f738");
extern const char msg090edd78[] __asm__("s_099bb430");

struct Y090edd78 {
    void destroy() __asm__("FUN_0919d2e4");
};

struct S090edd78 {
    void f() __asm__("FUN_090edd78");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090edd78 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090edd78::f()
{
    CHBTrace trace(&trace090edd78);
    trace.info(msg090edd78, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090ef218 __asm__("d_09d7f7d8");
extern const char msg090ef218[] __asm__("s_099bbe50");

struct Y090ef218 {
    void destroy() __asm__("FUN_091a01d8");
};

struct S090ef218 {
    void f() __asm__("FUN_090ef218");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090ef218 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090ef218::f()
{
    CHBTrace trace(&trace090ef218);
    trace.info(msg090ef218, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090f237c __asm__("d_09d7f878");
extern const char msg090f237c[] __asm__("s_099bd74c");

struct Y090f237c {
    void destroy() __asm__("FUN_0871b808");
};

struct S090f237c {
    void f() __asm__("FUN_090f237c");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090f237c *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090f237c::f()
{
    CHBTrace trace(&trace090f237c);
    trace.info(msg090f237c, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090f49c4 __asm__("d_09d7f918");
extern const char msg090f49c4[] __asm__("s_099be630");

struct Y090f49c4 {
    void destroy() __asm__("FUN_091a8108");
};

struct S090f49c4 {
    void f() __asm__("FUN_090f49c4");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090f49c4 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090f49c4::f()
{
    CHBTrace trace(&trace090f49c4);
    trace.info(msg090f49c4, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090f7c3c __asm__("d_09d7f9b8");
extern const char msg090f7c3c[] __asm__("s_099bfa14");

struct Y090f7c3c {
    void destroy() __asm__("FUN_091ace7c");
};

struct S090f7c3c {
    void f() __asm__("FUN_090f7c3c");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090f7c3c *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090f7c3c::f()
{
    CHBTrace trace(&trace090f7c3c);
    trace.info(msg090f7c3c, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090fdb10 __asm__("d_09d7fa58");
extern const char msg090fdb10[] __asm__("s_099c1f54");

struct Y090fdb10 {
    void destroy() __asm__("FUN_091b0244");
};

struct S090fdb10 {
    void f() __asm__("FUN_090fdb10");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090fdb10 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090fdb10::f()
{
    CHBTrace trace(&trace090fdb10);
    trace.info(msg090fdb10, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace090ff39c __asm__("d_09d7faf8");
extern const char msg090ff39c[] __asm__("s_099c2930");

struct Y090ff39c {
    void destroy() __asm__("FUN_0871de18");
};

struct S090ff39c {
    void f() __asm__("FUN_090ff39c");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y090ff39c *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090ff39c::f()
{
    CHBTrace trace(&trace090ff39c);
    trace.info(msg090ff39c, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace09101310 __asm__("d_09d7fb98");
extern const char msg09101310[] __asm__("s_099c3830");

struct Y09101310 {
    void destroy() __asm__("FUN_08720c5c");
};

struct S09101310 {
    void f() __asm__("FUN_09101310");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y09101310 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09101310::f()
{
    CHBTrace trace(&trace09101310);
    trace.info(msg09101310, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace09103c50 __asm__("d_09d7fc38");
extern const char msg09103c50[] __asm__("s_099c4dbc");

struct Y09103c50 {
    void destroy() __asm__("FUN_08723ba4");
};

struct S09103c50 {
    void f() __asm__("FUN_09103c50");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y09103c50 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09103c50::f()
{
    CHBTrace trace(&trace09103c50);
    trace.info(msg09103c50, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace091059ec __asm__("d_09d7fcd8");
extern const char msg091059ec[] __asm__("s_099c5ac8");

struct Y091059ec {
    void destroy() __asm__("FUN_087269c8");
};

struct S091059ec {
    void f() __asm__("FUN_091059ec");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y091059ec *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S091059ec::f()
{
    CHBTrace trace(&trace091059ec);
    trace.info(msg091059ec, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace09107af0 __asm__("d_09d7fd78");
extern const char msg09107af0[] __asm__("s_099c6910");

struct Y09107af0 {
    void destroy() __asm__("FUN_0872bafc");
};

struct S09107af0 {
    void f() __asm__("FUN_09107af0");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y09107af0 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09107af0::f()
{
    CHBTrace trace(&trace09107af0);
    trace.info(msg09107af0, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace0910c900 __asm__("d_09d7fe18");
extern const char msg0910c900[] __asm__("s_099c8f10");

struct Y0910c900 {
    void destroy() __asm__("FUN_08731904");
};

struct S0910c900 {
    void f() __asm__("FUN_0910c900");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y0910c900 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0910c900::f()
{
    CHBTrace trace(&trace0910c900);
    trace.info(msg0910c900, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace091125d8 __asm__("d_09d7feb8");
extern const char msg091125d8[] __asm__("s_099cb4b8");

struct Y091125d8 {
    void destroy() __asm__("FUN_091b8dd0");
};

struct S091125d8 {
    void f() __asm__("FUN_091125d8");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y091125d8 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S091125d8::f()
{
    CHBTrace trace(&trace091125d8);
    trace.info(msg091125d8, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace09114550 __asm__("d_09d7ff58");
extern const char msg09114550[] __asm__("s_099cc088");

struct Y09114550 {
    void destroy() __asm__("FUN_08737b94");
};

struct S09114550 {
    void f() __asm__("FUN_09114550");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y09114550 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09114550::f()
{
    CHBTrace trace(&trace09114550);
    trace.info(msg09114550, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace09117270 __asm__("d_09d7fff8");
extern const char msg09117270[] __asm__("s_099cd254");

struct Y09117270 {
    void destroy() __asm__("FUN_091bdb70");
};

struct S09117270 {
    void f() __asm__("FUN_09117270");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y09117270 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09117270::f()
{
    CHBTrace trace(&trace09117270);
    trace.info(msg09117270, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace091189fc __asm__("d_09d80098");
extern const char msg091189fc[] __asm__("s_099cdd2c");

struct Y091189fc {
    void destroy() __asm__("FUN_091c0f4c");
};

struct S091189fc {
    void f() __asm__("FUN_091189fc");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y091189fc *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S091189fc::f()
{
    CHBTrace trace(&trace091189fc);
    trace.info(msg091189fc, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace0911d3dc __asm__("d_09d80138");
extern const char msg0911d3dc[] __asm__("s_099cfa00");

struct Y0911d3dc {
    void destroy() __asm__("FUN_091c479c");
};

struct S0911d3dc {
    void f() __asm__("FUN_0911d3dc");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y0911d3dc *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0911d3dc::f()
{
    CHBTrace trace(&trace0911d3dc);
    trace.info(msg0911d3dc, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

extern const CHBTraceInfo trace09120054 __asm__("d_09d801d8");
extern const char msg09120054[] __asm__("s_099d0d20");

struct Y09120054 {
    void destroy() __asm__("FUN_091c6874");
};

struct S09120054 {
    void f() __asm__("FUN_09120054");
    int name() __asm__("FUN_086fcfd8");
    struct Sub { char m_pad[56]; Y09120054 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09120054::f()
{
    CHBTrace trace(&trace09120054);
    trace.info(msg09120054, name());
    if (sub().m_y)
        sub().m_y->destroy();
}

