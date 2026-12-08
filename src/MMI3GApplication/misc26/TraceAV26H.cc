/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti08434d18 __asm__("d_09cdbf9c");
extern const char f1_08434d18[] __asm__("s_09516e14");
extern const char f2_08434d18[] __asm__("s_09516e44");
const char *nm08434d18(const unsigned *) __asm__("FUN_08426b00");
char *ga08434d18(char *, const unsigned *) __asm__("FUN_08433274");
char gb08434d18(char *, short) __asm__("FUN_084334cc");
void gc08434d18(char *, const unsigned *, char *) __asm__("FUN_08434bbc");
void f08434d18(char *self, const unsigned *a, const short *b) __asm__("FUN_08434d18");

void f08434d18(char *self, const unsigned *a, const short *b)
{
    CHBTrace t(&ti08434d18);
    t.info(f1_08434d18, (unsigned char)self[4], (unsigned char)self[5], nm08434d18(a), *b);
    if (*a < 4) {
        char c = gb08434d18(ga08434d18(self, a), *b);
        gc08434d18(self, a, &c);
    } else
        t.error(f2_08434d18, nm08434d18(a));
}
