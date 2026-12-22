/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN7SList16C1Ev=0x084a85ac _ZN7SList16D1Ev=0x084aae90 _ZN6S20ObjC1Ev=0x087323f0 _ZN6S20ObjD1Ev=0x087322e0 _ZN9SDialRespC1Ev=0x087370b8 _ZN9SDialRespD1Ev=0x08737078 _ZN7SFBListC1Ev=0x08732720 _ZN7SFBListD1Ev=0x08732308 _ZN6SFItemC1Ev=0x0907c17c _ZN7SCWItemC1Ev=0x0907bcd8 _ZN7SCFItemC1Ev=0x0907bef4 _ZN9SCallCapsC1ERKS_=0x08f7c190 _ZN9SCallCapsD1Ev=0x08f7c1a4 _ZN7SCFListC1Ev=0x08732700 _ZN7SCFListD1Ev=0x08732410 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo tr_09d06260 __asm__("d_09d06260");
extern const CHBTraceInfo tr_09d06230 __asm__("d_09d06230");
extern const CHBTraceInfo tr_09d06248 __asm__("d_09d06248");
extern const CHBTraceInfo tr_09d062e4 __asm__("d_09d062e4");
extern const CHBTraceInfo tr_09d06170 __asm__("d_09d06170");
extern const CHBTraceInfo tr_09d069c0 __asm__("d_09d069c0");
extern const CHBTraceInfo tr_09d0623c __asm__("d_09d0623c");
extern const CHBTraceInfo tr_09d060ec __asm__("d_09d060ec");
extern const CHBTraceInfo tr_09d06104 __asm__("d_09d06104");
extern const CHBTraceInfo tr_09d060f8 __asm__("d_09d060f8");
extern const char str_096f6b0c[] __asm__("s_096f6b0c");
extern const char str_096f4c28[] __asm__("s_096f4c28");
extern const char str_096f4c40[] __asm__("s_096f4c40");
extern const char str_096f4c70[] __asm__("s_096f4c70");
extern const char str_096f6b3c[] __asm__("s_096f6b3c");
extern const char str_096f6b5c[] __asm__("s_096f6b5c");
extern const char str_096f6b7c[] __asm__("s_096f6b7c");
extern const char str_096f6b9c[] __asm__("s_096f6b9c");
extern const char str_096f6bd0[] __asm__("s_096f6bd0");
extern const char str_096f6c08[] __asm__("s_096f6c08");
extern const char str_096f6c30[] __asm__("s_096f6c30");
extern const char str_096f6c58[] __asm__("s_096f6c58");
extern const char str_096f6c80[] __asm__("s_096f6c80");
extern const char str_096f6ca8[] __asm__("s_096f6ca8");
extern const char str_096f6cd0[] __asm__("s_096f6cd0");
extern const char str_096f6cf8[] __asm__("s_096f6cf8");
extern const char str_096f6d20[] __asm__("s_096f6d20");
extern const char str_096f6d48[] __asm__("s_096f6d48");
extern const char str_096f6d70[] __asm__("s_096f6d70");
extern const char str_096f6d9c[] __asm__("s_096f6d9c");
extern const char str_096f6dc8[] __asm__("s_096f6dc8");
extern const char str_096f6df0[] __asm__("s_096f6df0");
extern const char str_096f6e18[] __asm__("s_096f6e18");
extern const char str_096f6e40[] __asm__("s_096f6e40");
extern const char str_096f6e68[] __asm__("s_096f6e68");
extern const char str_096f6e90[] __asm__("s_096f6e90");
extern const char str_096f6eb8[] __asm__("s_096f6eb8");
extern const char str_096f6ee4[] __asm__("s_096f6ee4");
extern const char str_096f6814[] __asm__("s_096f6814");
extern const char str_096f6f18[] __asm__("s_096f6f18");
extern const char str_096f6f60[] __asm__("s_096f6f60");
extern const char str_096f73f4[] __asm__("s_096f73f4");
extern const char str_096f7414[] __asm__("s_096f7414");
extern const char str_096f7440[] __asm__("s_096f7440");
extern const char str_096f7470[] __asm__("s_096f7470");
extern const char str_096f74b8[] __asm__("s_096f74b8");
extern const char str_096f71ac[] __asm__("s_096f71ac");
extern const char str_096f71cc[] __asm__("s_096f71cc");
extern const char str_096f71f8[] __asm__("s_096f71f8");
extern const char str_096f7228[] __asm__("s_096f7228");
extern const char str_096f7260[] __asm__("s_096f7260");
extern const char str_096f7298[] __asm__("s_096f7298");
extern const char str_096f72cc[] __asm__("s_096f72cc");
extern const char str_096f7304[] __asm__("s_096f7304");
extern const char str_096f7338[] __asm__("s_096f7338");
extern const char str_096f734c[] __asm__("s_096f734c");
extern const char str_096f7360[] __asm__("s_096f7360");
extern const char str_096f73a8[] __asm__("s_096f73a8");
extern const char str_096f69a8[] __asm__("s_096f69a8");
extern const char str_096f69c4[] __asm__("s_096f69c4");
extern const char str_096f6a54[] __asm__("s_096f6a54");
extern const char str_096f6a90[] __asm__("s_096f6a90");
extern const char str_096f615c[] __asm__("s_096f615c");
extern const char str_096f6188[] __asm__("s_096f6188");
extern const char str_096f61b8[] __asm__("s_096f61b8");
extern const char str_096f6200[] __asm__("s_096f6200");
extern const char str_096f6224[] __asm__("s_096f6224");
extern const char str_096f6260[] __asm__("s_096f6260");
extern const char str_096f629c[] __asm__("s_096f629c");
extern const char str_096f62d0[] __asm__("s_096f62d0");
extern const char str_096f6300[] __asm__("s_096f6300");
extern const char str_096f6330[] __asm__("s_096f6330");
extern const char str_096f636c[] __asm__("s_096f636c");
extern const char str_096f63a4[] __asm__("s_096f63a4");
extern const char str_096f63cc[] __asm__("s_096f63cc");
extern const char str_096f6428[] __asm__("s_096f6428");
extern const char str_096f646c[] __asm__("s_096f646c");
extern const char str_096f64a8[] __asm__("s_096f64a8");
extern const char str_096f64dc[] __asm__("s_096f64dc");
extern const char str_096f6514[] __asm__("s_096f6514");
extern const char str_096f6544[] __asm__("s_096f6544");
extern const char str_096f6598[] __asm__("s_096f6598");
extern const char str_096f65c4[] __asm__("s_096f65c4");
extern const char str_096f5dd8[] __asm__("s_096f5dd8");
extern const char str_096f5e08[] __asm__("s_096f5e08");
extern const char str_096f5e28[] __asm__("s_096f5e28");
extern const char str_096f5e3c[] __asm__("s_096f5e3c");
extern const char str_096f5e50[] __asm__("s_096f5e50");
extern const char str_096f5e60[] __asm__("s_096f5e60");
extern const char str_096f5e78[] __asm__("s_096f5e78");
extern const char str_096f5e8c[] __asm__("s_096f5e8c");
extern const char str_096f5ea4[] __asm__("s_096f5ea4");
extern const char str_096f5eb4[] __asm__("s_096f5eb4");
extern const char str_096f5ec8[] __asm__("s_096f5ec8");
extern const char str_096f5eec[] __asm__("s_096f5eec");
extern const char str_096f5efc[] __asm__("s_096f5efc");
extern const char str_096f5f0c[] __asm__("s_096f5f0c");
extern const char str_096f5f1c[] __asm__("s_096f5f1c");
extern const char str_096f5f2c[] __asm__("s_096f5f2c");
extern const char str_096f5f3c[] __asm__("s_096f5f3c");
extern const char str_096f5f4c[] __asm__("s_096f5f4c");
extern const char str_096f5f5c[] __asm__("s_096f5f5c");
extern const char str_096f5f70[] __asm__("s_096f5f70");
extern const char str_096f5f8c[] __asm__("s_096f5f8c");
extern const char str_096f5fa0[] __asm__("s_096f5fa0");
extern const char str_096fba38[] __asm__("s_096fba38");
extern const char str_096fba64[] __asm__("s_096fba64");
extern const char str_096fba90[] __asm__("s_096fba90");
extern const char str_096fbac0[] __asm__("s_096fbac0");
extern const char str_096fbaf4[] __asm__("s_096fbaf4");
extern const char str_096fbb1c[] __asm__("s_096fbb1c");
extern const char str_096fbb44[] __asm__("s_096fbb44");
extern const char str_096fbb94[] __asm__("s_096fbb94");
extern const char str_096fbba0[] __asm__("s_096fbba0");
extern const char str_096fbbf8[] __asm__("s_096fbbf8");
extern const char str_096fbc2c[] __asm__("s_096fbc2c");
extern const char str_096fbc60[] __asm__("s_096fbc60");
extern const char str_096fbca8[] __asm__("s_096fbca8");
extern const char str_096fbcf0[] __asm__("s_096fbcf0");
extern const char str_096fbd30[] __asm__("s_096fbd30");
extern const char str_096fbd7c[] __asm__("s_096fbd7c");
extern const char str_096f6fac[] __asm__("s_096f6fac");
extern const CHBString g_empty_09a6b4c0 __asm__("d_09a6b4c0");
extern const CHBString g_str_09d06054 __asm__("d_09d06054");

