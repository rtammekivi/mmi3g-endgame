/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceInfo9d06194 __asm__("d_09d06194");
extern const CHBTraceInfo traceInfo9d06ed0 __asm__("d_09d06ed0");
extern const CHBTraceInfo traceInfo9d06278 __asm__("d_09d06278");
extern const CHBTraceInfo traceInfo9d063bc __asm__("d_09d063bc");
extern const char text96f50d8[] __asm__("s_096f50d8");
extern const char text96f4b94[] __asm__("s_096f4b94");
void call971bc(void *o) __asm__("FUN_089971bc");
void call83a18(void *o, int a, const int &b, const int &c) __asm__("FUN_08983a18");
void callfe0e8c(void *o, int a, int b) __asm__("FUN_08fe0e8c");
void call8788c(void *o, int a) __asm__("FUN_0898788c");

class CSmsC {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void call4(const int &a);
    virtual void p5();
    virtual void p6();
    virtual void call7(const int &a);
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
    virtual void call18(const int *a);
    void f0897dbe0() __asm__("FUN_0897dbe0");
    void f0898f2c0(int a) __asm__("FUN_0898f2c0");
    void f0897d338(const int *a) __asm__("FUN_0897d338");
    void f08983e90() __asm__("FUN_08983e90");

private:
    char m_pad4[40];
    void *m_2c;
    char m_pad30[72];
    int m_78;
    char m_pad7c[3336];
    char m_d84[1];
};

void CSmsC::f0897dbe0()
{
    CHBTrace trace(&traceInfo9d06194);
    trace.info(text96f50d8);
    call971bc((char *)this + 0x4f8);
}

void CSmsC::f0898f2c0(int a)
{
    CHBTrace trace(&traceInfo9d06ed0);
    int b = 0;
    int c = 0;
    call83a18((char *)m_2c + 0x25c, a, b, c);
    callfe0e8c(this, 0x80000016, 0);
}

void CSmsC::f0897d338(const int *a)
{
    CHBTrace trace(&traceInfo9d06278);
    trace.info(text96f4b94, *a);
    call18(a);
    call8788c((char *)this + 0xd84, (unsigned char)*a);
}

void CSmsC::f08983e90()
{
    CHBTrace trace(&traceInfo9d063bc);
    if (++m_78) {
        call4(3);
        call7(0);
    }
}
extern const CHBTraceInfo traceInfo9d06344 __asm__("d_09d06344");
extern const CHBTraceInfo traceInfo9d061c4 __asm__("d_09d061c4");
extern const char text96f4520[] __asm__("s_096f4520");
void release6f7f0(void *o, int id) __asm__("FUN_0806f7f0");
void call1b3928(void *o, int a) __asm__("FUN_091b3928");
void call7c368(void *o) __asm__("FUN_0897c368");
void call7c3a8(void *o) __asm__("FUN_0897c3a8");
void call81878(void *o) __asm__("FUN_08981878");
void call8b084(void *o) __asm__("FUN_0898b084");

class CSmsH {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void call8(int a);
    virtual void p9();
    virtual void p10();
    virtual void call11(const int &a);
    void f0897c7a8(int a) __asm__("FUN_0897c7a8");
    void f08981968() __asm__("FUN_08981968");

private:
    char m_pad[3896];
    struct Sub {
        char m_pad[44];
        int m_id;
    } m_f3c;
};

void CSmsH::f0897c7a8(int a)
{
    CHBTrace trace(&traceInfo9d06344);
    if (m_f3c.m_id != -1) {
        release6f7f0(this, m_f3c.m_id);
        m_f3c.m_id = -1;
        call1b3928(this, a);
    } else
        trace.error(text96f4520);
}

void CSmsH::f08981968()
{
    CHBTrace trace(&traceInfo9d061c4);
    call7c368(this);
    call8(0xff);
    call7c3a8(this);
    call11(0);
    call81878(this);
    call8b084((char *)this + 0xaac);
}
extern const CHBTraceInfo traceInfo9d05f70 __asm__("d_09d05f70");
extern const CHBTraceInfo traceInfo9d05d90 __asm__("d_09d05d90");
extern const CHBTraceInfo traceInfo9d05dd8 __asm__("d_09d05dd8");
extern const char text96f08ac[] __asm__("s_096f08ac");

