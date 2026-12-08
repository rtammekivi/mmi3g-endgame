/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo t09cde7c8 __asm__("d_09cde7c8");
extern const char m09539db0[] __asm__("s_09539db0");
extern const char m09539dc0[] __asm__("s_09539dc0");
extern char cfg[] __asm__("d_09cde738");
extern char key1[] __asm__("d_09cde728");
extern char key2[] __asm__("d_09cde718");
extern void *gA __asm__("d_09a37944");
extern void *gB __asm__("d_09cde7d4");

extern "C" {
void G807c07c(char *, char *, int *) __asm__("FUN_0807c07c");
void G807c09c(char *, char *, CHBString *) __asm__("FUN_0807c09c");
int G84d7ac0(void *, void *, int *, CHBString *) __asm__("FUN_084d7ac0");
}

int FUN_084c2554() __asm__("FUN_084c2554");
int FUN_084c2554()
{
    CHBTrace trace(&t09cde7c8);
    if (gA && gB) {
        int v = -1;
        CHBString s;
        int flag;
        G807c07c(cfg, key1, &v);
        G807c09c(cfg, key2, &s);
        switch (v) {
        case 0:
            flag = 0;
            break;
        case 1:
            flag = 1;
            break;
        case 2:
            flag = 2;
            break;
        case 3:
            flag = 3;
            break;
        default:
            trace.info(m09539db0);
        }
        G84d7ac0(gA, gB, &flag, &s);
    } else {
        trace.info(m09539dc0);
    }
    return 0;
}