struct SList16 {
    int m[4];
    SList16();
    ~SList16();
    void append(const int &) __asm__("FUN_084c39d0");
};

struct SCWItem {
    int m_0;
    unsigned char m_4;
    unsigned char pad[3];
    SCWItem();
};

struct S20Obj {
    int m[5];
    S20Obj();
    ~S20Obj();
    void append(const SCWItem &) __asm__("FUN_089827e4");
};

struct SFItem {
    int m_0;
    int m_4;
    unsigned char m_8;
    unsigned char pad[3];
    SFItem();
};

struct SFBList {
    int m[6];
    SFBList();
    ~SFBList();
    void append(const SFItem &) __asm__("FUN_08980834");
    void clear() __asm__("FUN_08980c5c");
    SFItem &at(int) __asm__("FUN_0897ef3c");
};

struct SCFItem {
    int m_0;
    int m_4;
    CHBString m_8;
    unsigned char m_c;
    unsigned char m_d;
    unsigned char m_e;
    SCFItem();
};

struct SCFList {
    int count;
    int m[6];
    const SCFItem &at(int) const __asm__("FUN_0897efac");
    SCFList();
    ~SCFList();
    void append(const SCFItem &) __asm__("FUN_089822c8");
};

struct SDialResp {
    char pad0[20];
    SCFList m_14;
    SFBList m_30;
    char pad1[88 - 48 - 24];
    SDialResp();
    ~SDialResp();
};

struct SIntListA {
    int count;
    const int &at(int) const __asm__("FUN_0897f9a4");
};

