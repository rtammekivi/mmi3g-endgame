/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11CProfList08C1Ev=0x0847fd40 _ZN11CProfList08D1Ev=0x08480550 _ZN10CSvcIdLs08C1Ev=0x0806244c _ZN10CSvcIdLs08D1Ev=0x080624a4 _ZN11CProfItem08C1Ev=0x08f6d364 _ZN11CProfItem08D1Ev=0x08f6d3a6 _ZN10CHistList0C1Ev=0x0847fc84 _ZN10CHistList0D1Ev=0x084805a4 _ZN10CHistItem0C1Ev=0x08489164 _ZN10CHistItem0D1Ev=0x08489188 _ZN10CStrList0fC1Ev=0x080642b0 _ZN10CStrList0fD1Ev=0x0804d4b0 _ZN11CBoolList0fC1Ev=0x08480038 _ZN11CBoolList0fD1Ev=0x08480528 _ZN10CSvcList12C1Ev=0x0848012c _ZN10CSvcList12D1Ev=0x084804d0 _ZN10CSvcItem12C1Ev=0x08489208 _ZN10CSvcItem12D1Ev=0x08489250 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace_btdev __asm__("d_09cdc998");
extern const char s_0864_1[] __asm__("s_0951ee24");
extern const char s_0864_warn1[] __asm__("s_0951eeb4");
extern const char s_0864_warn2[] __asm__("s_0951ef00");
extern const char s_0c50_1[] __asm__("s_0951ef4c");
extern const char s_0c50_warn[] __asm__("s_0951efcc");
extern const char msg_0f3c_1[] __asm__("s_0951f024");
extern const char msg_0f3c_empty[] __asm__("s_0951e800");
extern const char msg_0f3c_warn[] __asm__("s_0951f06c");
extern const char s_1294_1[] __asm__("s_0951f0c0");
extern const char s_1294_sppdun[] __asm__("s_0951f140");
extern const char s_1294_warn[] __asm__("s_0951f148");
extern const char s_1294_err[] __asm__("s_0951f1a8");

struct StrListBtDev {
    int m_count;
    int size() const { return m_count; }
    const CHBString &at(int i) const __asm__("FUN_0806c590");
};

struct IntList08 {
    int m_count;
    int size() const { return m_count; }
    const unsigned int &at(int i) const __asm__("FUN_080a0610");
};

struct CProfItem08 {
    CProfItem08();
    ~CProfItem08();
    short m_0;
    unsigned char m_2;
    unsigned char m_3;
};

struct CProfList08 {
    CProfList08();
    ~CProfList08();
    void push(const CProfItem08 &) __asm__("FUN_0848083c");
    char m[16];
};

struct CSvcIdLs08 {
    CSvcIdLs08();
    ~CSvcIdLs08();
    void push(const unsigned short &) __asm__("FUN_08064768");
    char m[16];
};

struct CHistItem0 {
    CHistItem0();
    ~CHistItem0();
    int setDev(const CHBString &) __asm__("FUN_08f6eac4");
    char m_0[20];
    unsigned short m_14;
    short m_16;
};

struct CHistList0 {
    CHistList0();
    ~CHistList0();
    void push(const CHistItem0 &) __asm__("FUN_08480c28");
    char m[36];
};

struct SvcEntry0f {
    unsigned short m_0;
    int m_4;
};

struct SvcList0f {
    int m_count;
    int size() const { return m_count; }
    const SvcEntry0f &at(int i) const __asm__("FUN_084806a8");
};

struct CStrList0f {
    CStrList0f();
    ~CStrList0f();
    void push(const CHBString &) __asm__("FUN_08064d54");
    char m[16];
};

struct CBoolList0f {
    CBoolList0f();
    ~CBoolList0f();
    void push(const int &) __asm__("FUN_08480f10");
    char m[16];
};

struct CBtApi0f {
    int Call_BSS_GAP_EnabledServicesSet(const CBoolList0f &, const CStrList0f &, int) __asm__("FUN_084831fc");
};

struct BoolList12 {
    int m_count;
    int size() const { return m_count; }
    const int &at(int i) const __asm__("FUN_08480674");
};

struct CSvcItem12 {
    CSvcItem12();
    ~CSvcItem12();
    short m_0;
    int m_4;
};

struct CSvcList12 {
    CSvcList12();
    ~CSvcList12();
    void push(const CSvcItem12 &) __asm__("FUN_0848126c");
    char m[20];
};

extern "C" unsigned short F08485fe0_u(const CHBString &) __asm__("FUN_08485fe0");
extern "C" short F08485fe0_s(const CHBString &) __asm__("FUN_08485fe0");
extern "C" CHBString mapService0f(const SvcEntry0f &) __asm__("FUN_08486038");
extern "C" int strEq0f(const CHBString &, const CHBString &) __asm__("FUN_0806d7e8");
extern "C" int F0813706c(const CHBString &, const CHBString &) __asm__("FUN_0813706c");

