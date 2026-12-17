/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace_97b0 __asm__("d_09d06b1c");
extern const char msg_97b0_1[] __asm__("s_096fd398");
extern const char msg_97b0_2[] __asm__("s_096fd3b0");
extern const char msg_97b0_3[] __asm__("s_096fd3e0");
extern const char msg_97b0_4[] __asm__("s_096fd3f8");
extern const char msg_97b0_5[] __asm__("s_096fd42c");
extern const char msg_97b0_6[] __asm__("s_096fd444");
extern const char msg_97b0_7[] __asm__("s_096fd470");
extern const char msg_97b0_8[] __asm__("s_096fd488");
extern const char msg_97b0_9[] __asm__("s_096fd4b8");
extern const char msg_97b0_10[] __asm__("s_096fd4d0");
extern const char msg_97b0_11[] __asm__("s_096fd504");
extern const char msg_97b0_12[] __asm__("s_096fd51c");
extern "C" int F0898957c(void *, void *, const void *, const void *) __asm__("FUN_0898957c");
extern "C" void F091420a4(void *, unsigned int) __asm__("FUN_091420a4");

class C089897b0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(const int &);
    void updateCallLists(const void *a, const void *b) __asm__("FUN_089897b0");

private:
    char m_4[0x70 - 4];
    char m_70[0x94 - 0x70];
    char m_94[0xb8 - 0x94];
    char m_b8[0xdc - 0xb8];
    char m_dc[0x100 - 0xdc];
    char m_100[0x124 - 0x100];
    char m_124[0x24];
};

void C089897b0::updateCallLists(const void *a, const void *b)
{
    CHBTrace trace(&trace_97b0);
    trace.info(msg_97b0_1);
    if (F0898957c(this, m_70, a, b) != 0) {
        trace.info(msg_97b0_2);
        F091420a4(this, 0xc0000001U);
    }
    trace.info(msg_97b0_3);
    if (F0898957c(this, m_b8, a, b) != 0) {
        trace.info(msg_97b0_4);
        F091420a4(this, 0xc0000003U);
    }
    trace.info(msg_97b0_5);
    if (F0898957c(this, m_100, a, b) != 0) {
        trace.info(msg_97b0_6);
        F091420a4(this, 0xc0000006U);
    }
    int ldMe = 0;
    int rcMe = 0;
    int mcMe = 0;
    trace.info(msg_97b0_7);
    if (F0898957c(this, m_94, a, b) != 0) {
        trace.info(msg_97b0_8);
        ldMe = 1;
    }
    trace.info(msg_97b0_9);
    if (F0898957c(this, m_dc, a, b) != 0) {
        trace.info(msg_97b0_10);
        rcMe = 1;
    }
    trace.info(msg_97b0_11);
    if (F0898957c(this, m_124, a, b) != 0) {
        trace.info(msg_97b0_12);
        mcMe = 1;
    }
    if (ldMe)
        goto upd;
    if (rcMe)
        goto upd;
    if (mcMe) {
    upd:
        v4(0);
        if (ldMe)
            F091420a4(this, 0xc0000002U);
        if (rcMe)
            F091420a4(this, 0xc0000004U);
        if (mcMe)
            F091420a4(this, 0xc0000005U);
    }
}

extern const CHBTraceInfo trace_8a18 __asm__("d_09d06a8c");
extern const char msg_8a18_1[] __asm__("s_096fd020");
extern const char msg_8a18_2[] __asm__("s_096fd03c");
extern const char msg_8a18_3[] __asm__("s_096fd08c");
extern "C" void *F089a27ea(void *) __asm__("FUN_089a27ea");
extern "C" int F089889e8(void *, const int &) __asm__("FUN_089889e8");

struct Sub6c_8a18 {
    int m_0;
    int m_4;
};

struct Owner8a18 {
    char m_0[108];
    Sub6c_8a18 m_6c;
    char m_74[0x6f8 - 0x74];
    char m_6f8[4];
};

struct Sub17c_8a18 {
    char m_0[40];
    Owner8a18 *m_28;
};

class C08988a18 {
public:
    void getSimStatus(int &a, int &b, int &mc, int &rc, int &ld) __asm__("FUN_08988a18");

private:
    char m_0[0x17c];
    Sub17c_8a18 m_17c;
};