struct SIntListB {
    int count;
    const int &at(int) const __asm__("FUN_0897fc34");
};

struct SIntListD {
    int count;
    const int &at(int) const __asm__("FUN_0897f9d8");
};

struct SIntListE {
    int count;
    const int &at(int) const __asm__("FUN_08073230");
};

struct SStringList {
    int count;
    const CHBString &at(int) const __asm__("FUN_080643b4");
};

struct SIntListC {
    int count;
    const int &at(int) const __asm__("FUN_0897fa0c");
};

struct SCallCaps {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    SCallCaps(const SCallCaps &);
    ~SCallCaps();
};

struct SPhoneInfo {
    char pad0[0x140];
    SCallCaps m_140;
    char pad1[0x19c - 0x164];
    int m_19c;
};

struct SPhoneDevice {
    char pad0[20];
    SPhoneInfo *m_14;
};

struct SMessageList {
    int count;
    const char &at(int) const __asm__("FUN_0832be04");
};

struct STemperatureLimits {
    int m_0;
    int m_4;
    int m_8;
};

struct SPhoneFsm {
    char pad0[0x234];
    int m_234;
};

struct SSub7c {
    int m_0;
    int get() const { return m_0; }
};

struct SServiceStatus {
    int m_0;
    int m_4;
    CHBString m_8;
    unsigned char m_c;
};

struct SServiceStatusList {
    int count;
    const SServiceStatus &at(int) const __asm__("FUN_0897ef74");
};

extern "C" int F0897bf5c(void *, const int &, const CHBString &) __asm__("FUN_0897bf5c");

struct SSub6c {
    int m_0;
    int m_4;
    int getMode() const { return m_4; }
};

struct CPhone804 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(const int &); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(const int &); virtual void v19();
    virtual void v20(); virtual void v21(const int &); virtual void v22(); virtual void v23();
    virtual void v24(int); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(const int &, const SDialResp &);
    virtual void v56(); virtual void v57(const int &); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(const S20Obj &, const int &);
    virtual void v65(const SCFList &, const int &);
    virtual void v66(const SFBList &, const int &);
    virtual void v67(const int &, const int &, const int &);
    char pad0[0x6c - 4];
    SSub6c m_6c;
    unsigned char m_74;
    char pad6[0x7c - 0x75];
    SSub7c m_7c;
    char pad1[0x25c - 0x80];
    char m_25c[0x3fc - 0x25c];
    char m_3fc[0x420 - 0x3fc];
    void *m_420;
    char pad4[0x4e4 - 0x424];
    void *m_4e4;
    char pad2[0x4f4 - 0x4e8];
    SPhoneFsm *m_4f4;
    char pad7[0x5d0 - 0x4f8];
    void *m_5d0;
    void *m_5d4;
    char pad5[0xd84 - 0x5d8];
    char m_d84[0xda8 - 0xd84];
    char m_da8[0xe24 - 0xda8];
    STemperatureLimits m_e24;
    char pad8[0xf40 - 0xe30];
    int m_f40;
    char pad3[0xf48 - 0xf44];
    SFBList m_f48;
    char pad10[0xf74 - 0xf60];
    int m_f74;
    char pad9[0x1008 - 0xf78];
    int m_1008;
    void requestCallWaiting(const int &mode, const unsigned char &cls) __asm__("FUN_089804b4");
    void requestCLIR(const int &state) __asm__("FUN_0897d4a4");
    void callBarringResult(int err, int sub, int unused, const SIntListA *lA, const SIntListB *lB, const SIntListC *lC, const CHBString *tag) __asm__("FUN_08980860");
    void callForwardResult(int err, int sub, int unused, const SIntListA *lA, const SIntListD *lD, const SStringList *numbers, const SIntListE *types, const SIntListC *lC, const SIntListE *times, const CHBString *tag) __asm__("FUN_089822f4");
    void requestCallForward(const SCFList &list) __asm__("FUN_0897ffb0");
    int callCount() __asm__("FUN_0897e8a8");
    int activeCallCount() __asm__("FUN_0897e5f4");
    int holdCallCount() __asm__("FUN_0897e7dc");
    int firstCallId() __asm__("FUN_0897e83c");
    int callState(unsigned char id) __asm__("FUN_0897e6e8");
    int isHeldByResponse(const int &id) __asm__("FUN_0897f1f4");
    int canHangupEnhanced(const int &id) __asm__("FUN_0897e548");
    void requestHangupCall(const int &callId) __asm__("FUN_0897f268");
    void responseIoctrl(int domain, int opType, int id, const int *error, const SMessageList *messages) __asm__("FUN_0897eb70");
    void forward(const int &status, const CHBString &number) { F0897bf5c(m_4e4, status, number); }
    void serviceStatusResult(const SServiceStatusList *list) __asm__("FUN_08980c8c");
    void callWaitingResult(int err, int sub, int unused, const SIntListA *lA, const SIntListC *lC, const CHBString *tag) __asm__("FUN_08982810");
};

struct CPhonePersistence {
    char pad0[28];
    CPhone804 *m_1c;
    int m_20;
    void write(int ns, long long key, int value) __asm__("FUN_08588fe0");
    void onValue(int ns, long long key, int value, const int *error) __asm__("FUN_0898707c");
};

