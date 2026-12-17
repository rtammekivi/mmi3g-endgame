/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10CSvcList51C1Ev=0x0848012c _ZN10CSvcList51D1Ev=0x084804d0 _ZN10CSvcItem51C1Ev=0x08489208 _ZN10CSvcItem51D1Ev=0x08489250 _ZN10CVerList68C1Ev=0x084a6594 _ZN10CVerList68D1Ev=0x084a65b4 _ZN10CVerItem68C1Ev=0x08fb92c8 _ZN10CVerItem68D1Ev=0x08fb935c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace_5130 __asm__("d_09cdccf8");
extern int g_cfg_5130 __asm__("d_09cdcbb0");
extern int g_k0_5130 __asm__("d_09cdcba0");
extern int g_k1_5130 __asm__("d_09cdcb80");
extern int g_k2_5130 __asm__("d_09cdcb60");
extern int g_k3_5130 __asm__("d_09cdcb40");
extern int g_k4_5130 __asm__("d_09cdcb20");
extern int g_e0_5130 __asm__("d_09cdcb90");
extern int g_e1_5130 __asm__("d_09cdcb70");
extern int g_e2_5130 __asm__("d_09cdcb50");
extern int g_e3_5130 __asm__("d_09cdcb30");
extern int g_e4_5130 __asm__("d_09cdcb10");
extern const char s_5130_1[] __asm__("s_095210f0");
extern const char s_5130_2[] __asm__("s_09520d2c");
extern const char s_5130_3[] __asm__("s_09521140");

struct CSvcItem51 {
    CSvcItem51();
    ~CSvcItem51();
    unsigned short m_0;
    int m_4;
};

struct CSvcList51 {
    CSvcList51();
    ~CSvcList51();
    int size() const { return m_count; }
    void push(const CSvcItem51 &) __asm__("FUN_0848126c");
    const CSvcItem51 &at(int i) const __asm__("FUN_08483fa0");
    int m_count;
    char m_pad[16];
};

extern "C" void F0807c07c(void *, void *, int *) __asm__("FUN_0807c07c");
extern "C" void *F08484efc(int, CHBString *) __asm__("FUN_08484efc");
extern "C" int F08483f60() __asm__("FUN_08483f60");
extern "C" int F0848ac88(void *, int, const CSvcList51 &) __asm__("FUN_0848ac88");

extern "C" int FUN_08485130(int roleIdx)
{
    CHBTrace trace(&trace_5130);
    int s0, s1, s2, s3, s4;
    int e0, e1, e2, e3, e4;
    F0807c07c(&g_cfg_5130, &g_k0_5130, &s0);
    F0807c07c(&g_cfg_5130, &g_k1_5130, &s1);
    F0807c07c(&g_cfg_5130, &g_k2_5130, &s2);
    F0807c07c(&g_cfg_5130, &g_k3_5130, &s3);
    F0807c07c(&g_cfg_5130, &g_k4_5130, &s4);
    F0807c07c(&g_cfg_5130, &g_e0_5130, &e0);
    F0807c07c(&g_cfg_5130, &g_e1_5130, &e1);
    F0807c07c(&g_cfg_5130, &g_e2_5130, &e2);
    F0807c07c(&g_cfg_5130, &g_e3_5130, &e3);
    F0807c07c(&g_cfg_5130, &g_e4_5130, &e4);
    CHBString role;
    void *dev = F08484efc(roleIdx, &role);
    if (dev != 0) {
        CSvcList51 list;
        CSvcItem51 item;
        if (s0 != 0) {
            item.m_4 = (e0 != 0);
            item.m_0 = s0;
            list.push(item);
        }
        if (s1 != 0) {
            item.m_4 = (e1 != 0);
            item.m_0 = s1;
            list.push(item);
        }
        if (s2 != 0) {
            item.m_4 = (e2 != 0);
            item.m_0 = s2;
            list.push(item);
        }
        if (s3 != 0) {
            item.m_4 = (e3 != 0);
            item.m_0 = s3;
            list.push(item);
        }
        if (s4 != 0) {
            item.m_4 = (e4 != 0);
            item.m_0 = s4;
            list.push(item);
        }
        trace.info(s_5130_1, list.size(), role.c_str());
        if (list.size() > 0) {
            int i = 0;
            do {
                const CSvcItem51 &it = list.at(i);
                trace.info(s_5130_2, i, it.m_0, it.m_4);
                i++;
            } while (i < list.size());
        }
        F0848ac88(dev, F08483f60(), list);
    } else {
        trace.warning(s_5130_3, roleIdx);
    }
    return 0;
}

extern const CHBTraceInfo trace_681c __asm__("d_09cddc74");
extern const char s_681c_1[] __asm__("s_0952e0f4");
extern const char s_681c_err[] __asm__("s_0952e15c");
extern const char s_681c_sw[] __asm__("s_0952e174");
extern const char s_681c_hw[] __asm__("s_0952e178");

extern "C" CHBString strAdd68(const CHBString &, const CHBString &) __asm__("FUN_0806a180");

struct CVerItem68 {
    CVerItem68();
    ~CVerItem68();
    CHBString m_0;
    CHBString m_4;
    int m_8;
};

struct CVerList68 {
    CVerList68();
    ~CVerList68();
    void push(const CVerItem68 &) __asm__("FUN_084a67f4");
    char m[24];
};

class C681cBase {
public:
    virtual void b0();
    char m[0xac];
};

class C681cCb {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4();
    virtual void v5(const CVerList68 &);
    char m[0x11c - 0xb4];
};

class C084a681c : public C681cBase, public C681cCb {
public:
    void Resp_GetHWVersion(const CHBString &swVer, const CHBString &hwVer, const int &res, int err) __asm__("FUN_084a681c");

private:
    CHBString m_11c;
};

void C084a681c::Resp_GetHWVersion(const CHBString &swVer, const CHBString &hwVer, const int &res, int err)
{
    CHBTrace trace(&trace_681c);
    trace.info(s_681c_1, err, swVer.c_str(), hwVer.c_str(), res);
    CVerList68 list;
    CVerItem68 item;
    if (err != 0 || res != 0) {
        item.m_0 = m_11c;
        item.m_4 = s_681c_err;
        item.m_8 = 1;
        list.push(item);
    } else {
        item.m_0 = strAdd68(m_11c, CHBString(s_681c_sw));
        item.m_4 = swVer;
        item.m_8 = 1;
        list.push(item);
        item.m_0 = strAdd68(m_11c, CHBString(s_681c_hw));
        item.m_4 = hwVer;
        item.m_8 = 0;
        list.push(item);
    }
    v5(list);
}
