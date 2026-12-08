/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

int open088ff97c(int, int *) __asm__("FUN_0804961c");
int close088ff97c(int) __asm__("FUN_0804930c");
int step088ff97c(char *, int) __asm__("FUN_088ff834");

extern const long long tab088ff97c[] __asm__("s_096bc688");
extern const CHBTraceInfo i088ff97c __asm__("d_09d032fc");
extern const char m1_088ff97c[] __asm__("s_096ba5c8");
extern const char m2_088ff97c[] __asm__("s_096ba604");

int f088ff97c(char *self, int db) __asm__("FUN_088ff97c");
int f088ff97c(char *self, int db)
{
    CHBTrace t(&i088ff97c);
    int ok = open088ff97c(db, (int *)(self + 24)) == 0;
    if (ok) {
        const long long *p = tab088ff97c;
        t.info(m1_088ff97c);
        short i = 0;
        do {
            if (step088ff97c(self, (int)*p++) != 1) {
                ok = 0;
                break;
            }
            i++;
        } while (i < 4);
        t.info(m2_088ff97c);
        close088ff97c(*(int *)(self + 24));
        *(int *)(self + 24) = 0;
    } else {
        close088ff97c(*(int *)(self + 24));
        *(int *)(self + 24) = 0;
    }
    return ok;
}