extern "C" void F09226560(SPhoneFsm *) __asm__("FUN_09226560");
extern "C" void F092270ac(SPhoneFsm *) __asm__("FUN_092270ac");
extern "C" void F092261e8(SPhoneFsm *) __asm__("FUN_092261e8");
extern "C" void F09227744(SPhoneFsm *) __asm__("FUN_09227744");
extern "C" void F09226074(SPhoneFsm *) __asm__("FUN_09226074");
extern "C" void F09225e24(SPhoneFsm *) __asm__("FUN_09225e24");
extern "C" void F09225bd4(SPhoneFsm *) __asm__("FUN_09225bd4");
extern "C" void F08993868(void *, int) __asm__("FUN_08993868");
extern "C" void F0913bda8(void *, const int &, const int &) __asm__("FUN_0913bda8");
extern "C" int F0897a924() __asm__("FUN_0897a924");
extern "C" int F089838ac(void *) __asm__("FUN_089838ac");
extern "C" int F08983ab4(void *, const int &, const SList16 &, const CHBString &) __asm__("FUN_08983ab4");
extern "C" int F08983b6c(void *, const int &, const int &, const CHBString &, unsigned char, const SList16 &, unsigned char, const CHBString &) __asm__("FUN_08983b6c");
extern "C" int F0897bf08(void *, const int &, const int &, const CHBString &, unsigned char, const SList16 &, unsigned char) __asm__("FUN_0897bf08");
extern "C" void F0921c1a4(void *, const int &) __asm__("FUN_0921c1a4");
extern "C" int F0897c188(void *) __asm__("FUN_0897c188");
extern "C" int F0897c020(void *) __asm__("FUN_0897c020");
extern "C" int F0897c23c(void *) __asm__("FUN_0897c23c");
extern "C" int F0897bfe0(void *, int) __asm__("FUN_0897bfe0");
extern "C" void F0897bc14(void *) __asm__("FUN_0897bc14");
extern "C" void F0919a178(void *, int) __asm__("FUN_0919a178");
extern "C" void F0919a1b4(void *, int) __asm__("FUN_0919a1b4");
extern "C" void F0919a138(void *, const int &) __asm__("FUN_0919a138");
extern "C" void F0919a0f8(void *, const int &) __asm__("FUN_0919a0f8");
extern "C" int F0897be4c(void *, const int &, const SList16 &) __asm__("FUN_0897be4c");
extern "C" void F08588fe0(void *, int, int, int, int) __asm__("FUN_08588fe0");
extern "C" void F0897baf8(void *) __asm__("FUN_0897baf8");
extern "C" int F089839b0(void *, const int &, const int &, const CHBString &) __asm__("FUN_089839b0");
extern "C" int F0897be90(void *, const int &, const int &) __asm__("FUN_0897be90");
extern "C" int F0806d7e8(const CHBString &, const CHBString &) __asm__("FUN_0806d7e8");
extern "C" int F087335b0(SFBList *, const SFBList &) __asm__("FUN_087335b0");
extern "C" int F08733468(SCFList *, const SCFList &) __asm__("FUN_08733468");
extern "C" int F08733318(SDialResp *, const S20Obj &) __asm__("FUN_08733318");
extern "C" int F0898fa7c(void *, const int &, const int &) __asm__("FUN_0898fa7c");
extern "C" int F0897de48(CPhone804 *, int) __asm__("FUN_0897de48");

void CPhone804::requestCallWaiting(const int &mode, const unsigned char &cls) {
    CHBTrace trace(&tr_09d06260);
    trace.info(str_096f6b0c, mode, cls);
    int m = 7;
    switch (mode) {
    case 0: m = 0; break;
    case 1: m = 1; break;
    case 2: m = 2; break;
    }
    SList16 list;
    if (cls & 1)
        list.append(0);
    if ((cls >> 1) & 1)
        list.append(1);
    if ((cls >> 2) & 1)
        list.append(2);
    if ((cls >> 3) & 1)
        list.append(3);
    if (F089838ac(m_25c)) {
        S20Obj obj;
        v64(obj, 6);
    } else {
        F08983ab4(m_25c, m, list, CHBString(g_empty_09a6b4c0));
        F0897be4c(m_4e4, m, list);
    }
}

void CPhone804::requestCLIR(const int &state) {
    CHBTrace trace(&tr_09d06230);
    trace.info(str_096f4c28, state);
    int a8 = 0;
    int a12 = 2;
    if (m_6c.getMode() == 3) {
        v67(a8, a12, 7);
        trace.error(str_096f4c40);
        return;
    }
    int mode = 7;
    int param = 0;
    switch (state) {
    case 0:
        mode = 1;
        param = 0;
        F08588fe0(m_d84, 4, 0x30002, 0, 0);
        F0897baf8(m_d84);
        m_1008 = 0;
        break;
    case 1:
        mode = 1;
        param = 1;
        F08588fe0(m_d84, 4, 0x30002, 0, 1);
        F0897baf8(m_d84);
        m_1008 = 1;
        break;
    case 2:
        mode = 1;
        param = 2;
        F08588fe0(m_d84, 4, 0x30002, 0, 2);
        F0897baf8(m_d84);
        m_1008 = 2;
        break;
    case 3:
        mode = 2;
        param = 0;
        break;
    default:
        v67(a8, a12, 7);
        trace.error(str_096f4c70, state);
        return;
    }
    if (F089838ac(m_25c)) {
        v67(a8, a12, 6);
    } else {
        F089839b0(m_25c, mode, param, CHBString(g_empty_09a6b4c0));
        F0897be90(m_4e4, mode, param);
    }
}

