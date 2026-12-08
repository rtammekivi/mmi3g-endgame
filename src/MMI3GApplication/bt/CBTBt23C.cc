/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
int r088ff778(void *) __asm__("FUN_0804930c");
int open088ff778(const char *, void *) __asm__("FUN_0804961c");

extern const CHBTraceInfo i088ff778 __asm__("d_09d0329c");
extern const char nameA088ff778[] __asm__("s_096ba3d8");
extern const char nameB088ff778[] __asm__("s_096ba3f0");
extern const char text088ff778[] __asm__("s_096ba40c");
extern const char file088ff778[] __asm__("s_096ba378");
extern const char cond088ff778[] __asm__("s_096ba444");

struct Owner088ff778 {
    char pad[108];
    int mode;
    const int &getMode() const { return mode; }
};

struct S088ff778 {
    char pad[20];
    Owner088ff778 *owner;
    void *a;
    int f088ff778() __asm__("FUN_088ff778");
};

int S088ff778::f088ff778()
{
    CHBTrace trace(&i088ff778);
    if (a == 0) {
        const char *name = nameA088ff778;
        if (owner->getMode() == 1)
            name = nameB088ff778;
        if (open088ff778(name, &a) == 0)
            trace.info(text088ff778);
        else {
            hbCheckFailed(0x350, file088ff778, cond088ff778);
            r088ff778(a);
            a = 0;
        }
    }
    return 0;
}
