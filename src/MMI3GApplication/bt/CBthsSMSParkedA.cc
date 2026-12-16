/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14FolderList44b0C1EPv=0x088343e4 _ZN14FolderList44b0D1Ev=0x08834018 */
#include "CHBTrace.h"

class CBthsHmiSmsA {
public:
    int bthsId() const __asm__("FUN_08825314");
    char m_0[0x57c];
    int m_57c[3];
    int m_busy;
    int m_id;
};

struct WrapSmsA {
    int m_0[3];
    CBthsHmiSmsA *m_hmi;
    int m_10[3];
    int m_1c;
    int m_20;
};

struct Sub2500 {
    int m_0[4];
    int m_idx;
};

struct State44b0 {
    char m_0[0x74];
    int m_74;
    char m_78[0xcc - 0x78];
    int m_cc;
};

struct FolderEntry44b0 {
    int m_type;
    short m_4;
    short m_6;
};

struct FolderList44b0 {
    int m_count;
    int m_pad[4];
    FolderList44b0(void *src);
    ~FolderList44b0();
    FolderEntry44b0 *at(int i) __asm__("FUN_0883446c");
};

extern "C" int F088321a8(char *, int) __asm__("FUN_088321a8");
extern "C" int F088321e8(char *, const int &, const int &) __asm__("FUN_088321e8");

extern const CHBTraceInfo trace_2500 __asm__("d_09cfd2d4");
extern const char msg_2500a[] __asm__("s_096610a4");
extern const char msg_2500b[] __asm__("s_096610c0");
extern const char msg_2500c[] __asm__("s_096610f0");
extern const char msg_27d8b[] __asm__("s_09661214");

extern const CHBTraceInfo trace_3a34 __asm__("d_09cfd214");
extern const char msg_3a34a[] __asm__("s_09661850");
extern const char msg_3a34b[] __asm__("s_096617bc");

extern const CHBTraceInfo trace_3b48 __asm__("d_09cfd208");
extern const char msg_3b48a[] __asm__("s_09661874");
extern const char msg_3b48b[] __asm__("s_0966189c");

extern const CHBTraceInfo trace_44b0 __asm__("d_09cfd148");
extern const char msg_44b0[] __asm__("s_09661ab4");

class CBthsSMSParkedA {
public:
    int onSMSDeleteIdx(int idx) __asm__("FUN_08832500");
    int onSMSDeleteFolder(int folder) __asm__("FUN_088327d8");
    void responseStorePDU(const int *a) __asm__("FUN_08833a34");
    void onSMIndicationUpdate(const int *a) __asm__("FUN_08833b48");
    void onSMOverflowIndicationUpdate(const int *a) __asm__("FUN_088344b0");

private:
    char m_0[0x28];
    State44b0 *m_28;
    char m_2c[0x40 - 0x2c];
    WrapSmsA m_40;
    char m_64[0x7c - 0x64];
    Sub2500 m_7c;
};

int CBthsSMSParkedA::onSMSDeleteIdx(int idx)
{
    CHBTrace trace(&trace_2500);
    if (trace.isEnabled(64))
        trace.debug(msg_2500a, m_40.m_hmi->bthsId());
    int ret = 1;
    if (idx <= 0) {
        ret = 0;
        trace.error(msg_2500b, m_40.m_hmi->bthsId());
        char *h = (char *)m_40.m_hmi;
        register int k __asm__("r1") = 0x134;
        __asm__("" : "+r"(k));
        char *p = *(char **)(h + k);
        if (p != 0) {
            register char *vt __asm__("r0") = *(char **)p;
            k -= 20;
            typedef void (*Fn)(char *, int, int);
            register Fn fn __asm__("r3") = *(Fn *)(vt + k);
            register int g __asm__("r1") = 0x588;
            register char *h0 __asm__("r0") = h;
            fn(p, 4, *(int *)(h0 + g));
        }
        CBthsHmiSmsA *g = m_40.m_hmi;
        g->m_busy = ret;
        g->m_id = -1;
    } else {
        m_7c.m_idx = idx;
        trace.info(msg_2500c, m_40.m_hmi->bthsId(), m_7c.m_idx);
        F088321a8((char *)this + 20, m_7c.m_idx);
    }
    return ret;
}

int CBthsSMSParkedA::onSMSDeleteFolder(int folder)
{
    CHBTrace trace(&trace_2500);
    if (trace.isEnabled(64))
        trace.debug(msg_2500a, m_40.m_hmi->bthsId());
    int f = 0;
    switch (folder) {
    case 0:
        f = 1;
        break;
    case 1:
        f = 2;
        break;
    case 2:
        f = 4;
        break;
    case 3:
        f = 3;
        break;
    case 5:
        f = 0;
        break;
    default:
        trace.error(msg_27d8b, m_40.m_hmi->bthsId());
        break;
    }
    F088321e8((char *)this + 20, 1, f);
    return 1;
}