void C08988a18::getSimStatus(int &a, int &b, int &mc, int &rc, int &ld)
{
    CHBTrace trace(&trace_8a18);
    void *p = F089a27ea(m_17c.m_28->m_6f8);
    a = 0;
    b = 0;
    mc = 0;
    rc = 0;
    ld = 0;
    Sub6c_8a18 *sub = &m_17c.m_28->m_6c;
    __asm__("" : "+r"(sub));
    switch (sub->m_4) {
    case 3: {
        int z = 0;
        __asm__("" : "+r"(z));
        a = z;
        b = z;
        if (F089889e8(p, 2) != -1)
            goto okLd;
        if (F089889e8(p, 15) != -1) {
        okLd:
            a = 1;
            ld = 0;
        } else {
            b = 1;
            ld = 1;
        }
        if (F089889e8(p, 3) != -1) {
            a = 1;
            mc = 0;
        } else {
            b = 1;
            mc = 1;
        }
        if (F089889e8(p, 4) != -1) {
            a = 1;
            rc = 0;
        } else {
            b = 1;
            rc = 1;
        }
        trace.info(msg_8a18_1, ld, rc, mc);
        break;
    }
    case 2:
        a = 0;
        b = 1;
        mc = 1;
        rc = 1;
        ld = 1;
        break;
    case 1:
        a = 0;
        b = 1;
        mc = 1;
        rc = 1;
        ld = 1;
        break;
    case 0:
        a = 0;
        b = 1;
        mc = 1;
        rc = 1;
        ld = 1;
        break;
    case 4:
        a = 0;
        b = 0;
        mc = 0;
        rc = 0;
        ld = 0;
        trace.info(msg_8a18_2);
        break;
    default:
        trace.warning(msg_8a18_3);
        a = 0;
        b = 0;
        mc = 0;
        rc = 0;
        ld = 0;
        break;
    }
}

extern const CHBTraceInfo trace_cf60 __asm__("d_09d06bb8");
extern const char msg_cf60_1[] __asm__("s_096fe87c");
extern const char msg_cf60_2[] __asm__("s_096fe89c");
extern const char msg_cf60_3[] __asm__("s_096fe8dc");
extern const char msg_cf60_4[] __asm__("s_096fe8f8");
extern const char msg_cf60_5[] __asm__("s_096fe934");

struct AudioItemCf60 {
    int m_0;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_6;
};

struct AudioSrcListCf60 {
    int m_count;
    char m_4[16];
    int size() const { return m_count; }
    AudioItemCf60 *at(int i) __asm__("FUN_0898cef0");
};

struct AudioSnkListCf60 {
    int m_count;
    char m_4[16];
    int size() const { return m_count; }
    AudioItemCf60 *at(int i) __asm__("FUN_0898cf28");
};

extern "C" void F08390948(void *, AudioItemCf60 *, unsigned int, unsigned int, int) __asm__("FUN_08390948");
extern "C" void F083909fc(void *, AudioItemCf60 *, unsigned int, unsigned int, int) __asm__("FUN_083909fc");

class C0898cf60 {
public:
    void registerAudio() __asm__("FUN_0898cf60");

private:
    char m_0[0x7c];
    char m_7c_pad[8];
    AudioSrcListCf60 m_84;
    AudioSnkListCf60 m_98;
    void *m_ac;
    char m_b0[8];
    int m_b8;
    char m_bc[0xc8 - 0xbc];
    int m_c8;
    char m_cc[0x11c - 0xcc];
    unsigned char m_11c;
    unsigned char m_11d;
};

void C0898cf60::registerAudio()
{
    CHBTrace trace(&trace_cf60);
    if (m_c8 == 0 && m_b8 != 0 && m_ac != 0) {
        if (trace.isEnabled(64))
            trace.debug(msg_cf60_1, m_84.size());
        int i;
        int nSrc = m_84.size();
        for (i = 0; i < nSrc; i++) {
            unsigned int inst = m_84.at(i)->m_6;
            if (inst == 0)
                inst = m_11d;
            AudioItemCf60 *it1 = m_84.at(i);
            trace.info(msg_cf60_2, i, it1->m_0, (unsigned int)m_11c, inst, 1);
            AudioItemCf60 *it = m_84.at(i);
            F08390948(m_ac, it, (unsigned int)m_11c, inst, 1);
        }
        if (trace.isEnabled(64))
            trace.debug(msg_cf60_3, m_98.size());
        int nSnk = m_98.size();
        for (i = 0; i < nSnk; i++) {
            unsigned int inst = m_84.at(i)->m_6;
            if (inst == 0)
                inst = m_11d;
            AudioItemCf60 *it1 = m_98.at(i);
            trace.info(msg_cf60_4, i, it1->m_0, (unsigned int)m_11c, inst, 1);
            AudioItemCf60 *it = m_98.at(i);
            F083909fc(m_ac, it, (unsigned int)m_11c, inst, 1);
        }
        m_c8 = 1;
    } else {
        trace.warning(msg_cf60_5);
    }
}
