/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringaSERKS_=0x080641d0 _ZN9E08837ef0C1ERKS_=0x08837ef0 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace_5f9c __asm__("d_09cfd31c");
extern const char msg_5f9ca[] __asm__("s_09662be4");
extern const char msg_5f9cb[] __asm__("s_09662c08");

struct ConvEntry {
    int out;
    int in;
};

int fromBthsConverter(void *self, int val, const ConvEntry *tab) __asm__("FUN_08835f9c");
int fromBthsConverter(void *self, int val, const ConvEntry *tab)
{
    CHBTrace trace(&trace_5f9c);
    trace.info(msg_5f9ca);
    int i = 0;
    while (tab[i].in != val && (tab[i].out != 12345 || tab[i].in != 0x10932))
        i++;
    int r;
    if (tab[i].in == val) {
        r = tab[i].out;
    } else {
        r = tab->out;
        trace.error(msg_5f9cb, val);
    }
    return r;
}

class CProxy6e60 {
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
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108();
    virtual int v109(int type, int valid, int one, int count, int max, int status, int reqId);
};

class CBthsHmiPb {
public:
    int bthsId() const __asm__("FUN_08825314");
    char m_0[0x134];
    char *m_134;
    char m_138[0x498 - 0x138];
    char m_498[4];
};

struct Props6e60 {
    int m_bc; int m_c0; int m_c4;
    int m_c8; int m_cc; int m_d0;
    int m_d4; int m_d8; int m_dc;
    int m_e0; int m_e4; int m_e8;
    int m_ec; int m_f0; int m_f4;
    int m_f8; int m_fc; int m_100;
    int m_104; int m_108;
};

struct SubPb13c {
    int m_0[3];
    int m_c;
    int m_10;
    int m_14;
    int m_18;
};

extern const CHBTraceInfo trace_6e60 __asm__("d_09cfd6dc");
extern const char msg_6e60[] __asm__("s_0966332c");

extern const CHBTraceInfo trace_76dc __asm__("d_09cfd694");
extern const char msg_76dc[] __asm__("s_09663580");
extern "C" int F0883607c(char *, int) __asm__("FUN_0883607c");
extern "C" int F088364f8(char *, unsigned long long, const int &) __asm__("FUN_088364f8");
extern "C" int F08836684(char *, unsigned long long, const int &) __asm__("FUN_08836684");

extern const CHBTraceInfo trace_7e18 __asm__("d_09cfd34c");
extern "C" int F08836540(char *, const int &, int) __asm__("FUN_08836540");
extern "C" int F088366cc(char *, const int &, int) __asm__("FUN_088366cc");

extern const CHBTraceInfo trace_8a10 __asm__("d_09cfd4fc");
extern const char msg_8a10a[] __asm__("s_09663c90");
extern const char msg_8a10b[] __asm__("s_09663cbc");
extern "C" int F08836808(char *) __asm__("FUN_08836808");

extern const CHBTraceInfo trace_8ac8 __asm__("d_09cfd4f0");
extern const char msg_8ac8a[] __asm__("s_09663d04");
extern const char msg_8ac8b[] __asm__("s_09663d38");
typedef int (*VFn8ac8)(char *, int, int);

struct E08837ef0 {
    long long m_0;
    int m_8;
    int m_c;
    CHBString m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    E08837ef0(const E08837ef0 &o);
};

E08837ef0::E08837ef0(const E08837ef0 &o)
    : m_0(o.m_0), m_8(o.m_8), m_c(o.m_c),
      m_10(o.m_10), m_14(o.m_14), m_18(o.m_18), m_1c(o.m_1c), m_20(o.m_20)
{
}

class CBthsPbParked {
public:
    int onPbkReadProperty(int type, int reqId) __asm__("FUN_08836e60");
    int onAddressBookWindow(unsigned int a, int b) __asm__("FUN_088376dc");
    void f08837e18() __asm__("FUN_08837e18");
    void onProfileInfoUpdate() __asm__("FUN_08838a10");
    void onActiveProfileUpdate(const int *a) __asm__("FUN_08838ac8");

private:
    char m_0[0xbc];
    Props6e60 m_p;
    char m_10c[0x134 - 0x10c];
    int m_134;
    int m_138;
    SubPb13c m_13c;
    char m_158[0x164 - 0x158];
    int m_164;
    char m_168[0x2e4 - 0x168];
    CHBString m_2e4;
    char m_2e8[0x300 - 0x2e8];
    CBthsHmiPb *m_hmi;
};

