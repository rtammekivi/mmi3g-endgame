/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo traceMainPhoneTrigger __asm__("d_09cdb51c");
extern const char *const mainPhoneStateNames[] __asm__("d_0950d61c");
extern const char nameFSMMainPhone[] __asm__("s_0950c874");
extern const char nameGlobalState[] __asm__("s_0950c884");
extern const char nameLockStatusNoLock[] __asm__("s_0950c93c");
extern const char namePhoneActive[] __asm__("s_0950c950");
extern const char fileMainPhoneFSM[] __asm__("s_0950c9d0");
extern const char msgTransition[] __asm__("s_0950ca2c");
extern const char msgTriggerCalled[] __asm__("s_0950ca54");
extern const char msgIllegalCall[] __asm__("s_0950ca7c");
extern const char classMainPhoneFSM[] __asm__("s_0950cab0");
extern const char msgNotProcessed[] __asm__("s_0950cac4");
extern const char triggerCallBarring[] __asm__("s_0950cb78");

class CMainPhoneActionHandler {
public:
    virtual void vf000();
    virtual void vf004();
    virtual void vf008();
    virtual void vf00c();
    virtual void vf010();
    virtual void vf014();
    virtual void vf018();
    virtual void vf01c();
    virtual void vf020();
    virtual void vf024();
    virtual void vf028();
    virtual void vf02c();
    virtual void vf030();
    virtual void vf034();
    virtual void vf038();
    virtual void vf03c();
    virtual void vf040();
    virtual void vf044();
    virtual void vf048();
    virtual void vf04c();
    virtual void vf050();
    virtual void vf054();
    virtual void vf058();
    virtual void vf05c();
    virtual void vf060();
    virtual void vf064();
    virtual void vf068();
    virtual void vf06c();
    virtual void vf070();
    virtual void vf074();
    virtual void vf078();
    virtual void vf07c();
    virtual void vf080();
    virtual void vf084();
    virtual void vf088();
    virtual void vf08c();
    virtual void vf090();
    virtual void vf094();
    virtual void vf098();
    virtual void vf09c();
    virtual void vf0a0();
    virtual void vf0a4();
    virtual void vf0a8();
    virtual void vf0ac();
    virtual void vf0b0();
    virtual void vf0b4();
    virtual void vf0b8();
    virtual void vf0bc();
    virtual void vf0c0();
    virtual void vf0c4();
    virtual void vf0c8();
    virtual void vf0cc();
    virtual void vf0d0();
    virtual void vf0d4();
    virtual void vf0d8();
    virtual void vf0dc();
    virtual void vf0e0();
    virtual void vf0e4();
    virtual void vf0e8();
    virtual void vf0ec();
    virtual void vf0f0();
    virtual void vf0f4();
    virtual void vf0f8();
    virtual void vf0fc();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10c();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11c();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12c();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13c();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14c();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15c();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16c();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17c();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18c();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual void vf19c();
    virtual void vf1a0();
    virtual void vf1a4();
    virtual void vf1a8();
    virtual void vf1ac();
    virtual void vf1b0();
    virtual void vf1b4();
    virtual void vf1b8();
    virtual void vf1bc();
    virtual void vf1c0();
    virtual void vf1c4();
    virtual void vf1c8();
    virtual void vf1cc();
    virtual void vf1d0();
    virtual void vf1d4();
    virtual void vf1d8();
    virtual void vf1dc();
    virtual void vf1e0();
    virtual void vf1e4();
    virtual void callBarringInPhoneActive(int type, int mode, int callType, int password);
    virtual void callBarringInGlobalState();
};

class CFSMMainPhoneFSM {
public:
    void callBarring(int type, int mode, int callType, int password) __asm__("FUN_0841ac50");

private:
    int isInState(int state) __asm__("FUN_0841a240");

    int m_0;
    CMainPhoneActionHandler *m_handler;
    char m_8[68];
    int m_state;
    int m_inAction;
};

void CFSMMainPhoneFSM::callBarring(int type, int mode, int callType, int password)
{
    CHBTrace trace(&traceMainPhoneTrigger);
    trace.info(msgTriggerCalled, triggerCallBarring);
    if (m_state == 16) {
        hbAssertFailed(5300, fileMainPhoneFSM);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalCall, classMainPhoneFSM, triggerCallBarring);
        hbErrorMsg(5303, fileMainPhoneFSM, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(msgTransition, namePhoneActive, namePhoneActive, nameLockStatusNoLock);
                m_handler->callBarringInPhoneActive(type, mode, callType, password);
            } else if (isInState(1)) {
                trace.info(msgTransition, nameGlobalState, nameGlobalState, nameFSMMainPhone);
                m_handler->callBarringInGlobalState();
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcessed, mainPhoneStateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}