void CBthsSMSParkedA::responseStorePDU(const int *a)
{
    CHBTrace trace(&trace_3a34);
    if (trace.isEnabled(64))
        trace.debug(msg_3a34a, m_40.m_hmi->bthsId());
    int err = *a;
    if (err != 0) {
        if (trace.isEnabled(64))
            trace.debug(msg_3a34b, m_40.m_hmi->bthsId(), *a);
        char *h = (char *)m_40.m_hmi;
        register int k __asm__("r1") = 0x134;
        __asm__("" : "+r"(k));
        char *p = *(char **)(h + k);
        if (p != 0) {
            register char *vt __asm__("r0") = *(char **)p;
            k += 24;
            typedef void (*Fn)(char *, int, int, int);
            register Fn fn __asm__("r3") = *(Fn *)(vt + k);
            register int g __asm__("r1") = 0x588;
            register char *h0 __asm__("r0") = h;
            fn(p, 0, 4, *(int *)(h0 + g));
        }
        CBthsHmiSmsA *hm = m_40.m_hmi;
        hm->m_busy = 0;
        hm->m_id = -1;
    } else {
        int v = m_40.m_1c;
        if (v != 0) {
            char *h = (char *)m_40.m_hmi;
            register int k __asm__("r1") = 0x134;
            __asm__("" : "+r"(k));
            char *p = *(char **)(h + k);
            if (p != 0) {
                register char *vt __asm__("r0") = *(char **)p;
                k += 24;
                typedef void (*Fn)(char *, int, int, int);
                register Fn fn __asm__("r3") = *(Fn *)(vt + k);
                register int g __asm__("r1") = 0x588;
                register char *h0 __asm__("r0") = h;
                fn(p, v, 1, *(int *)(h0 + g));
            }
            CBthsHmiSmsA *hm = m_40.m_hmi;
            hm->m_busy = err;
            hm->m_id = -1;
            m_40.m_1c = err;
        } else {
            m_40.m_20 = 1;
        }
    }
}

void CBthsSMSParkedA::onSMIndicationUpdate(const int *a)
{
    CHBTrace trace(&trace_3b48);
    if (trace.isEnabled(64))
        trace.debug(msg_3b48a, m_40.m_hmi->bthsId());
    if (*a == 0) {
        if (trace.isEnabled(64))
            trace.debug(msg_3b48b, m_40.m_hmi->bthsId());
        register char *h __asm__("r0") = (char *)m_40.m_hmi;
        register int k __asm__("r1") = 0x134;
        __asm__("" : "+r"(k));
        char *p = *(char **)(h + k);
        if (p != 0) {
            register char *vt __asm__("r0") = *(char **)p;
            k -= 4;
            typedef int (*Fn)(char *, int, int);
            (*(Fn)*(int *)(vt + k))(p, 0, 0);
        }
    }
}

void CBthsSMSParkedA::onSMOverflowIndicationUpdate(const int *a)
{
    CHBTrace trace(&trace_44b0);
    if (trace.isEnabled(64))
        trace.debug(msg_44b0, m_40.m_hmi->bthsId());
    if (*a != 0) {
        register char *h __asm__("r0") = (char *)m_40.m_hmi;
        register int k __asm__("r1") = 0x134;
        __asm__("" : "+r"(k));
        char *p = *(char **)(h + k);
        if (p != 0) {
            register char *vt __asm__("r0") = *(char **)p;
            k += 32;
            typedef void (*Fn)(char *, int);
            register Fn fn __asm__("r0") = *(Fn *)(vt + k);
            fn(p, 2);
        }
    } else if (m_28->m_cc == 2) {
        FolderList44b0 lst(&m_28->m_74);
        int i = 0;
        while (i < lst.m_count && lst.at(i)->m_type != 1)
            i++;
        if (i < lst.m_count) {
            short &a4 = lst.at(i)->m_4;
            short &a6 = lst.at(i)->m_6;
            register int v4 __asm__("r2") = a4;
            __asm__("" : "+r"(v4));
            if (a6 == v4) {
                register char *h __asm__("r0") = (char *)m_40.m_hmi;
                register int k __asm__("r1") = 0x134;
                __asm__("" : "+r"(k));
                char *p = *(char **)(h + k);
                if (p != 0) {
                    register char *vt __asm__("r0") = *(char **)p;
                    k += 32;
                    typedef void (*Fn)(char *, int);
                    register Fn fn __asm__("r0") = *(Fn *)(vt + k);
                    fn(p, 1);
                }
            }
        }
    }
}
