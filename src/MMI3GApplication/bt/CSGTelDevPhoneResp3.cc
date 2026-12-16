/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringpLEPKc=0x08078aec */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CTelDevApi.h"

extern const CHBTraceInfo tracePhoneResp3 __asm__("d_09cddca4");
extern const char msgPhoneResp7f60[] __asm__("s_0952f0cc");
extern const char msgFacilityLock[] __asm__("s_0952f3c0");
extern const char msgFacilityLockErr[] __asm__("s_0952f3e4");
extern const char msgSetMuteStateErr[] __asm__("s_0952f524");
extern const int noRequestIdResp3 __asm__("d_09931fc8");

class CPhoneResp3Ctx {
public:
    virtual ~CPhoneResp3Ctx();
    int m_val;
};

class CPhoneResp3Base {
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
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual int mapResult(int a, int b);
    char m_4[16];
};

class CPhoneResp3Sub {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(const int &v); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55();
    virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59();
    virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63();
    virtual void s64(); virtual void s65(); virtual void s66(); virtual void s67();
    virtual void s68();
    virtual void s69(const int &res, const int &a, const int &b, const int &c, const int &d);
    virtual void s70(); virtual void s71(); virtual void s72(); virtual void s73();
    virtual void s74(); virtual void s75(); virtual void s76(); virtual void s77();
    virtual void s78(); virtual void s79(); virtual void s80(); virtual void s81();
    virtual void s82(); virtual void s83(); virtual void s84(); virtual void s85();
    virtual void s86(); virtual void s87(); virtual void s88(); virtual void s89();
    virtual void s90(const int &res);
    void notifyErr(unsigned int code) __asm__("FUN_084d3fb4");
};

class CPhoneResp3 : public CPhoneResp3Base, public CPhoneResp3Sub {
public:
    void f084a7f60(const int &a, const int &b, const int &c, const int &d, const int &e, int f) __asm__("FUN_084a7f60");
    void Resp_SetMuteState(const int &a, int b, CPhoneResp3Ctx *ctx) __asm__("FUN_084a8a94");
};

void CPhoneResp3::f084a7f60(const int &a, const int &b, const int &c, const int &d, const int &e, int f)
{
    CHBTrace trace(&tracePhoneResp3);
    trace.info(msgPhoneResp7f60, a, b, c, d, e, f);
    s69(mapResult(e, f), a, b, c, d);
}

void CPhoneResp3::Resp_SetMuteState(const int &a, int b, CPhoneResp3Ctx *ctx)
{
    CHBTrace trace(&tracePhoneResp3);
    if (ctx == 0) {
        trace.error(msgSetMuteStateErr);
        notifyErr(0x8000001dU);
        return;
    }
    if (b == 0 && a == 0)
        s16(ctx->m_val);
    else
        s16(0);
    s90(mapResult(a, b));
    delete ctx;
}

typedef int (*MapFnResp3)(void *, int, int);
typedef void (*CbFn1Resp3)(void *, const int *);

class CPhoneResp3FL {
public:
    void *callbacks() { return (char *)this + 20; }
    void Resp_FacilityLock(const int &a, int b, CPhoneResp3Ctx *ctx) __asm__("FUN_084a85d4");

private:
    char m_0[0x28c];
    int m_28c;
};

void CPhoneResp3FL::Resp_FacilityLock(const int &a, int b, CPhoneResp3Ctx *ctx)
{
    CHBTrace trace(&tracePhoneResp3);
    trace.info(msgFacilityLock);
    if (ctx == 0) {
        trace.error(msgFacilityLockErr);
        int c1 = 5;
        (*(CbFn1Resp3 *)(*(char **)callbacks() + 0x130))(callbacks(), &c1);
        int c2 = 5;
        (*(CbFn1Resp3 *)(*(char **)callbacks() + 0x160))(callbacks(), &c2);
    } else {
        int vthis = *(int *)this;
        if (ctx->m_val != 0) {
            m_28c = noRequestIdResp3;
            char *vt = *(char **)callbacks() + 0xfc;
            int code = (*(MapFnResp3 *)(vthis + 0x1d0))(this, a, b);
            (*(CbFn1Resp3 *)(vt + 52))(callbacks(), &code);
        } else {
            char *vt = *(char **)callbacks() + 0x13c;
            int code = (*(MapFnResp3 *)(vthis + 0x1d0))(this, a, b);
            (*(CbFn1Resp3 *)(vt + 36))(callbacks(), &code);
        }
        delete ctx;
    }
}

extern const CHBTraceInfo traceDriverInfo __asm__("d_09cddd88");
extern const char msgDriverInfo[] __asm__("s_09532fe8");
extern const char nameDriverInfoName[] __asm__("s_095324ec");
extern const char nameDriverInfoVer[] __asm__("s_0953262c");

class CPhoneApiDriverInfo {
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
    virtual void v56();
    virtual void Evnt_PhoneEvDriverInfo(const CHBString &name, const CHBString &ver, int err);
    void HandleEvnt_PhoneEvDriverInfo(CBSSArgs *msg) __asm__("FUN_084af5c4");
};

void CPhoneApiDriverInfo::HandleEvnt_PhoneEvDriverInfo(CBSSArgs *msg)
{
    CHBTrace trace(&traceDriverInfo);
    trace.info(msgDriverInfo);
    int err = 0;
    CHBString s0;
    CHBString s1;
    int ok0 = 0;
    if (msg->getString(nameDriverInfoName, &s0))
        ok0 = 1;
    int good0 = ok0 != 0;
    if (!good0 || !msg->getString(nameDriverInfoVer, &s1))
        err = 1;
    Evnt_PhoneEvDriverInfo(s0, s1, err);
}

extern "C" const unsigned char *atByteHex(const int *list, int idx) __asm__("FUN_08085ec0");

void bytesToHexString(void *self, const int *list, CHBString *out) __asm__("FUN_084bc20c");
void bytesToHexString(void *self, const int *list, CHBString *out)
{
    int n = *list;
    for (int i = 0; i < n; i++) {
        unsigned char b = *atByteHex(list, i);
        unsigned char hi = b >> 4;
        unsigned char lo = b & 15;
        char buf[3];
        buf[0] = (hi <= 9) ? (hi + 48) : (hi + 55);
        buf[1] = (lo <= 9) ? (lo + 48) : (lo + 55);
        buf[2] = 0;
        *out += buf;
    }
}
