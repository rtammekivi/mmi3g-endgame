/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CDDErrorInfoD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceProcessStatusPower __asm__("d_09d00efc");
extern const char s_0969ca38[] __asm__("s_0969ca38");
extern const char s_0969ca58[] __asm__("s_0969ca58");
extern const char s_0969c22c[] __asm__("s_0969c22c");
extern const char s_0969ca88[] __asm__("s_0969ca88");
extern const char d_0969914c[] __asm__("d_0969914c");
extern const char d_09699150[] __asm__("d_09699150");
extern const char s_0969caac[] __asm__("s_0969caac");
extern const char s_0969cad4[] __asm__("s_0969cad4");
extern const char s_0969caec[] __asm__("s_0969caec");
extern const char s_0969cb20[] __asm__("s_0969cb20");
extern const char s_0969cb38[] __asm__("s_0969cb38");
extern const char s_0969cb5c[] __asm__("s_0969cb5c");
extern const char s_0969cb8c[] __asm__("s_0969cb8c");
extern const char s_0969cbb4[] __asm__("s_0969cbb4");
extern const char s_0969cbd0[] __asm__("s_0969cbd0");
extern const char s_0969cbf0[] __asm__("s_0969cbf0");
extern const char s_0969cc18[] __asm__("s_0969cc18");

extern unsigned char g_ddPowerRetries __asm__("d_09a5029c");

struct CDDErrorInfo {
    char m_0[24];
    ~CDDErrorInfo();
};

struct CDDValue {
    int get() __asm__("FUN_0809d03c");
};

struct CDDPowerAttribute {
    char m_pad0[0x1d8];
    CDDValue m_requested;
    char m_pad1d9[0x1f0 - 0x1d9];
    CDDValue m_current;

    unsigned char getErrorCode() __asm__("FUN_080b40c0");
    CDDErrorInfo getErrorInfo() __asm__("FUN_08409f6c");
};

struct CDDModel {
    CDDPowerAttribute *power() __asm__("FUN_09203e70");
};

class CDDPresCtrlBase {
public:
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual void reinit();
    char m_pad4[16];
};

class CDDDisplayHandler {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void setPowerState(const int &state);
};

class CDataDisplayPresCtrl : public CDDPresCtrlBase, public CDDDisplayHandler {
public:
    void processStatusPower(int error) __asm__("FUN_088c534c");
    int isAllNotified() __asm__("FUN_088bc784");
    void setMainState(int s) __asm__("FUN_088c3440");
    void continueInit() __asm__("FUN_088c04a0");
    void resetMembers() __asm__("FUN_088bfd2c");
    void startTimer(int id, int ms) __asm__("FUN_088bd5ac");
    void sendPowerRequest(const int &mode, int b) __asm__("FUN_088c03a0");
    void handleError(const unsigned char &code, const CDDErrorInfo &info) __asm__("FUN_088c3d88");

    char m_pad18[0x198 - 24];
    CDDModel *m_model;
    char m_pad19c[0x21c - 0x19c];
    int m_mainState;
    int m_initState;
    char m_pad224[0x2bc - 0x224];
    int m_requestedPower;
    int m_powerNotified;
    char m_pad2c4[0x2e0 - 0x2c4];
    int m_powerDownPending;
};

void CDataDisplayPresCtrl::processStatusPower(int error)
{
    CHBTrace trace(&traceProcessStatusPower);
    if (error == 0) {
        int requested = m_model->power()->m_requested.get();
        int current = m_model->power()->m_current.get();
        trace.info(s_0969ca38, requested, current);
        if ((requested | current) == 0) {
            if (m_powerNotified == 0) {
                trace.warning(s_0969ca58);
                m_powerNotified = 1;
                if (isAllNotified()) {
                    m_mainState = 2;
                    trace.warning(s_0969c22c);
                    setMainState(1);
                }
            } else {
                trace.warning(s_0969ca88);
            }
        } else {
            int on = (m_requestedPower == 1) & (current == 1);
            int off;
            if (on || (off = (m_requestedPower == 2) & (current == 2))) {
                trace.info(s_0969caac, m_requestedPower == 1 ? d_0969914c : d_09699150);
                g_ddPowerRetries = 0;
                switch (current) {
                case 1:
                    trace.info(s_0969cad4);
                    if (m_initState == 5) {
                        m_initState = 6;
                        trace.warning(s_0969caec);
                        continueInit();
                    }
                    break;
                case 2:
                    trace.info(s_0969cb20);
                    setPowerState(1);
                    if (m_initState == 3) {
                        m_initState = 4;
                        trace.warning(s_0969caec);
                        continueInit();
                        break;
                    }
                    if (m_powerDownPending) {
                        m_powerDownPending = 0;
                        if (m_mainState != 3) {
                            trace.warning(s_0969cb38);
                            resetMembers();
                        } else {
                            trace.warning(s_0969cb5c);
                        }
                    } else {
                        trace.warning(s_0969cb8c);
                    }
                    return;
                default:
                    trace.error(s_0969cbb4);
                    resetMembers();
                    reinit();
                    startTimer(0, 200);
                    return;
                }
            } else if (g_ddPowerRetries < 6) {
                g_ddPowerRetries++;
                trace.warning(s_0969cbd0, m_requestedPower, g_ddPowerRetries);
                sendPowerRequest(m_requestedPower, 0);
            } else {
                trace.error(s_0969cbf0);
                g_ddPowerRetries = 0;
                setPowerState(3);
                startTimer(0, 200);
            }
        }
    } else {
        trace.warning(s_0969cc18);
        CDDPowerAttribute *err = m_model->power();
        unsigned char code = err->getErrorCode();
        CDDErrorInfo info = err->getErrorInfo();
        handleError(code, info);
    }
}
