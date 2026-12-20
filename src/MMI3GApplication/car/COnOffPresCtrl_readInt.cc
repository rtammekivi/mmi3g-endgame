/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffPresCtrl.h"

extern const CHBTraceInfo tiReadInt __asm__("d_09d01d7c");
extern const char sIrcDeviceId[] __asm__("s_096a7208");
extern const char sIrcFunctionId[] __asm__("s_096a7234");
extern const char sRacDeviceId[] __asm__("s_096a7260");
extern const char sRacNotifications[] __asm__("s_096a728c");
extern const char sIrcNotifications[] __asm__("s_096a72b0");
extern const char sStatusLineMode[] __asm__("s_096a72d4");

void responseReadInt(COnOffPresCtrl *self, int result, int id) __asm__("FUN_088d81a0");
void responseReadInt(COnOffPresCtrl *self, int result, int id)
{
    CHBTrace t(&tiReadInt);
    if (self->broker->pending() == 0 && result == (int)0x80000001) {
        if (id == 0x3002) {
            self->ircDeviceId = self->broker->intValue();
            t.info(sIrcDeviceId, self->ircDeviceId);
        }
        if (id == 0x3001) {
            self->ircFunctionId = self->broker->intValue();
            t.info(sIrcFunctionId, self->ircFunctionId);
        }
        if (id == 0x4001) {
            self->racDeviceId = self->broker->intValue();
            t.info(sRacDeviceId, self->racDeviceId);
            if (self->racDeviceId > 0) {
                self->broker->requestWriteInt(6, 1, self->racDeviceId);
                t.info(sRacNotifications);
            }
        }
        if (id == 0x3001 || id == 0x3002) {
            if (self->ircDeviceId > 0 && self->ircFunctionId > 0) {
                self->broker->requestWriteInt(5, 1, self->ircDeviceId);
                self->broker->requestWriteInt(5, 2, self->ircFunctionId);
                t.info(sIrcNotifications);
            }
        }
        if (id == 0x1007) {
            int mode = self->broker->intValue();
            t.info(sStatusLineMode, mode);
            if (mode == 2)
                CStarterHandler::getInstance()->startPackage(26);
        }
    }
}
