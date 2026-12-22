/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct SIdentEvent {
    int pad[5];
    int type;
    unsigned short vendor;
    unsigned short product;
    unsigned short getVendor() const { return vendor; }
    unsigned short getProduct() const { return product; }
};

extern const CHBTraceInfo traceIdentEvent __asm__("d_09cff114");
void setIdentState(void *self, int on) __asm__("FUN_08873604");
void processIdentEvent(void *self, const SIdentEvent *const event) __asm__("FUN_08873640");

void processIdentEvent(void *self, const SIdentEvent *const event)
{
    CHBTrace trace(&traceIdentEvent);
    if (event->type == 6) {
        if (event->getVendor() == 0xd901 && event->getProduct() == 0x0541)
            setIdentState(self, 0);
    } else {
        if (event->getVendor() == 0xd901 && event->getProduct() == 0x0541)
            setIdentState(self, 1);
    }
}
