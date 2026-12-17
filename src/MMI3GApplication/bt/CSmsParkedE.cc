/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringaSERKS_=0x080641d0 _ZN10CEmpty7f3cC1Ev=0x0896a150 _ZN10CEmpty7f3cD1Ev=0x08887738 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace_cab8 __asm__("d_09d062d8");
extern const char msg_cab8_1[] __asm__("s_096f464c");
extern const char msg_cab8_2[] __asm__("s_096f4678");
extern const char msg_cab8_3[] __asm__("s_096f46b0");
extern const char msg_cab8_4[] __asm__("s_096f46e8");
extern const char msg_cab8_5[] __asm__("s_096f4728");
extern const char msg_cab8_6[] __asm__("s_096f4768");
extern const char msg_cab8_7[] __asm__("s_096f47ac");
extern const char msg_cab8_8[] __asm__("s_096f47f0");
extern const char msg_cab8_9[] __asm__("s_096f4830");
extern "C" void F0897bc48(void *, const int &) __asm__("FUN_0897bc48");

struct Sub6c_cab8 {
    int m_0;
    int m_4;
};

struct State14_cab8 {
    char m_0[0x98];
    int m_98;
    char m_9c[0x25c - 0x9c];
    int m_25c;
};

struct DevCtrl_cab8 {
    char m_0[20];
    State14_cab8 *m_14;
};

struct Sub3fc_cab8 {
    char m_0[36];
    DevCtrl_cab8 *m_24;
};

class C0897cab8 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(const int &mode);
    void requestSetHandsFreeMode(const int &mode) __asm__("FUN_0897cab8");

private:
    char m_4[108 - 4];
    Sub6c_cab8 m_6c;
    char m_74[0x3fc - 0x74];
    Sub3fc_cab8 m_3fc;
};

void C0897cab8::requestSetHandsFreeMode(const int &mode)
{
    CHBTrace trace(&trace_cab8);
    trace.info(msg_cab8_1, mode);
    Sub6c_cab8 *sub = &m_6c;
    __asm__("" : "+r"(sub));
    if (sub->m_4 == 3) {
        int hf = 0;
        switch (mode) {
        case 0:
            hf = 0;
            break;
        case 1:
        case 2:
        case 3:
            trace.error(msg_cab8_2);
            return;
        case 4:
            hf = 1;
            break;
        default:
            break;
        }
        State14_cab8 *st = m_3fc.m_24->m_14;
        int s25c = st->m_25c;
        register int k98 __asm__("r0") = 0x98;
        __asm__("" : "+r"(k98));
        int s98 = *(int *)((char *)st + k98);
        if ((s25c == 2) & (s98 != hf)) {
            trace.info(msg_cab8_3, hf);
            F0897bc48(m_3fc.m_24, hf);
        } else {
            trace.info(msg_cab8_4, hf);
        }
    } else {
        switch (mode) {
        case 0:
            trace.info(msg_cab8_5);
            break;
        case 1:
            trace.info(msg_cab8_6);
            break;
        case 2:
            trace.info(msg_cab8_7);
            break;
        case 3:
            trace.info(msg_cab8_8);
            break;
        case 4:
            trace.info(msg_cab8_9);
            break;
        default:
            break;
        }
        v16(mode);
    }
}

extern const CHBTraceInfo trace_7f3c __asm__("d_09d06a2c");
extern const char msg_7f3c_1[] __asm__("s_096fc6a8");
extern const char msg_7f3c_2[] __asm__("s_096fc6d8");
extern const char msg_7f3c_3[] __asm__("s_096fc71c");
extern const char msg_7f3c_4[] __asm__("s_096fc738");
struct CEmpty7f3c {
    int m_d[10];
    CEmpty7f3c();
    ~CEmpty7f3c();
    int size() const { return m_d[0]; }
};

struct List7f3c {
    int m_count;
    int m_d[3];
    int size() const { return m_count; }
    void clear() __asm__("FUN_0806e1c4");
};

struct Owner7f3c {
    char m_0[0xaac];
    char m_aac[4];
};

extern "C" void F089897b0(void *, const List7f3c &, const CEmpty7f3c &) __asm__("FUN_089897b0");
extern "C" void F0897f84c(void *, const List7f3c &, const CEmpty7f3c &) __asm__("FUN_0897f84c");
extern "C" int F080b1208(void *, void *) __asm__("FUN_080b1208");
extern "C" int F08836600(void *, void *) __asm__("FUN_08836600");

