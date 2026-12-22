/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CPMMEMediaRecorderPresCtrl.h"

void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const CHBTraceInfo traceRecorderCINH __asm__("d_09cf9870");
extern const char sTrue[] __asm__("s_096059f0");
extern const char sFalse[] __asm__("s_096059f8");
extern const char sContactOn[] __asm__("s_09605a00");
extern const char sContactOff[] __asm__("s_09605a20");
extern const char sMmiState[] __asm__("s_09605a40");
extern const char sRecorderCINHFile[] __asm__("s_0960596c");
extern const char sUnimplementedResultType[] __asm__("s_09605a60");

struct SCarUpdate {
    char m_0[24];
    int resultType;
    int id;
};

struct SCarOnOffData {
    char m_0[108];
    int contactState;
    char m_112[8];
    unsigned mmiState;
};

class CPMMEMediaRecorderCINH {
public:
    void update(const SCarUpdate *update) __asm__("FUN_087a9fc0");

    char m_0[32];
    CPMMEMediaRecorderPresCtrl *m_presCtrl;
    SCarOnOffData *m_onOff;
    void *m_onOffState;
    int m_contactOn;
    int m_powerOn;
};

void CPMMEMediaRecorderCINH::update(const SCarUpdate *update)
{
    CHBTrace trace(&traceRecorderCINH);
    int resultType = update->resultType;
    int id = update->id;
    switch (resultType) {
    case 0x202:
        switch (id) {
        case (int)0xc0000002: {
            const int &contactState = m_onOff->contactState;
            switch (contactState) {
            case 4:
            case 6:
                trace.info(sContactOn, m_powerOn ? sTrue : sFalse);
                m_contactOn = 1;
                m_presCtrl->setPowerState(m_contactOn && m_powerOn);
                break;
            case 5:
                trace.info(sContactOff, m_powerOn ? sTrue : sFalse);
                m_contactOn = 0;
                m_presCtrl->setPowerState(m_contactOn && m_powerOn);
                break;
            }
            break;
        }
        case (int)0xc0000005: {
            const unsigned &mmiState = m_onOff->mmiState;
            unsigned state = mmiState;
            trace.info(sMmiState, state);
            m_presCtrl->clearImportQueue(state <= 1);
            break;
        }
        }
        break;
    case 0x203:
        break;
    default:
        hbFatal(141, sRecorderCINHFile, sUnimplementedResultType);
        break;
    }
}
