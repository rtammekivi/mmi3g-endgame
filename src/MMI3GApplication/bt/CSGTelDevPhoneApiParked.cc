/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CIntList54C1Ev=0x08099b5c _ZN10CIntList54D1Ev=0x080728e0 _ZN10CStrList45C1Ev=0x080642b0 _ZN10CStrList45D1Ev=0x0804d4b0 _ZN10CStateLs45C1Ev=0x084b332c _ZN10CStateLs45D1Ev=0x084b33ac _ZN9CResObj45C1Ev=0x084ac52c _ZN9CResObj45D1Ev=0x084ac554 _ZN9CRsnObj45C1Ev=0x084acda0 _ZN9CRsnObj45D1Ev=0x084acdc8 _ZN8CListA54C1Ev=0x084b34ec _ZN8CListA54D1Ev=0x084b356c _ZN8CListB54C1Ev=0x084b369c _ZN8CListB54D1Ev=0x084b371c _ZN8CListC54C1Ev=0x084b384c _ZN8CListC54D1Ev=0x084b38cc _ZN8CListD54C1Ev=0x084b39fc _ZN8CListD54D1Ev=0x084b3a7c _ZN8CListE54C1Ev=0x084b3bac _ZN8CListE54D1Ev=0x084b3c2c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace_45c4 __asm__("d_09cde16c");
extern const char s_45c4_1[] __asm__("s_0953425c");
extern const char s_45c4_count[] __asm__("s_0953366c");
extern const char s_45c4_state[] __asm__("s_095342a0");
extern const char s_45c4_code[] __asm__("s_095342ac");
extern const char s_45c4_name[] __asm__("s_095342b8");
extern const char s_45c4_short[] __asm__("s_095342c4");
extern const char s_45c4_res[] __asm__("s_09532364");
extern const char s_45c4_rsn[] __asm__("s_0953259c");

extern const CHBTraceInfo trace_5434 __asm__("d_09cddd7c");
extern const char s_5434_1[] __asm__("s_095342d4");
extern const CHBTraceInfo trace_5750 __asm__("d_09cde0dc");
extern const char s_5750_1[] __asm__("s_09534398");
extern const char s_5434_k0[] __asm__("s_09534304");
extern const char s_5434_k1[] __asm__("s_09534314");
extern const char s_5434_k2[] __asm__("s_09534324");
extern const char s_5434_k3[] __asm__("s_09533674");
extern const char s_5434_k4[] __asm__("s_09534334");
extern const char s_5434_k5[] __asm__("s_09534348");
extern const char s_5434_k6[] __asm__("s_09534358");
extern const char s_5434_k7[] __asm__("s_09534368");
extern const char s_5434_k8[] __asm__("s_09534378");
extern const char s_5434_k9[] __asm__("s_0953438c");

struct CIntList54 { CIntList54(); ~CIntList54(); char m[16]; };
struct CStrList45 { CStrList45(); ~CStrList45(); char m[16]; };
struct CStateLs45 { CStateLs45(); ~CStateLs45(); const void *get() __asm__("FUN_084b4548"); char m[44]; };
struct CResObj45 { CResObj45(); ~CResObj45(); int get() __asm__("FUN_084ac584"); char m[12]; };
struct CRsnObj45 { CRsnObj45(); ~CRsnObj45(); int get() __asm__("FUN_084acde8"); char m[12]; };
struct CListA54 { CListA54(); ~CListA54(); const void *get() __asm__("FUN_084b49e8"); char m[44]; };
struct CListB54 { CListB54(); ~CListB54(); const void *get() __asm__("FUN_084b4c5c"); char m[44]; };
struct CListC54 { CListC54(); ~CListC54(); const void *get() __asm__("FUN_084b4ed0"); char m[44]; };
struct CListD54 { CListD54(); ~CListD54(); const void *get() __asm__("FUN_084b5144"); char m[44]; };
struct CListE54 { CListE54(); ~CListE54(); const void *get() __asm__("FUN_084b53b8"); char m[44]; };

struct CMsgPhoneApi {
    int getInt(const char *, int *) __asm__("FUN_08f71190");
    int getIntList(const char *, CIntList54 *) __asm__("FUN_08f71a28");
    int getObjList(const char *, void *) __asm__("FUN_08f71310");
    int getStrList(const char *, CStrList45 *) __asm__("FUN_08f71964");
    int getObj(const char *, void *) __asm__("FUN_08f71230");
};

#define V4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#define V8(p) V4(p##a) V4(p##b)
#define V16(p) V8(p##a) V8(p##b)
#define V32(p) V16(p##a) V16(p##b)