void CPhone804::callBarringResult(int err, int sub, int unused, const SIntListA *lA, const SIntListB *lB, const SIntListC *lC, const CHBString *tag) {
    CHBTrace trace(&tr_09d060ec);
    SDialResp dialResp;
    SFBList fbList;
    trace.info(str_096f6b3c);
    for (int i = 0; i < lA->count; ++i) {
        SFItem item;
        trace.info(str_096f6b5c);
        trace.info(str_096f6b7c, i);
        trace.info(str_096f6b5c);
        if (lA->at(i) == 1) {
            item.m_0 = 1;
            trace.info(str_096f6b9c);
        } else {
            item.m_0 = 0;
            trace.info(str_096f6bd0);
        }
        switch (lB->at(i)) {
        case 0: item.m_4 = 1; trace.info(str_096f6c08); break;
        case 1: item.m_4 = 2; trace.info(str_096f6c30); break;
        case 2: item.m_4 = 3; trace.info(str_096f6c58); break;
        case 3: item.m_4 = 4; trace.info(str_096f6c80); break;
        case 4: item.m_4 = 5; trace.info(str_096f6ca8); break;
        case 5: item.m_4 = 6; trace.info(str_096f6cd0); break;
        case 6: item.m_4 = 7; trace.info(str_096f6cf8); break;
        case 7: item.m_4 = 8; trace.info(str_096f6d20); break;
        case 8: item.m_4 = 10; trace.info(str_096f6d48); break;
        case 9: item.m_4 = 0; trace.info(str_096f6d70); break;
        }
        switch (lC->at(i)) {
        case 0: item.m_8 = 1; trace.info(str_096f6d9c); break;
        case 1: item.m_8 = 2; trace.info(str_096f6dc8); break;
        case 2: item.m_8 = 4; trace.info(str_096f6df0); break;
        case 3: item.m_8 = 8; trace.info(str_096f6e18); break;
        case 4: item.m_8 = 16; trace.info(str_096f6e40); break;
        case 5: item.m_8 = 32; trace.info(str_096f6e68); break;
        case 6: item.m_8 = 64; trace.info(str_096f6e90); break;
        case 7: item.m_8 = 128; trace.info(str_096f6eb8); break;
        case 8: item.m_8 = 255; trace.info(str_096f6ee4); break;
        }
        fbList.append(item);
    }
    trace.info(str_096f6814);
    if (F0806d7e8(*tag, g_str_09d06054)) {
        F087335b0(&dialResp.m_30, fbList);
        v55(F0898fa7c(m_4e4, err, sub), dialResp);
        trace.info(str_096f6f18);
    } else {
        v66(fbList, F0897de48(this, err));
        trace.info(str_096f6f60);
    }
}

void CPhone804::callWaitingResult(int err, int sub, int unused, const SIntListA *lA, const SIntListC *lC, const CHBString *tag) {
    CHBTrace trace(&tr_09d060f8);
    SDialResp dialResp;
    S20Obj cwList;
    trace.info(str_096f73f4);
    for (int i = 0; i < lA->count; ++i) {
        SCWItem item;
        trace.info(str_096f6b5c);
        trace.info(str_096f6b7c, i);
        trace.info(str_096f6b5c);
        if (lA->at(i) == 1) {
            item.m_0 = 1;
            trace.info(str_096f7414);
        } else {
            item.m_0 = 0;
            trace.info(str_096f7440);
        }
        switch (lC->at(i)) {
        case 0: item.m_4 = 1; trace.info(str_096f6d9c); break;
        case 1: item.m_4 = 2; trace.info(str_096f6dc8); break;
        case 2: item.m_4 = 4; trace.info(str_096f6df0); break;
        case 3: item.m_4 = 8; trace.info(str_096f6e18); break;
        case 4: item.m_4 = 16; trace.info(str_096f6e40); break;
        case 5: item.m_4 = 32; trace.info(str_096f6e68); break;
        case 6: item.m_4 = 64; trace.info(str_096f6e90); break;
        case 7: item.m_4 = 128; trace.info(str_096f6eb8); break;
        case 8: item.m_4 = 255; trace.info(str_096f6ee4); break;
        }
        cwList.append(item);
    }
    trace.info(str_096f6814);
    if (F0806d7e8(*tag, g_str_09d06054)) {
        F08733318(&dialResp, cwList);
        v55(F0898fa7c(m_4e4, err, sub), dialResp);
        trace.info(str_096f7470);
    } else {
        v64(cwList, F0897de48(this, err));
        trace.info(str_096f74b8);
    }
}

