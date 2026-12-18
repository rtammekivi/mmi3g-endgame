/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringaSERKS_=0x080641d0 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace_d7e0 __asm__("d_09d06218");
extern const char msg_d7e0_1[] __asm__("s_096f4d44");
extern const char msg_d7e0_2[] __asm__("s_096f4d74");
extern const char msg_d7e0_3[] __asm__("s_096f4da4");
extern "C" int F089838ac(void *) __asm__("FUN_089838ac");
extern "C" void F08983a9c(void *) __asm__("FUN_08983a9c");
extern "C" int F0897c2f4(void *) __asm__("FUN_0897c2f4");
extern "C" void F0897bc14(void *) __asm__("FUN_0897bc14");
extern "C" void F0897bed4(void *) __asm__("FUN_0897bed4");

class C0897d7e0 {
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
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69();
    virtual void v70(const int &res);
    void f0897d7e0() __asm__("FUN_0897d7e0");

private:
    char m_4[0x25c - 4];
    char m_25c[0x420 - 0x25c];
    void *m_420;
    char m_424[0x4e4 - 0x424];
    void *m_4e4;
};

void C0897d7e0::f0897d7e0()
{
    CHBTrace trace(&trace_d7e0);
    if (F089838ac(m_25c) != 0) {
        F08983a9c(m_25c);
        switch (F0897c2f4(m_25c)) {
        case 1:
            trace.info(msg_d7e0_1);
            F0897bc14(m_420);
            break;
        case 20: case 21: case 22: case 23:
        case 24: case 25: case 26: case 27:
            trace.info(msg_d7e0_2);
            F0897bed4(m_4e4);
            break;
        default:
            trace.info(msg_d7e0_3);
            break;
        }
    }
    v70(0);
}

extern const CHBTraceInfo trace_8c9c __asm__("d_09d06a74");
extern const char msg_8c9c_ok[] __asm__("s_096fd0e4");
extern const char msg_8c9c_s1[] __asm__("s_096fd0fc");
extern const char msg_8c9c_s2[] __asm__("s_096fd104");
extern const char msg_8c9c_no[] __asm__("s_096fd120");

class COadbTarget8c9c {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual int v12(void *cb, const CHBString &a, const CHBString &b);
};

class C08988c9c {
public:
    void f08988c9c(const int &ready, const int &state) __asm__("FUN_08988c9c");

private:
    char m_0[0x174];
    char m_174[0x1a8 - 0x174];
    COadbTarget8c9c *m_1a8;
    char m_1ac[0x1f8 - 0x1ac];
    int m_1f8;
};

void C08988c9c::f08988c9c(const int &ready, const int &state)
{
    CHBTrace trace(&trace_8c9c);
    if (state == 2 && ready != 0) {
        trace.info(msg_8c9c_ok);
        if (m_1f8 == 0) {
            m_1f8 = 1;
            m_1a8->v12(m_174, CHBString(msg_8c9c_s1), CHBString(msg_8c9c_s2));
        }
    } else {
        trace.info(msg_8c9c_no);
    }
}

extern const CHBTraceInfo trace_e36c __asm__("d_09d06fc0");
extern const char msg_e36c_1[] __asm__("s_096ff78c");
extern const char msg_e36c_2[] __asm__("s_096ff7b8");
extern "C" int F0813706c(const CHBString *, const CHBString *) __asm__("FUN_0813706c");
extern "C" int F0897bd24(void *, const int &, const CHBString &) __asm__("FUN_0897bd24");

struct SubB4_e36c {
    int m_0;
    CHBString m_4;
};

struct State2c_e36c {
    char m_0[0xb4];
    SubB4_e36c m_b4;
};

struct State14_e36c {
    char m_0[0x78];
    int m_78[4];
    int m_88;
    char m_8c[0x188 - 0x8c];
    int m_188;
};

struct Wrap40_e36c {
    int m_0;
    int m_4;
    int m_8;
};

class C0898e36c {
public:
    void f0898e36c() __asm__("FUN_0898e36c");

private:
    char m_0[20];
    State14_e36c *m_14;
    char m_18[44 - 24];
    State2c_e36c *m_2c;
    char m_30[64 - 48];
    Wrap40_e36c m_40;
    CHBString m_4c;
};

void C0898e36c::f0898e36c()
{
    CHBTrace trace(&trace_e36c);
    int kb4 = 0xb4;
    __asm__("" : "+r"(kb4));
    trace.info(msg_e36c_1, m_4c.c_str(), ((SubB4_e36c *)((char *)m_2c + kb4))->m_4.c_str());
    if (F0813706c(&((SubB4_e36c *)((char *)m_2c + kb4))->m_4, &m_4c) != 0) {
        m_4c = ((SubB4_e36c *)((char *)m_2c + kb4))->m_4;
        State14_e36c *s14 = m_14;
        if (s14->m_188 == 2) {
            char *p = (char *)s14 + 120;
            __asm__("" : "+r"(p));
            if (*(int *)(p + 16) == 0)
                goto done;
        }
        trace.info(msg_e36c_2);
        m_40.m_8 = 1;
        F0897bd24(this, 0, CHBString());
    }
done:
    ;
}

extern const CHBTraceInfo trace_8694 __asm__("d_09d06a5c");
extern const char msg_8694_1[] __asm__("s_096fcbe4");
extern const char msg_8694_2[] __asm__("s_096fcc10");
extern const char msg_8694_3[] __asm__("s_096fcc54");
extern const char msg_8694_4[] __asm__("s_096fcc90");

struct ModeSub8694 {
    int m_0;
    int m_4;
};

struct ModeObj8694 {
    char m_0[108];
    ModeSub8694 m_6c;
};

struct Wrap40_8694 {
    char m_0[60];
    ModeObj8694 *m_3c;
};

class C08988694 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(const int &st);
    void setState(int st) __asm__("FUN_08988694");

private:
    char m_4[64 - 4];
    Wrap40_8694 m_40;
};

void C08988694::setState(int st)
{
    CHBTrace trace(&trace_8694);
    trace.info(msg_8694_1, st);
    switch (st) {
    case 0:
    case 1:
        v4(st);
        break;
    case 2: {
        ModeSub8694 *sub = &m_40.m_3c->m_6c;
        __asm__("" : "+r"(sub));
        int m = sub->m_4;
        if (m == 2)
            goto ign2;
        if (m == 3) {
        ign2:
            trace.info(msg_8694_2);
        } else {
            v4(st);
        }
        break;
    }
    case 3: {
        ModeSub8694 *sub = &m_40.m_3c->m_6c;
        __asm__("" : "+r"(sub));
        if (sub->m_4 == 3)
            trace.info(msg_8694_3);
        else
            v4(st);
        break;
    }
    default:
        trace.error(msg_8694_4, st);
        break;
    }
}
