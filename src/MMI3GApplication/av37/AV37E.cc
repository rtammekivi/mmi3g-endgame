/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti0842b308 __asm__("d_09cdbef0");
extern const char fmt1_0842b308[] __asm__("s_09512198");
extern const char fmt2_0842b308[] __asm__("s_09512154");
void lctor0842b308(char *) __asm__("FUN_08429bd8");
void conf0842b308(char *, char *, char *, char *) __asm__("FUN_0842af60");
char **at0842b308(char *, int) __asm__("FUN_0805f3e4");
void pre0842b308(char *, short *) __asm__("FUN_0843490c");
char *find0842b308(char *, char *) __asm__("FUN_08429ee4");
int set0842b308(char *, char *, int *, int) __asm__("FUN_08436094");
void ldtor0842b308(char *) __asm__("FUN_0805f374");
typedef void (*Fn0842b308)(char *, char *, char *, int *);

void f0842b308(char *self, char *p, char *q, short *c) __asm__("FUN_0842b308");
void f0842b308(char *self, char *p, char *q, short *c)
{
    CHBTrace t(&ti0842b308);
    t.info(fmt1_0842b308, (unsigned char)*p, (unsigned char)*q, c[0], c[1], c[2], c[3]);
    if (*p && *q) {
        char l[16];
        lctor0842b308(l);
        conf0842b308(self, p, q, l);
        for (int i = 0; i < *(int *)l; i++) {
            pre0842b308(*at0842b308(l, i), c);
            char *o = find0842b308(self, *at0842b308(l, i) + 5);
            if (o) {
                char *e = *at0842b308(l, i);
                int v = 5;
                set0842b308(o, e, &v, 1);
            }
        }
        ldtor0842b308(l);
    } else {
        t.error(fmt2_0842b308);
        char *m = *(char **)(self + 16);
        char *vt = *(char **)m;
        int one = 1;
        (*(Fn0842b308 *)(vt + 124 + 12))(m, p, q, &one);
    }
}