void CPhone804::callForwardResult(int err, int sub, int unused, const SIntListA *lA, const SIntListD *lD, const SStringList *numbers, const SIntListE *types, const SIntListC *lC, const SIntListE *times, const CHBString *tag) {
    CHBTrace trace(&tr_09d06104);
    SDialResp dialResp;
    SCFList cfList;
    trace.info(str_096f71ac);
    for (int i = 0; i < lA->count; ++i) {
        SCFItem item;
        trace.info(str_096f6b5c);
        trace.info(str_096f6b7c, i);
        trace.info(str_096f6b5c);
        if (lA->at(i) == 1) {
            item.m_0 = 1;
            trace.info(str_096f71cc);
        } else {
            item.m_0 = 0;
            trace.info(str_096f71f8);
        }
        switch (lD->at(i)) {
        case 0: item.m_4 = 0; trace.info(str_096f7228); break;
        case 1: item.m_4 = 1; trace.info(str_096f7260); break;
        case 2: item.m_4 = 2; trace.info(str_096f7298); break;
        case 3: item.m_4 = 3; trace.info(str_096f72cc); break;
        case 4: item.m_4 = 4; trace.info(str_096f7304); break;
        case 5: item.m_4 = 5; trace.info(str_096f7228); break;
        }
        const CHBString &number = numbers->at(i);
        item.m_8 = number;
        switch (lC->at(i)) {
        case 0: item.m_c = 1; trace.info(str_096f6d9c); break;
        case 1: item.m_c = 2; trace.info(str_096f6dc8); break;
        case 2: item.m_c = 4; trace.info(str_096f6df0); break;
        case 3: item.m_c = 8; trace.info(str_096f6e18); break;
        case 4: item.m_c = 16; trace.info(str_096f6e40); break;
        case 5: item.m_c = 32; trace.info(str_096f6e68); break;
        case 6: item.m_c = 64; trace.info(str_096f6e90); break;
        case 7: item.m_c = 128; trace.info(str_096f6eb8); break;
        case 8: item.m_c = 255; trace.info(str_096f6ee4); break;
        }
        item.m_d = types->at(i);
        trace.info(str_096f7338, item.m_d);
        item.m_e = times->at(i);
        trace.info(str_096f734c, item.m_e);
        cfList.append(item);
    }
    trace.info(str_096f6814);
    if (F0806d7e8(*tag, g_str_09d06054)) {
        F08733468(&dialResp.m_14, cfList);
        v55(F0898fa7c(m_4e4, err, sub), dialResp);
        trace.info(str_096f7360);
    } else {
        v65(cfList, F0897de48(this, err));
        trace.info(str_096f73a8);
    }
}

void CPhone804::requestCallForward(const SCFList &list) {
    CHBTrace trace(&tr_09d06248);
    trace.info(str_096f69a8);
    int i;
    for (i = 0; i < list.count; ++i) {
        if (trace.isEnabled(64)) {
            const int &status = list.at(i).m_0;
            const int &condition = list.at(i).m_4;
            const char *number = list.at(i).m_8.c_str();
            unsigned char cls = list.at(i).m_c;
            unsigned char type = list.at(i).m_d;
            unsigned char time = list.at(i).m_e;
            trace.debug(str_096f69c4, i, status, condition, number, cls, type, time);
        }
    }
    if (m_6c.getMode() == 3) {
        SCFList empty;
        v65(empty, 7);
        trace.error(str_096f6a54);
        return;
    }
    int status;
    switch (list.at(0).m_0) {
    case 0: status = 0; break;
    case 1: status = 1; break;
    case 2: status = 2; break;
    case 3: status = 3; break;
    case 4: status = 4; break;
    default: status = 7; break;
    }
    SList16 classes;
    for (i = 0; i < list.count; ++i) {
        switch (list.at(i).m_c) {
        case 1:
            classes.append(0);
            break;
        case 2:
            classes.append(1);
            break;
        case 4:
            classes.append(2);
            break;
        case 8:
            if (list.count == 1)
                classes.append(3);
            else
                trace.info(str_096f6a90);
            break;
        case 16:
            classes.append(4);
            break;
        case 32:
            classes.append(5);
            break;
        case 64:
            classes.append(6);
            break;
        case 128:
            classes.append(7);
            break;
        case 255:
            classes.append(0);
            classes.append(1);
            classes.append(2);
            break;
        default:
            classes.append(0);
            classes.append(1);
            classes.append(2);
            classes.append(4);
            classes.append(5);
            classes.append(6);
            classes.append(7);
            break;
        }
    }
    int condition;
    switch (list.at(0).m_4) {
    case 0: condition = 0; break;
    case 1: condition = 1; break;
    case 2: condition = 2; break;
    case 3: condition = 3; break;
    case 4: condition = 4; break;
    default: condition = 5; break;
    }
    if (F089838ac(m_25c)) {
        SCFList empty;
        v65(empty, 6);
    } else {
        {
            const CHBString &number = list.at(0).m_8;
            unsigned char type = list.at(0).m_d;
            unsigned char time = list.at(0).m_e;
            F08983b6c(m_25c, status, condition, number, type, classes, time, CHBString(g_empty_09a6b4c0));
        }
        {
            const CHBString &number = list.at(0).m_8;
            unsigned char type = list.at(0).m_d;
            unsigned char time = list.at(0).m_e;
            F0897bf08(m_4e4, status, condition, number, type, classes, time);
        }
    }
}

