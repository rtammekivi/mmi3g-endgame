/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffPresCtrl.h"

void traceTimerStop(int timer, int a, int b) __asm__("FUN_09027920");

extern const CHBTraceInfo tiQMessage __asm__("d_09d01c8c");
extern const char sQMessageUncritical[] __asm__("s_096a78f8");
extern const char sQMessageCritical[] __asm__("s_096a7928");
extern const char sQMessageTransport[] __asm__("s_096a7954");

void processQMessageEvent(COnOffPresCtrl *self, const SOnOffEvent *e) __asm__("FUN_088d8ca0");
void processQMessageEvent(COnOffPresCtrl *self, const SOnOffEvent *e)
{
    CHBTrace t(&tiQMessage);
    int type = e->type;
    unsigned id = e->id;
    if (type == 514) {
        if (id == 0xc0000000) {
            CCarService *q = self->carService;
            if (q->state == 2) {
                int message = q->message();
                if (self->breakdownTimer.isActive()) {
                    self->breakdownTimer.stop();
                    traceTimerStop(7, 0, 0);
                }
                switch (message) {
                case 0:
                case 1:
                case 5:
                    if (self->breakdown) {
                        t.info(sQMessageUncritical);
                        self->fsm.trigger(29);
                        self->breakdown = 0;
                        self->fsm.setBreakdown(0);
                    }
                    break;
                case 2:
                case 3:
                case 6:
                case 7:
                    t.info(sQMessageCritical);
                    self->fsm.trigger(28);
                    self->breakdown = 1;
                    self->fsm.setBreakdown(1);
                    break;
                case 4:
                    t.info(sQMessageTransport);
                    self->fsm.trigger(30);
                    self->breakdown = 1;
                    self->fsm.setBreakdown(1);
                    break;
                }
            }
        }
    }
}
