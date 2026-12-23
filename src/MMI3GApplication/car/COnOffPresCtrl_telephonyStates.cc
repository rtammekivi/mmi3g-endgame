/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffPresCtrl.h"

extern const CHBTraceInfo tiTelephonyStatesEvent __asm__("d_09d01d40");
extern const char sTelephonyStatus[] __asm__("s_096a761c");
extern const char sUnknownTelephonyStatus[] __asm__("s_096a7654");
extern const char sTelephonyNotRunning[] __asm__("s_096a76a0");

struct SPhoneStates {
    char pad[36];
    int status;
    int pad1;
    int system;
};

struct CPhone {
    char pad[64];
    SPhoneStates states;
};

void COnOffPresCtrl::processTelephonyStatesEvent(const SOnOffEvent *e)
{
    CHBTrace t(&tiTelephonyStatesEvent);
    if (e->type == 0x202 && e->id == 0xc0000000) {
        const SPhoneStates &s = phone->states;
        int system = s.system;
        const int &ref = s.status;
        int status = ref;
        if (system == 2) {
            t.info(sTelephonyStatus, status);
            switch (status) {
            case 2:
                if (fsm.isSoundActive()) {
                    fsm.setSound(1, 0);
                } else {
                    fsm.setSound(1, 0);
                    fsm.trigger(22);
                }
                break;
            case 3:
                fsm.setSound(1, 0);
                break;
            case 0:
            case 1:
                if (fsm.isSoundActive()) {
                    fsm.setSound(0, 0);
                    if (!fsm.isSoundActive())
                        fsm.trigger(21);
                }
                break;
            default:
                t.error(sUnknownTelephonyStatus);
            }
        } else {
            t.error(sTelephonyNotRunning);
        }
    }
}