class CPhoneApiCb {
public:
    V8(a) V4(b) virtual void c0();
    virtual void v13(const int &, const void *, const CStrList45 &, const CStrList45 &, const CStrList45 &, const int &, const int &, int, void *);
    V4(d) virtual void e0();
    virtual void v19(const CIntList54 &, const void *, const void *, const CStrList45 &, const CIntList54 &,
                     const CStrList45 &, const CIntList54 &, const void *, const void *, const void *,
                     const int &, int, void *);
    V32(f) V4(g) virtual void h0(); virtual void h1();
    virtual void v58(const CIntList54 &, const void *, const void *, const CStrList45 &, const CIntList54 &,
                     const CStrList45 &, const CIntList54 &, const void *, const void *, const void *, int);
    void HandleResp_ReadOperatorList(CMsgPhoneApi *msg, int gcfResult, void *ctx) __asm__("FUN_084b45c4");
    void HandleEvnt_PhoneEvCalllist(CMsgPhoneApi *msg) __asm__("FUN_084b5434");
    void HandleResp_GetCallList(CMsgPhoneApi *msg, int gcfResult, void *ctx) __asm__("FUN_084b5750");
};

void CPhoneApiCb::HandleResp_ReadOperatorList(CMsgPhoneApi *msg, int gcfResult, void *ctx)
{
    CHBTrace trace(&trace_45c4);
    trace.info(s_45c4_1, gcfResult);
    int count = 0;
    CStateLs45 states;
    CStrList45 codes;
    CStrList45 names;
    CStrList45 shortNames;
    CResObj45 resObj;
    CRsnObj45 rsnObj;
    if (gcfResult == 0) {
        bool ok = true;
        ok = ok && msg->getInt(s_45c4_count, &count);
        ok = ok && msg->getObjList(s_45c4_state, &states);
        ok = ok && msg->getStrList(s_45c4_code, &codes);
        ok = ok && msg->getStrList(s_45c4_name, &names);
        ok = ok && msg->getStrList(s_45c4_short, &shortNames);
        ok = ok && msg->getObj(s_45c4_res, &resObj);
        ok = ok && msg->getObj(s_45c4_rsn, &rsnObj);
        if (!ok)
            gcfResult = 1;
    }
    v13(count, states.get(), codes, names, shortNames, resObj.get(), rsnObj.get(), gcfResult, ctx);
}

void CPhoneApiCb::HandleEvnt_PhoneEvCalllist(CMsgPhoneApi *msg)
{
    CHBTrace trace(&trace_5434);
    trace.info(s_5434_1);
    int gcfResult = 0;
    CIntList54 callIds;
    CListA54 callStates;
    CListB54 callTypes;
    CStrList45 numbers;
    CIntList54 numTypes;
    CStrList45 callNames;
    CIntList54 confs;
    CListC54 rhStates;
    CListD54 relCauses;
    CListE54 modes;
    bool ok = true;
    ok = ok && msg->getIntList(s_5434_k0, &callIds);
    ok = ok && msg->getObjList(s_5434_k1, &callStates);
    ok = ok && msg->getObjList(s_5434_k2, &callTypes);
    ok = ok && msg->getStrList(s_5434_k3, &numbers);
    ok = ok && msg->getIntList(s_5434_k4, &numTypes);
    ok = ok && msg->getStrList(s_5434_k5, &callNames);
    ok = ok && msg->getIntList(s_5434_k6, &confs);
    ok = ok && msg->getObjList(s_5434_k7, &rhStates);
    ok = ok && msg->getObjList(s_5434_k8, &relCauses);
    ok = ok && msg->getObjList(s_5434_k9, &modes);
    if (!ok)
        gcfResult = 1;
    v58(callIds, callStates.get(), callTypes.get(), numbers, numTypes, callNames, confs,
        rhStates.get(), relCauses.get(), modes.get(), gcfResult);
}

void CPhoneApiCb::HandleResp_GetCallList(CMsgPhoneApi *msg, int gcfResult, void *ctx)
{
    CHBTrace trace(&trace_5750);
    trace.info(s_5750_1, gcfResult);
    CIntList54 callIds;
    CListA54 callStates;
    CListB54 callTypes;
    CStrList45 numbers;
    CIntList54 numTypes;
    CStrList45 callNames;
    CIntList54 confs;
    CListC54 rhStates;
    CListD54 relCauses;
    CListE54 modes;
    CResObj45 resObj;
    if (gcfResult == 0) {
        bool ok = true;
        ok = ok && msg->getIntList(s_5434_k0, &callIds);
        ok = ok && msg->getObjList(s_5434_k1, &callStates);
        ok = ok && msg->getObjList(s_5434_k2, &callTypes);
        ok = ok && msg->getStrList(s_5434_k3, &numbers);
        ok = ok && msg->getIntList(s_5434_k4, &numTypes);
        ok = ok && msg->getStrList(s_5434_k5, &callNames);
        ok = ok && msg->getIntList(s_5434_k6, &confs);
        ok = ok && msg->getObjList(s_5434_k7, &rhStates);
        ok = ok && msg->getObjList(s_5434_k8, &relCauses);
        ok = ok && msg->getObjList(s_5434_k9, &modes);
        ok = ok && msg->getObj(s_45c4_res, &resObj);
        if (!ok)
            gcfResult = 1;
    }
    v19(callIds, callStates.get(), callTypes.get(), numbers, numTypes, callNames, confs,
        rhStates.get(), relCauses.get(), modes.get(), resObj.get(), gcfResult, ctx);
}
