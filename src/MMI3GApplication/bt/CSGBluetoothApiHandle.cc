/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN13CArg_0848164cC1Ev=0x0848164c _ZN13CArg_0848164cD1Ev=0x08481674 _ZN13CArg_08481be4C1Ev=0x08481be4 _ZN13CArg_08481be4D1Ev=0x08481c0c _ZN13CArg_08481d18C1Ev=0x08481d18 _ZN13CArg_08481d18D1Ev=0x08481d40 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CTelDevApi.h"

class CArg_0848164c {
public:
    CArg_0848164c();
    ~CArg_0848164c();
    int value() __asm__("FUN_08481694");

private:
    char m_0[12];
};

class CArg_08481be4 {
public:
    CArg_08481be4();
    ~CArg_08481be4();
    int value() __asm__("FUN_08481c2c");

private:
    char m_0[12];
};

class CArg_08481d18 {
public:
    CArg_08481d18();
    ~CArg_08481d18();
    int value() __asm__("FUN_08481d60");

private:
    char m_0[12];
};

class CSGBluetoothApi {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void Resp_BSS_GAP_SendHCICommand(const CHBString &, const int &, int, int);
    virtual void s15();
    virtual void Resp_BssGapDeviceDisconnected(const CHBString &, const int &, int);
    virtual void Resp_BssGapPairingError(const CHBString &, const int &, int);
    void HandleResp_BSS_GAP_SendHCICommand(CBSSArgs *msg, int gcf, int x) __asm__("FUN_08481aac");
    void HandleEvnt_BssGapDeviceDisconnected(CBSSArgs *msg) __asm__("FUN_08481c3c");
    void HandleEvnt_BssGapPairingError(CBSSArgs *msg) __asm__("FUN_08481d70");
};

extern const CHBTraceInfo trace_BSS_GAP_SendHCICommand __asm__("d_09cdc9d4");
extern const char msg_BSS_GAP_SendHCICommand[] __asm__("s_0951f604");
extern const char name_0951f64c[] __asm__("s_0951f64c");
extern const char name_0951f48c[] __asm__("s_0951f48c");
extern const CHBTraceInfo trace_BssGapDeviceDisconnected __asm__("d_09cdc9bc");
extern const char msg_BssGapDeviceDisconnected[] __asm__("s_0951f68c");
extern const char name_0951f6c4[] __asm__("s_0951f6c4");
extern const char name_0951f6cc[] __asm__("s_0951f6cc");
extern const CHBTraceInfo trace_BssGapPairingError __asm__("d_09cdc9b0");
extern const char msg_BssGapPairingError[] __asm__("s_0951f6d4");

void CSGBluetoothApi::HandleResp_BSS_GAP_SendHCICommand(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_BSS_GAP_SendHCICommand);
    trace.info(msg_BSS_GAP_SendHCICommand, gcf);
    CHBString s0;
    CArg_0848164c a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getString(name_0951f64c, &s0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0951f48c, &a0))
            gcf = 1;
    }
    Resp_BSS_GAP_SendHCICommand(s0, a0.value(), gcf, x);
}

void CSGBluetoothApi::HandleEvnt_BssGapDeviceDisconnected(CBSSArgs *msg)
{
    CHBTrace trace(&trace_BssGapDeviceDisconnected);
    trace.info(msg_BssGapDeviceDisconnected);
    int gcf = 0;
    CHBString s0;
    CArg_08481be4 a0;
    int ok0 = 0;
    if (msg->getString(name_0951f6c4, &s0))
        ok0 = 1;
    int good0 = ok0 != 0;
    if (!good0 || !msg->getArg(name_0951f6cc, &a0))
        gcf = 1;
    Resp_BssGapDeviceDisconnected(s0, a0.value(), gcf);
}

void CSGBluetoothApi::HandleEvnt_BssGapPairingError(CBSSArgs *msg)
{
    CHBTrace trace(&trace_BssGapPairingError);
    trace.info(msg_BssGapPairingError);
    int gcf = 0;
    CHBString s0;
    CArg_08481d18 a0;
    int ok0 = 0;
    if (msg->getString(name_0951f6c4, &s0))
        ok0 = 1;
    int good0 = ok0 != 0;
    if (!good0 || !msg->getArg(name_0951f6cc, &a0))
        gcf = 1;
    Resp_BssGapPairingError(s0, a0.value(), gcf);
}
