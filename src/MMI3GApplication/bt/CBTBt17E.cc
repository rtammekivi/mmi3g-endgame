/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CTelDevApi.h"

class Evnt {
public:
    virtual void s0();
};

typedef void (*VFnS)(Evnt *, CHBString *, int);

extern const CHBTraceInfo t09cddd28 __asm__("d_09cddd28");
extern const char m09533148[] __asm__("s_09533148");
extern const char n09532a6c[] __asm__("s_09532a6c");
extern const CHBTraceInfo t09cddcc8 __asm__("d_09cddcc8");
extern const char m095332d8[] __asm__("s_095332d8");
extern const char n09533308[] __asm__("s_09533308");

void FUN_084afd68(Evnt *self, CBSSArgs *msg) __asm__("FUN_084afd68");
void FUN_084afd68(Evnt *self, CBSSArgs *msg)
{
    int ok = 0;
    CHBTrace trace(&t09cddd28);
    trace.info(m09533148);
    CHBString s;
    if (msg->getString(n09532a6c, &s) == 0)
        ok = 1;
    (*(VFnS *)(*(char **)self + 0x104))(self, &s, ok);
}

void FUN_084b0390(Evnt *self, CBSSArgs *msg) __asm__("FUN_084b0390");
void FUN_084b0390(Evnt *self, CBSSArgs *msg)
{
    int ok = 0;
    CHBTrace trace(&t09cddcc8);
    trace.info(m095332d8);
    CHBString s;
    if (msg->getString(n09533308, &s) == 0)
        ok = 1;
    (*(VFnS *)(*(char **)self + 0x124))(self, &s, ok);
}
