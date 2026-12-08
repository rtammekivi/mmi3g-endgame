/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t090c4c10 __asm__("d_09d7efec");
extern const char file090c4c10[] __asm__("s_099a9d4c");
extern const char fmt090c4c10[] __asm__("s_099aa3c4");
int name090c4c10(char *self) __asm__("FUN_086fcfd8");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int f090c4c10(char *self, char *p) __asm__("FUN_090c4c10");
int f090c4c10(char *self, char *p)
{
    CHBTrace trace(&t090c4c10);
    if (!p)
        hbAssertFailed(564, file090c4c10);
    short v = *(short *)(p + 36);
    trace.error(fmt090c4c10, name090c4c10(self), v);
    return 0;
}
