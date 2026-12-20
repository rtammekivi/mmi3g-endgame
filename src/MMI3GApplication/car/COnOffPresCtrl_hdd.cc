/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffPresCtrl.h"

extern const CHBTraceInfo tiHddEvent __asm__("d_09d01c50");
extern const char sHddReset[] __asm__("s_096a7c80");
extern const char sUnder[] __asm__("s_096a7cc0");
extern const char sOver[] __asm__("s_096a7cc8");
extern const char sNormal[] __asm__("s_096a7cd0");
extern const char sHeight[] __asm__("s_096a7cd8");
extern const char sDetachedCondition[] __asm__("s_096a7ce4");
extern const char sPwm[] __asm__("s_096a7d2c");
extern const char sAttached[] __asm__("s_096a7d30");

char *hbStrcpy(char *d, const char *s) __asm__("FUN_08048cd0");
char *hbStrcat(char *d, const char *s) __asm__("FUN_0804a8ec");
void errorLog(const char *module, int line, const char *msg, int a, int b) __asm__("FUN_09027c40");

inline void registerListener(COnOffPresCtrl *self)
{
    CPlayerListener *l = self;
    registerPlayerAttribute(self->player, 0x80000000, l);
    activatePlayer(self->player);
}

void COnOffPresCtrl::processHddEvent(const SOnOffEvent *e)
{
    CHBTrace t(&tiHddEvent);
    if (e->type == 0x202) {
        switch (e->id) {
        case 0xc0000007: {
            const SHddConditions &c = hddStatus->conditions;
            if (hddResetDone == 0 && c.detached != 0 && hddReady != 0) {
                char buf[100];
                hbStrcpy(buf, sHddReset);
                switch (c.temperature) {
                case 0:
                    hbStrcat(buf, sUnder);
                    break;
                case 1:
                    hbStrcat(buf, sOver);
                    break;
                default:
                    hbStrcat(buf, sNormal);
                }
                hbStrcat(buf, sHeight);
                switch (c.height) {
                case 0:
                    hbStrcat(buf, sUnder);
                    break;
                case 1:
                    hbStrcat(buf, sOver);
                    break;
                default:
                    hbStrcat(buf, sNormal);
                }
                t.error(sDetachedCondition);
                t.error(buf);
                hbErrorLog(0, 5, buf);
                errorLog(sPwm, 69, buf, 0, 0);
                hddResetDone = 1;
                resetHdd();
            }
            break;
        }
        case 0xc0000000: {
            const int &state = hddStatus->state();
            if (state == 0 && hddLastState == 1 && hddReady == 0) {
                t.info(sAttached);
                if (player == 0) {
                    player = findPresCtrl(sMMEPlayerPresCtrl);
                    if (player) {
                        registerListener(this);
                    }
                }
            }
            hddLastState = state;
            if (state == 0)
                hddReady = 1;
            break;
        }
        }
    }
}
