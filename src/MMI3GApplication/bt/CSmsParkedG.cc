/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CDial9c920C1Ev=0x087370b8 _ZN10CDial9c920D1Ev=0x08737078 _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace_c920 __asm__("d_09d06308");
extern const char msg_c920_1[] __asm__("s_096f45d0");
extern const char msg_c920_2[] __asm__("s_096f4604");
extern const char msg_c920_3[] __asm__("s_096f4628");
extern "C" void F0921c1a4(void *, const int &) __asm__("FUN_0921c1a4");
extern "C" int F0897bfa0(void *, const CHBString &) __asm__("FUN_0897bfa0");
extern "C" void F092234c4(void *, const CHBString &) __asm__("FUN_092234c4");
extern "C" void F0897c640(void *, const int &) __asm__("FUN_0897c640");
extern "C" int F0897bb48(void *, const int &) __asm__("FUN_0897bb48");
extern "C" void F0921bee8(void *, const CHBString &) __asm__("FUN_0921bee8");
extern "C" void F0921c418(void *, const int &) __asm__("FUN_0921c418");

struct CDial9c920 {
    char m_0[88];
    CDial9c920();
    ~CDial9c920();
};

struct Sub6c_c920 {
    int m_0;
};

class C0897c920 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(const int &res, const CDial9c920 &d);
    void requestDialNumber(const CHBString &number, const int &callType) __asm__("FUN_0897c920");

private:
    char m_4[108 - 4];
    Sub6c_c920 m_6c;
    char m_70[0x3fc - 0x70];
    char m_3fc[0x4e4 - 0x3fc];
    void *m_4e4;
    char m_4e8[0x4f4 - 0x4e8];
    void *m_4f4;
    char m_4f8[0x5d0 - 0x4f8];
    void *m_5d0;
};

void C0897c920::requestDialNumber(const CHBString &number, const int &callType)
{
    CHBTrace trace(&trace_c920);
    if (trace.isEnabled(64))
        trace.debug(msg_c920_1, callType, number.c_str());
    CDial9c920 dial;
    switch (callType) {
    case 0:
        F0921c1a4(m_5d0, 0);
        F0897bfa0(m_4e4, number);
        break;
    case 3: {
        Sub6c_c920 *sub = &m_6c;
        __asm__("" : "+r"(sub));
        int s = sub->m_0;
        if (s == 2) {
            F092234c4(m_4f4, number);
        } else if (s == 4) {
            goto dial46;
        } else if (s == 6) {
        dial46:
            F092234c4(m_4f4, number);
            F0897c640(this, 3);
            F0897bb48(m_3fc, 1);
        } else {
            F0921bee8(m_5d0, number);
        }
        break;
    }
    case 1:
    case 2:
        trace.error(msg_c920_2, callType);
        v55(7, dial);
        break;
    default:
        trace.error(msg_c920_3, callType);
        v55(7, dial);
        break;
    }
    F0921c418(m_5d0, 13);
}

extern const CHBTraceInfo trace_f768 __asm__("d_09d06e58");
extern const char msg_f768_1[] __asm__("s_09700af4");
extern const char msg_f768_2[] __asm__("s_09700b34");
extern const char msg_f768_3[] __asm__("s_09700b5c");
extern const char msg_f768_4[] __asm__("s_09700b84");
extern const char msg_f768_5[] __asm__("s_09700bb4");
extern const char msg_f768_6[] __asm__("s_09700be8");
extern const char msg_f768_7[] __asm__("s_09700c0c");
extern "C" int F0898f598(void *, const int &) __asm__("FUN_0898f598");

class CPeerF768 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(const int &);
    virtual void v52(const int &);
};

struct State14_f768 {
    char m_0[0x174];
    int m_174;
    char m_178[0x1b0 - 0x178];
    int m_1b0;
};

struct Sub40_f768 {
    int m_0;
    int m_4;
    int m_8;
};

class C0898f768 {
public:
    void onReadOperatorList(const int &res) __asm__("FUN_0898f768");

private:
    char m_0[20];
    State14_f768 *m_14;
    char m_18[44 - 24];
    CPeerF768 *m_2c;
    char m_30[64 - 48];
    Sub40_f768 m_40;
};

