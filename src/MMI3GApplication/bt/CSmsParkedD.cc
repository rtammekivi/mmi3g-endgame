/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace_fa7c __asm__("d_09d06c48");
extern const char msg_fa7c_1[] __asm__("s_09700cb8");
extern const char msg_fa7c_2[] __asm__("s_09700ce8");
extern "C" int F0898f598(void *, const int &) __asm__("FUN_0898f598");

struct Sub6c_fa7c {
    int m_0;
    int m_4;
};

struct State2c_fa7c {
    char m_0[108];
    Sub6c_fa7c m_6c;
};

class C0898fa7c {
public:
    int convertResult(const int &result, const int &reason) __asm__("FUN_0898fa7c");

private:
    char m_0[44];
    State2c_fa7c *m_2c;
};

int C0898fa7c::convertResult(const int &result, const int &reason)
{
    CHBTrace trace(&trace_fa7c);
    trace.info(msg_fa7c_1, result, reason);
    if (result == 3) {
        Sub6c_fa7c *sub = &m_2c->m_6c;
        __asm__("" : "+r"(sub));
        if (sub->m_4 == 3) {
            trace.info(msg_fa7c_2, result, reason);
            return 2;
        }
        switch (reason) {
        case 1:
        case 2:
            return 2;
        case 3:
        case 4:
        case 6:
        case 7:
        case 9:
        case 24:
            return 8;
        case 8:
            return 5;
        case 16:
            return 11;
        case 18:
            return 13;
        case 19:
        case 20:
            return 3;
        case 23:
            return 6;
        case 5:
        case 10:
            return 10;
        case 25:
            return 0;
        default:
            return 7;
        }
    }
    return F0898f598(this, result);
}

extern const CHBTraceInfo trace_c5dc __asm__("d_09d06b4c");
extern const char msg_c5dc_1[] __asm__("s_096fde6c");
extern const char msg_c5dc_2[] __asm__("s_096fdea8");
extern const char msg_c5dc_3[] __asm__("s_096fdee8");
extern const char msg_c5dc_4[] __asm__("s_096fdf24");
extern const char msg_c5dc_5[] __asm__("s_096fdf70");
extern "C" void F0898b7ec(void *, void *) __asm__("FUN_0898b7ec");
extern "C" void F0898b7a8(void *, void *) __asm__("FUN_0898b7a8");

class CViewC5dc {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual int v7();
    virtual int v8();
};

struct Sub17c_c5dc {
    char m_0[48];
    CViewC5dc *m_30;
    int m_34;
    int m_38;
};

struct List1fc_c5dc {
    int m_count;
};

class C0898c5dc {
public:
    void valuesChanged(CViewC5dc *view) __asm__("FUN_0898c5dc");

private:
    char m_0[0x17c];
    Sub17c_c5dc m_17c;
    char m_1b8[0x1fc - 0x1b8];
    List1fc_c5dc m_1fc;
};

void C0898c5dc::valuesChanged(CViewC5dc *view)
{
    CHBTrace trace(&trace_c5dc);
    if (view == 0 || view != m_17c.m_30) {
        trace.warning(msg_c5dc_1);
        return;
    }
    int st = view->v7();
    int sz = view->v8();
    trace.info(msg_c5dc_2, st, sz);
    if (st == 2) {
        if (sz != 0) {
            trace.info(msg_c5dc_3);
            if (m_17c.m_38 == 2) {
                F0898b7ec(this, view);
            } else {
                trace.warning(msg_c5dc_4, m_17c.m_38);
                m_17c.m_38 = 0;
                m_17c.m_30->v4();
                m_17c.m_30 = 0;
            }
        } else {
            trace.info(msg_c5dc_5);
            m_17c.m_38 = 0;
            m_17c.m_30->v4();
            m_17c.m_30 = 0;
            List1fc_c5dc *lp = &m_1fc;
            __asm__("" : "+r"(lp));
            if (lp->m_count > 0)
                F0898b7a8(this, lp);
        }
    }
}

extern const CHBTraceInfo trace_dcf0 __asm__("d_09d06bdc");
extern const char msg_dcf0_1[] __asm__("s_096ff254");
extern const char msg_dcf0_2[] __asm__("s_096ff28c");
extern const char msg_dcf0_3[] __asm__("s_096ff2ac");
extern const char msg_dcf0_4[] __asm__("s_096ff2c8");
extern const char msg_dcf0_5[] __asm__("s_096ff2f0");
extern "C" const int *F0898dcbc(const void *, int) __asm__("FUN_0898dcbc");
extern "C" void F0913bda8(void *, const int &, const int &) __asm__("FUN_0913bda8");

struct ListDcf0 {
    int m_count;
};

struct State2c_dcf0 {
    char m_0[0x5d4];
    void *m_5d4;
};

class C0898dcf0 {
public:
    void onSimCardReader(const ListDcf0 &list, const int &valid) __asm__("FUN_0898dcf0");

private:
    char m_0[44];
    State2c_dcf0 *m_2c;
};

void C0898dcf0::onSimCardReader(const ListDcf0 &list, const int &valid)
{
    register C0898dcf0 *self __asm__("r9") = this;
    register const ListDcf0 *lp __asm__("r10") = &list;
    CHBTrace trace(&trace_dcf0);
    if ((unsigned int)valid <= 1U) {
        trace.info(msg_dcf0_1);
        return;
    }
    if (lp->m_count > 0) {
        int st = *F0898dcbc(lp, 0);
        switch (st) {
        case 0:
            trace.info(msg_dcf0_2);
            F0913bda8(self->m_2c->m_5d4, 1, 1);
            break;
        case 1:
            trace.info(msg_dcf0_3);
            F0913bda8(self->m_2c->m_5d4, 1, 0);
            break;
        case 2:
            trace.warning(msg_dcf0_4);
            break;
        default:
            break;
        }
    } else {
        trace.warning(msg_dcf0_5);
        F0913bda8(self->m_2c->m_5d4, 1, 0);
    }
}