int CBthsPbParked::onPbkReadProperty(int type, int reqId)
{
    CHBTrace trace(&trace_6e60);
    if (trace.isEnabled(64))
        trace.debug(msg_6e60, m_hmi->bthsId(), type);
    int valid = m_p.m_c8;
    int count = 0;
    int max = 20;
    int status = 1;
    switch (type) {
    case 0:
        valid = m_p.m_c8;
        count = m_p.m_cc;
        break;
    case 8:
        valid = m_p.m_d4;
        count = m_p.m_d8;
        break;
    case 1:
        valid = m_p.m_f8;
        count = m_p.m_fc;
        break;
    case 10:
        valid = m_p.m_104;
        count = m_p.m_108;
        break;
    case 2:
        valid = m_p.m_e0;
        count = m_p.m_e4;
        break;
    case 9:
        valid = m_p.m_ec;
        count = m_p.m_f0;
        break;
    case 3:
        valid = m_p.m_bc;
        count = m_p.m_c0;
        max = 2000;
        break;
    case 4:
        valid = 1;
        count = 0;
        max = 100;
        break;
    default:
        status = 4;
        break;
    }
    register char *h __asm__("r0") = (char *)m_hmi;
    register int k __asm__("r1") = 0x134;
    __asm__("" : "+r"(k));
    CProxy6e60 *p = *(CProxy6e60 **)(h + k);
    if (p != 0)
        p->v109(type, valid, 1, count, max, status, reqId);
    return 1;
}

int CBthsPbParked::onAddressBookWindow(unsigned int a, int b)
{
    CHBTrace trace(&trace_76dc);
    if (trace.isEnabled(64))
        trace.debug(msg_76dc, m_hmi->bthsId());
    m_164 = 2;
    if (m_hmi->bthsId() == 1)
        F088364f8((char *)this + 56, a, F0883607c(m_hmi->m_498, b));
    else
        F08836684((char *)this + 56, a, F0883607c(m_hmi->m_498, b));
    return 1;
}

void CBthsPbParked::f08837e18()
{
    CHBTrace trace(&trace_7e18);
    m_13c.m_18 = 0;
    if (m_hmi->bthsId() == 1)
        F08836540((char *)this + 56, 1, m_13c.m_14);
    else
        F088366cc((char *)this + 56, 1, m_13c.m_14);
    m_2e4 = CHBString();
}

void CBthsPbParked::onProfileInfoUpdate()
{
    CHBTrace trace(&trace_8a10);
    if (trace.isEnabled(64))
        trace.debug(msg_8a10a, m_hmi->bthsId());
    if (m_13c.m_c == 0) {
        if (trace.isEnabled(64))
            trace.debug(msg_8a10b, m_hmi->bthsId());
        m_13c.m_c = 1;
        F08836808((char *)this + 112);
    }
}

void CBthsPbParked::onActiveProfileUpdate(const int *a)
{
    CHBTrace trace(&trace_8ac8);
    if (trace.isEnabled(64))
        trace.debug(msg_8ac8a, m_hmi->bthsId(), *a);
    int k0 = 0x134;
    __asm__("" : "+r"(k0));
    int cur = *(int *)((char *)this + k0);
    int v = *a;
    if (cur != v) {
        *(int *)((char *)this + k0) = v;
        if (m_13c.m_c == 0) {
            if (trace.isEnabled(64))
                trace.debug(msg_8ac8b, m_hmi->bthsId());
            m_13c.m_c = 1;
            F08836808((char *)this + 112);
        }
        char *p = ((char **)m_hmi)[0x134 / 4];
        if (p != 0)
            (*(VFn8ac8 *)(*(char **)p + 0x290))(p, *a, 1);
    } else {
        char *p = ((char **)m_hmi)[0x134 / 4];
        if (p != 0)
            (*(VFn8ac8 *)(*(char **)p + 0x290))(p, cur, 0);
    }
}