class C08987f3c {
public:
    void onNameResolved(const CEmpty7f3c &resolved, const int &err) __asm__("FUN_08987f3c");

private:
    char m_0[28];
    Owner7f3c *m_1c;
    int m_20;
    List7f3c m_24;
    List7f3c m_34;
};

void C08987f3c::onNameResolved(const CEmpty7f3c &resolved, const int &err)
{
    CHBTrace trace(&trace_7f3c);
    if (err != 0) {
        trace.info(msg_7f3c_1, err);
        m_24.clear();
    } else if (resolved.size() != m_24.size()) {
        trace.warning(msg_7f3c_2, resolved.size(), m_24.size());
        m_24.clear();
    }
    if (m_24.size() == 0) {
        F089897b0(m_1c->m_aac, m_24, CEmpty7f3c());
        F0897f84c(m_1c, m_24, CEmpty7f3c());
    } else {
        F089897b0(m_1c->m_aac, m_24, resolved);
        F0897f84c(m_1c, m_24, resolved);
    }
    if (m_34.size() != 0) {
        trace.info(msg_7f3c_3);
        F080b1208(&m_24, &m_34);
        m_34.clear();
        F08836600(this, &m_24);
    } else {
        trace.info(msg_7f3c_4);
        m_24.clear();
        m_20 = 0;
    }
}

extern const CHBTraceInfo trace_da64 __asm__("d_09d06368");
extern const char msg_da64_1[] __asm__("s_096f4eec");
extern const char msg_da64_2[] __asm__("s_096f4f24");
extern const char msg_da64_3[] __asm__("s_096f4f60");
extern const char msg_da64_4[] __asm__("s_096f4fa4");
extern const char msg_da64_5[] __asm__("s_096f4fec");
extern const char msg_da64_6[] __asm__("s_096f5034");
extern const char msg_da64_7[] __asm__("s_096f5074");
extern const char msg_da64_8[] __asm__("s_096f50bc");
extern const CHBString empty_da64 __asm__("d_09a6b4c0");
extern "C" void F0897d8b4(void *, int) __asm__("FUN_0897d8b4");

struct EventDa64 {
    char m_0[24];
    int m_18;
    int m_1c;
};

struct Dev4f4_da64 {
    char m_0[0x248];
    CHBString m_248;
};

struct Prio5d4_da64 {
    char m_0[100];
    int m_64;
    CHBString m_68;
    char m_6c[124 - 0x6c];
    int m_7c;
    int m_80;
    int m_84;
    int m_88;
};

class C0897da64 {
public:
    void processBTPrioManagerEvent(const EventDa64 *ev) __asm__("FUN_0897da64");

private:
    char m_0[0x4f4];
    Dev4f4_da64 *m_4f4;
    char m_4f8[0x5d4 - 0x4f8];
    Prio5d4_da64 *m_5d4;
};

void C0897da64::processBTPrioManagerEvent(const EventDa64 *ev)
{
    CHBTrace trace(&trace_da64);
    int res = ev->m_18;
    int id = ev->m_1c;
    trace.info(msg_da64_1, id, res);
    switch (res) {
    case 515:
        if (id == (int)0xc0000001) {
            trace.info(msg_da64_2);
            m_4f4->m_248 = empty_da64;
        } else {
            trace.warning(msg_da64_3, id);
        }
        break;
    case 514:
        switch (id) {
        case (int)0xc0000000: {
            register char *q __asm__("r1") = (char *)m_5d4 + 124;
            __asm__("" : "+r"(q));
            int v = *(int *)(q + 8);
            q -= 24;
            if (v == 2)
                F0897d8b4(this, *(int *)q);
            break;
        }
        case (int)0xc0000001: {
            char *q = (char *)m_5d4 + 124;
            __asm__("" : "+r"(q));
            int v = *(int *)(q + 12);
            CHBString *s = (CHBString *)(q - 20);
            if (v == 2) {
                if (trace.isEnabled(64))
                    trace.debug(msg_da64_4, s->c_str());
                m_4f4->m_248 = *s;
            }
            break;
        }
        default:
            trace.info(msg_da64_5, id);
            break;
        }
        break;
    case 513:
    case 516:
    case 517:
        trace.error(msg_da64_6, id);
        break;
    case 512:
        trace.error(msg_da64_7, id);
        break;
    default:
        trace.error(msg_da64_8);
        break;
    }
}