void CPhone804::requestHangupCall(const int &callId) {
    CHBTrace trace(&tr_09d062e4);
    trace.info(str_096f615c, callId);
    int enhanced = 0;
    int release = 0;
    SPhoneInfo *info = ((SPhoneDevice *)m_4e4)->m_14;
    int version = info->m_19c;
    SCallCaps caps(info->m_140);
    if (version == 2) {
        enhanced = caps.m_c;
        release = caps.m_1c;
    }
    if (callCount() <= 0) {
        v57(0);
        trace.info(str_096f6188);
    } else {
        m_f40 = 1;
        if (((m_74 >> 2) & 1) && isHeldByResponse(callId)) {
            F0921c1a4(m_5d0, 4);
            F0897c188(m_4e4);
            trace.info(str_096f61b8);
        } else if (callId == 255) {
            F0921c1a4(m_5d0, 4);
            F0897c020(m_4e4);
            trace.info(str_096f6200);
        } else if (callId == 254) {
            if (activeCallCount() > 1) {
                F0921c1a4(m_5d0, 4);
                if (release)
                    F0897bfe0(m_4e4, 0);
                else
                    F0897c020(m_4e4);
                trace.info(str_096f6224);
            } else if (holdCallCount() > 1) {
                F0921c1a4(m_5d0, 4);
                F0897c23c(m_4e4);
                trace.info(str_096f6260);
            }
        } else if (callId == 0) {
            if (callCount() == 1) {
                F0921c1a4(m_5d0, 4);
                F0897bfe0(m_4e4, firstCallId());
                trace.info(str_096f629c);
            } else {
                F0921c1a4(m_5d0, 4);
                F0897c23c(m_4e4);
                trace.info(str_096f62d0);
            }
        } else if (callCount() == 1) {
            switch (callState(callId)) {
            case 5:
            case 6:
                F0921c1a4(m_5d0, 4);
                F0897c23c(m_4e4);
                trace.info(str_096f6300);
                break;
            case 2:
                F0897bc14(m_420);
                trace.info(str_096f6330);
            case 3:
            case 4:
                F0921c1a4(m_5d0, 4);
                if (release)
                    F0897bfe0(m_4e4, 0);
                else
                    F0897c020(m_4e4);
                trace.info(str_096f636c);
                break;
            case 1:
                F0921c1a4(m_5d0, 4);
                F0897bfe0(m_4e4, callId);
                trace.info(str_096f63a4);
                break;
            case 0:
                trace.info(str_096f63cc);
                v57(0);
                break;
            }
        } else if (enhanced && canHangupEnhanced(callId)) {
            F0921c1a4(m_5d0, 4);
            F0897bfe0(m_4e4, callId);
            trace.info(str_096f6428, callId);
        } else {
            switch (callState(callId)) {
            case 1:
            case 5:
            case 6:
                F0921c1a4(m_5d0, 4);
                F0897c23c(m_4e4);
                trace.info(str_096f646c);
                break;
            case 2:
                F0897bc14(m_420);
                trace.info(str_096f6330);
            case 3:
                F0921c1a4(m_5d0, 4);
                if (release) {
                    if (enhanced) {
                        F0897bfe0(m_4e4, callId);
                        trace.info(str_096f64a8, callId);
                    } else {
                        F0897bfe0(m_4e4, 0);
                        trace.info(str_096f64dc);
                    }
                } else {
                    F0897c020(m_4e4);
                }
                trace.info(str_096f6514);
                break;
            case 4:
                F0921c1a4(m_5d0, 4);
                if (enhanced) {
                    F0897bfe0(m_4e4, callId);
                    trace.info(str_096f6544, callId);
                } else {
                    if (release)
                        F0897bfe0(m_4e4, 0);
                    else
                        F0897c020(m_4e4);
                    trace.info(str_096f6598);
                }
                break;
            case 0:
                trace.info(str_096f65c4);
                v57(0);
                break;
            }
        }
    }
}

void CPhone804::responseIoctrl(int domain, int opType, int id, const int *error, const SMessageList *messages) {
    CHBTrace trace(&tr_09d06170);
    int i = 0;
    trace.info(str_096f5dd8);
    if (domain != 2) {
        trace.info(str_096f5e08);
        return;
    }
    if (*error != 0) {
        switch (*error) {
        case 1: trace.info(str_096f5e28); break;
        case 2: trace.info(str_096f5e3c); break;
        case 3: trace.info(str_096f5e50); break;
        case 4: trace.info(str_096f5e60); break;
        case 5: trace.info(str_096f5e78); break;
        case 6: trace.info(str_096f5e8c); break;
        default: trace.info(str_096f5ea4); break;
        }
        return;
    }
    for (; messages->count > i; ++i) {
        switch (messages->at(i)) {
        case 0:
            trace.info(str_096f5eb4);
            break;
        case 1:
            trace.info(str_096f5ec8);
            v21(0);
            F0919a178(m_da8, 1);
            F0919a1b4(m_da8, 0);
            F0919a138(m_da8, 3);
            F0919a0f8(m_da8, 0);
            break;
        case 2:
            trace.info(str_096f5eec);
            v21(1);
            F0919a178(m_da8, 1);
            F0919a1b4(m_da8, 1);
            F0919a138(m_da8, 3);
            F0919a0f8(m_da8, 0);
            break;
        case 3:
            trace.info(str_096f5efc);
            F0919a0f8(m_da8, 1);
            break;
        case 4:
            trace.info(str_096f5f0c);
            F0919a0f8(m_da8, 2);
            break;
        case 5:
            trace.info(str_096f5f1c);
            F0919a0f8(m_da8, 3);
            break;
        case 6:
            trace.info(str_096f5f2c);
            F0919a178(m_da8, 1);
            F0919a138(m_da8, 1);
            break;
        case 7:
            trace.info(str_096f5f3c);
            F0919a178(m_da8, 1);
            F0919a138(m_da8, 2);
            break;
        case 16:
            trace.info(str_096f5f4c);
            F0919a178(m_da8, 1);
            v21(0);
            F0919a138(m_da8, 3);
            F0919a0f8(m_da8, 0);
            break;
        case 17:
            trace.info(str_096f5f5c);
            F0919a178(m_da8, 1);
            F0919a138(m_da8, 4);
            break;
        case 20:
            trace.info(str_096f5f70);
            v21(0);
            F0919a178(m_da8, 0);
            F0919a138(m_da8, 3);
            break;
        case 24:
            trace.info(str_096f5f8c);
            break;
        case 25:
            trace.info(str_096f5fa0);
            break;
        }
    }
}

