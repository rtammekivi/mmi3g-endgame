/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo t1160 __asm__("d_09ce2e6c");
extern const char s1160a[] __asm__("s_0959eaa4");
extern const char s1160b[] __asm__("s_0959ead4");
extern const char s1160c[] __asm__("s_0959eb04");
extern const char s1160d[] __asm__("s_0959eb2c");
extern const char s1160e[] __asm__("s_0959eb58");
void a1160(char *p) __asm__("FUN_0807c6b4");
void b1160(char *p) __asm__("FUN_0807c6cc");

void f08601160(char *self, const unsigned char *ev, const CHBString &s) __asm__("FUN_08601160");
void f08601160(char *self, const unsigned char *ev, const CHBString &s)
{
    CHBTrace trace(&t1160);
    trace.info(s1160a);
    switch (*ev) {
    case 1: {
        char *vt = *(char **)self;
        CHBString t(s);
        (*(int (**)(char *, CHBString *))(vt + 144))(self, &t);
        break;
    }
    case 2: {
        char *m = self + 0x118;
        a1160(m);
        (*(void (**)(char *, const CHBString *))(*(char **)self + 20))(self, &s);
        b1160(m);
        break;
    }
    case 3: {
        int sum = 0;
        unsigned len = s.length();
        const char *data = s.c_str();
        if (len > 4) {
            trace.info(s1160b);
        } else {
            for (unsigned char i = 0; i < len; i++) {
                trace.info(s1160c, data[i]);
                sum += data[i] << (i * 8);
            }
            trace.info(s1160d, sum);
        }
        char *m = self + 0x118;
        a1160(m);
        (*(void (**)(char *, int))(*(char **)self + 24))(self, sum);
        b1160(m);
        break;
    }
    case 4: {
        char *vt = *(char **)self;
        CHBString t(s);
        (*(int (**)(char *, CHBString *))(vt + 164))(self, &t);
        break;
    }
    case 5: {
        char *vt = *(char **)self;
        CHBString t(s);
        (*(int (**)(char *, CHBString *))(vt + 160))(self, &t);
        break;
    }
    default:
        trace.info(s1160e);
        break;
    }
}