class CBtDevBase {
public:
    virtual void b0();
    char m[0xac];
};

class CBtDevCb {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(const int &, const CHistList0 &);
    virtual void v17(const int &, const CProfList08 &, const CSvcIdLs08 &);
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23();
    virtual void v24(const CSvcList12 &, const int &);
};

class C0848BtDev : public CBtDevBase, public CBtDevCb {
public:
    void Resp_BSS_GAP_ServiceListGet(const StrListBtDev &svcNames, const StrListBtDev &profNames, const IntList08 &vers, const int &res, int err) __asm__("FUN_08480864");
    void RespConnectionHistoryGet(const StrListBtDev &devs, const StrListBtDev &svcs, const int &res, int err) __asm__("FUN_08480c50");
    void Resp_BSS_GAP_SupportedServicesGet(const BoolList12 &enables, const StrListBtDev &svcs, const int &res, int err) __asm__("FUN_08481294");
};

class C08480f3c {
public:
    void requestSetEnabledServices(const SvcList0f &list) __asm__("FUN_08480f3c");

private:
    char m_0[20];
    CBtApi0f m_api;
};

void C0848BtDev::Resp_BSS_GAP_ServiceListGet(const StrListBtDev &svcNames, const StrListBtDev &profNames, const IntList08 &vers, const int &res, int err)
{
    CHBTrace trace(&trace_btdev);
    trace.info(s_0864_1, err, svcNames.size(), profNames.size(), vers.size(), res);
    CProfList08 outProfs;
    CSvcIdLs08 outSvcs;
    int r = res;
    if (err != 0) {
        r = 4;
    } else if (res == 0) {
        if (profNames.size() == vers.size()) {
            CProfItem08 item;
            int i;
            for (i = 0; i < profNames.size(); i++) {
                item.m_0 = F08485fe0_u(profNames.at(i));
                item.m_2 = (unsigned char)(vers.at(i) >> 8);
                item.m_3 = (unsigned char)vers.at(i);
                if (item.m_0 != -1)
                    outProfs.push(item);
                else
                    trace.warning(s_0864_warn1, profNames.at(i).c_str());
            }
            for (i = 0; i < svcNames.size(); i++) {
                unsigned short s = F08485fe0_u(svcNames.at(i));
                if (s != 0xffff)
                    outSvcs.push(s);
                else
                    trace.warning(s_0864_warn2, svcNames.at(i).c_str());
            }
        } else {
            r = 4;
        }
    }
    v17(r, outProfs, outSvcs);
}

void C0848BtDev::RespConnectionHistoryGet(const StrListBtDev &devs, const StrListBtDev &svcs, const int &res, int err)
{
    CHBTrace trace(&trace_btdev);
    trace.info(s_0c50_1, err, devs.size(), svcs.size(), res);
    CHistList0 out;
    if (err != 0 || devs.size() != svcs.size()) {
        v16(4, out);
    } else {
        for (int i = 0; i < devs.size(); i++) {
            CHistItem0 item;
            item.setDev(devs.at(i));
            unsigned short svc = F08485fe0_u(svcs.at(i));
            item.m_14 = svc;
            if (svc != 0xffff)
                out.push(item);
            else
                trace.warning(s_0c50_warn, devs.at(i).c_str(), svcs.at(i).c_str());
        }
        v16(res, out);
    }
}

void C08480f3c::requestSetEnabledServices(const SvcList0f &list)
{
    CHBTrace trace(&trace_btdev);
    trace.info(msg_0f3c_1, list.size());
    CStrList0f names;
    CBoolList0f flags;
    for (int i = 0; i < list.size(); i++) {
        CHBString s = mapService0f(list.at(i));
        if (strEq0f(s, CHBString(msg_0f3c_empty))) {
            trace.warning(msg_0f3c_warn, list.at(i).m_0);
        } else {
            names.push(s);
            flags.push(list.at(i).m_4 == 1);
        }
    }
    m_api.Call_BSS_GAP_EnabledServicesSet(flags, names, 0);
}

void C0848BtDev::Resp_BSS_GAP_SupportedServicesGet(const BoolList12 &enables, const StrListBtDev &svcs, const int &res, int err)
{
    CHBTrace trace(&trace_btdev);
    trace.info(s_1294_1, err, enables.size(), svcs.size(), res);
    CSvcList12 out;
    int r = (err != 0) ? 4 : res;
    if (r == 0) {
        if (enables.size() == svcs.size()) {
            for (int i = 0; i < enables.size(); i++) {
                CSvcItem12 item;
                item.m_4 = (enables.at(i) == 1);
                item.m_0 = F08485fe0_s(svcs.at(i));
                if (F0813706c(svcs.at(i), CHBString(s_1294_sppdun))) {
                    if (item.m_0 != -1)
                        out.push(item);
                    else
                        trace.warning(s_1294_warn, svcs.at(i).c_str());
                }
            }
        } else {
            trace.error(s_1294_err);
            r = 4;
        }
    }
    v24(out, r);
}