struct Msg0897 {
    int m_0;
    int m_4;
    int m_8;
};

class Tgt0897 {
public:
    virtual void s0();
    virtual int call1(const void *a, const void *b);
};

class Victim0897 {
public:
    virtual ~Victim0897();
    virtual void s2();
    virtual void s3();
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
};

struct Session0897 {
    char m_pad[24];
    int m_18;
};

void forward6ea88(void *o, const void *m) __asm__("FUN_0896ea88");
void toggle67944(void *o, int on) __asm__("FUN_08967944");
Tgt0897 *getTgt(void *o) __asm__("FUN_08968046");

class CSmsI {
public:
    Session0897 *getSession() __asm__("FUN_089704f0");
    void f089725d0(const Msg0897 *m) __asm__("FUN_089725d0");
    void f08970760(Victim0897 **pp) __asm__("FUN_08970760");
    void f089710b4() __asm__("FUN_089710b4");

private:
    char m_pad[8];
    void *m_8;
    char m_pad_c[24];
    int m_24;
};

void CSmsI::f089725d0(const Msg0897 *m)
{
    CHBTrace trace(&traceInfo9d05f70);
    if (m->m_4 == 4)
        m_24 = m->m_8;
    else
        forward6ea88(this, m);
}

void CSmsI::f08970760(Victim0897 **pp)
{
    CHBTrace trace(&traceInfo9d05d90);
    if (*pp) {
        trace.info(text96f08ac, (*pp)->m_c);
        if ((*pp)->m_8) {
            toggle67944(m_8, 1);
            (*pp)->m_14 = 0;
            (*pp)->s3();
            toggle67944(m_8, 0);
        }
        if (*pp)
            delete *pp;
    }
}

void CSmsI::f089710b4()
{
    CHBTrace trace(&traceInfo9d05dd8);
    Session0897 *s = getSession();
    if (s) {
        char *p = (char *)s + 24;
        if (s->m_18)
            p += 8;
        getTgt(m_8)->call1(p, (char *)s + 36);
    }
}
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const CHBTraceInfo traceInfo9d05fa4 __asm__("d_09d05fa4");
extern const CHBTraceInfo traceInfo9d05fc0 __asm__("d_09d05fc0");
extern const char file96f1ecc[] __asm__("s_096f1ecc");
extern const char text96f22bc[] __asm__("s_096f22bc");
extern const char file96f2930[] __asm__("s_096f2930");
extern const char text96f2ec0[] __asm__("s_096f2ec0");
void fwd73b6c(void *o, void *self) __asm__("FUN_08973b6c");
void trans740e8(void *self, int a) __asm__("FUN_089740e8");
void fwd7646c(void *o, void *self) __asm__("FUN_0897646c");
void trans76c9c(void *self, int a) __asm__("FUN_08976c9c");

class CSmsFsmJ {
public:
    void f089760fc() __asm__("FUN_089760fc");

private:
    char m_pad[16];
    void *m_10;
    char m_pad14[96];
    int m_state;
    int m_inAction;
};

class CSmsFsmK {
public:
    void f08979c10() __asm__("FUN_08979c10");

private:
    char m_pad[32];
    void *m_20;
    char m_pad24[216];
    int m_state;
    int m_inAction;
};

void CSmsFsmJ::f089760fc()
{
    CHBTrace trace(&traceInfo9d05fa4);
    if (m_state != 23)
        hbAssertFailed(191, file96f1ecc);
    else {
        trace.info(text96f22bc);
        fwd73b6c(m_10, this);
        m_inAction = 1;
        trans740e8(this, 0);
        m_inAction = 0;
    }
}

void CSmsFsmK::f08979c10()
{
    CHBTrace trace(&traceInfo9d05fc0);
    if (m_state != 53)
        hbAssertFailed(312, file96f2930);
    else {
        trace.info(text96f2ec0);
        fwd7646c(m_20, this);
        m_inAction = 1;
        trans76c9c(this, 0);
        m_inAction = 0;
    }
}