void C0898f768::onReadOperatorList(const int &res)
{
    CHBTrace trace(&trace_f768);
    if (m_40.m_8 != 0) {
        m_40.m_8 = 0;
    } else if (res == 7) {
        trace.info(msg_f768_1);
        m_2c->v52(0);
        m_2c->v51(4);
    } else if (res == 0) {
        State14_f768 *s = m_14;
        int *p174 = &s->m_174;
        if (s->m_1b0 == 2) {
            trace.info(msg_f768_2, *p174);
            switch (*p174) {
            case 2:
            case 5:
                trace.info(msg_f768_3);
                m_2c->v51(0);
                break;
            case 0:
            case 1:
            case 3:
            case 4:
                trace.info(msg_f768_4);
                m_2c->v51(12);
                break;
            case 6:
                trace.info(msg_f768_5);
                m_2c->v51(13);
                break;
            default:
                break;
            }
        } else {
            trace.error(msg_f768_6);
            m_2c->v51(4);
        }
    } else {
        trace.info(msg_f768_7);
        m_2c->v51(F0898f598(this, res));
    }
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo trace_5af8 __asm__("d_09d05fa4");
extern const char *const names_5af8[] __asm__("d_096f235c");
extern const char msg_5af8_tr[] __asm__("s_096f1f04");
extern const char msg_5af8_nm[] __asm__("s_096f2228");
extern const char msg_5af8_fl[] __asm__("s_096f1ecc");
extern const char msg_5af8_il[] __asm__("s_096f1f2c");
extern const char msg_5af8_cl[] __asm__("s_096f1f60");
extern const char msg_5af8_ta[] __asm__("s_096f1fa8");
extern const char msg_5af8_np[] __asm__("s_096f1f70");
extern const char s_5af8_1a[] __asm__("s_096f1e44");
extern const char s_5af8_1b[] __asm__("s_096f1e58");
extern const char s_5af8_1c[] __asm__("s_096f1e24");
extern const char s_5af8_2a[] __asm__("s_096f1da4");
extern const char s_5af8_2b[] __asm__("s_096f1d7c");
extern const char s_5af8_2c[] __asm__("s_096f1d58");

class CAct5af8 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void v13(int a, int b, int c);
    virtual void v14(int a, int b, int c);
};

struct Sub40_5af8 {
    int m_0;
    int m_4;
    int m_8;
    int m_c[10];
    int m_state;
    int m_inAction;
};

class C08975af8 {
public:
    int isInState(int s) __asm__("FUN_08973bd8");
    void exitState(int s) __asm__("FUN_08973c14");
    void enterState(int s) __asm__("FUN_089740e8");
    void trigger(int a, int b, int c) __asm__("FUN_08975af8");

private:
    char m_0[16];
    CAct5af8 *m_10;
    int m_14;
    int m_18;
    int m_1c;
    char m_20[0x40 - 0x20];
    Sub40_5af8 m_40;
};

void C08975af8::trigger(int a, int b, int c)
{
    CHBTrace trace(&trace_5af8);
    trace.info(msg_5af8_tr, msg_5af8_nm);
    if (m_40.m_state == 23) {
        hbAssertFailed(795, msg_5af8_fl);
    } else if (m_40.m_inAction) {
        CHBFormatString msg(msg_5af8_il, msg_5af8_cl, msg_5af8_nm);
        hbErrorMsg(798, msg_5af8_fl, msg.c_str());
    } else {
        bool done = false;
        do {
            m_40.m_inAction = 1;
            int processed = 1;
            if (isInState(15)) {
                trace.info(msg_5af8_ta, s_5af8_1a, s_5af8_1b, s_5af8_1c);
                exitState(15);
                m_10->v14(a, b, c);
                enterState(16);
                m_40.m_8 = 16;
            } else if (isInState(6)) {
                trace.info(msg_5af8_ta, s_5af8_2a, s_5af8_2b, s_5af8_2c);
                exitState(6);
                m_10->v13(a, b, c);
                enterState(4);
                m_1c = 4;
            } else {
                processed = 0;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msg_5af8_np, names_5af8[m_40.m_state]);
            m_40.m_inAction = 0;
            done = true;
        } while (!done);
    }
}