void CPhonePersistence::onValue(int ns, long long key, int value, const int *error) {
    CHBTrace trace(&tr_09d069c0);
    if (ns == 0) {
        if (*error == 0) {
            switch (key) {
            case 0x20641:
                if (value) {
                    trace.info(str_096fba38, value);
                    F09226560(m_1c->m_4f4);
                } else {
                    trace.info(str_096fba64, value);
                    F08993868(m_1c->m_3fc, 0);
                    m_1c->v5(0);
                    m_1c->m_4f4->m_234 = 0;
                    trace.info(str_096fba90);
                    F0913bda8(m_1c->m_5d4, 1, 0);
                    F09226074(m_1c->m_4f4);
                }
                break;
            case 0x20627:
                trace.info(str_096fbac0, value);
                if (value)
                    F092270ac(m_1c->m_4f4);
                else
                    F092261e8(m_1c->m_4f4);
                break;
            case 0x20640: {
                trace.info(str_096fbaf4, value);
                CPhone804 *phone = m_1c;
                if (phone->m_7c.get() == 1 && value == 0) {
                    F09227744(phone->m_4f4);
                    F08993868(m_1c->m_3fc, 0);
                } else {
                    F09226074(phone->m_4f4);
                }
                break;
            }
            case 0x2044b: {
                unsigned delay = (unsigned char)value;
                trace.info(str_096fbb1c, delay);
                if (delay > 1) {
                    trace.info(str_096fbb44);
                    delay = 1;
                }
                m_1c->v18(delay);
                break;
            }
            }
        } else {
            trace.info(str_096fbb94, *error);
            if (key == 0x20627) {
                trace.info(str_096fbba0);
                write(0, key, 1);
                F092270ac(m_1c->m_4f4);
            }
        }
    } else if (ns == 4) {
        int err = *error;
        if (err == 0) {
            switch (key) {
            case 0x5000: {
                STemperatureLimits &limits = m_1c->m_e24;
                if (limits.m_4 == F0897a924() || limits.m_4 > value) {
                    limits.m_4 = value;
                    trace.info(str_096fbbf8, value);
                }
                break;
            }
            case 0x5001: {
                STemperatureLimits &limits = m_1c->m_e24;
                if (limits.m_8 == F0897a924() || limits.m_8 < value) {
                    limits.m_8 = value;
                    trace.info(str_096fbc2c, value);
                }
                break;
            }
            case 0x30001:
                if (value == 0 && m_20 == 2)
                    m_1c->v24(0);
                else
                    m_1c->v24(1);
                F09225e24(m_1c->m_4f4);
                break;
            case 0x30002:
                m_1c->m_1008 = value;
                break;
            }
        } else if (err == 2) {
            switch (key) {
            case 0x5000:
                write(4, key, F0897a924());
                trace.error(str_096fbc60);
                break;
            case 0x5001:
                write(4, key, F0897a924());
                trace.error(str_096fbca8);
                break;
            case 0x30001:
                if (m_20 == 2) {
                    m_1c->v24(0);
                    write(4, key, 0);
                } else {
                    m_1c->v24(1);
                    write(4, key, 1);
                }
                F09225e24(m_1c->m_4f4);
                break;
            case 0x30002:
                write(4, key, 0);
                break;
            }
        } else {
            trace.info(str_096fbb94, err);
        }
    } else if (ns == 3) {
        if (*error == 0) {
            if (key == 0x11000f) {
                m_20 = value;
                if (value == 4) {
                    m_1c->m_f74 = 1;
                    trace.info(str_096fbcf0, value);
                } else {
                    m_1c->m_f74 = 0;
                    trace.info(str_096fbd30, value);
                }
                F09225bd4(m_1c->m_4f4);
            }
        } else {
            if (key == 0x11000f) {
                m_1c->m_f74 = 0;
                m_20 = -1;
                trace.error(str_096fbd7c);
                F09225bd4(m_1c->m_4f4);
            }
        }
    }
}

void CPhone804::serviceStatusResult(const SServiceStatusList *list) {
    CHBTrace trace(&tr_09d0623c);
    m_f48.clear();
    for (int i = 0; i < list->count; ++i) {
        if (trace.isEnabled(64)) {
            const int &status = list->at(i).m_0;
            const int &reason = list->at(i).m_4;
            const char *number = list->at(i).m_8.c_str();
            unsigned char cls = list->at(i).m_c;
            trace.debug(str_096f6fac, i, status, reason, number, cls);
        }
    }
    if (list->count > 1) {
        v66(m_f48, 7);
        return;
    }
    int first = 0;
    SFItem item;
    m_f48.append(item);
    m_f48.at(first).m_8 = list->at(first).m_c;
    int status = 7;
    switch (list->at(first).m_0) {
    case 2:
        status = 2;
        break;
    case 0:
        status = 1;
        m_f48.at(first).m_0 = 1;
        break;
    case 1:
        status = 0;
        m_f48.at(first).m_0 = 0;
        break;
    default:
        m_f48.clear();
        v66(m_f48, 7);
        return;
    }
    int reason = list->at(first).m_4;
    switch (reason) {
    case 10:
        m_f48.at(first).m_4 = reason;
        forward(status, list->at(first).m_8);
        break;
    case 12:
        m_f48.at(first).m_4 = reason;
        forward(status, list->at(first).m_8);
        break;
    default:
        m_f48.clear();
        v66(m_f48, 7);
        return;
    }
}
