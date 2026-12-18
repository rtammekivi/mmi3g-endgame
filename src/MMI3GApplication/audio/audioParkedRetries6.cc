/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN5Sdae0C1EPKc=0x08078040 _ZN5Sdae0D1Ev=0x08077774 d09a313a1=0x09a313a1 */
#pragma interface
#include "CHBTrace.h"

extern const char s0860dae0[] __asm__("s_095a5ee4");
extern char d09a313a1;

struct Sdae0 {
    char *p;
    Sdae0(const char *);
    ~Sdae0();
};
struct Itdae0 {
    char *p;
    ~Itdae0() { p = &d09a313a1; }
    int operator!=(const Itdae0 &o) const { return p != o.p; }
};
extern Sdae0 *fn0806c590(void *, int) __asm__("FUN_0806c590");
extern int fn08077918(Sdae0 *, int) __asm__("FUN_08077918");
extern Itdae0 fn0806a134(Sdae0 *, const Sdae0 &) __asm__("FUN_0806a134");
extern Itdae0 fn0806a164(Sdae0 *) __asm__("FUN_0806a164");
extern Sdae0 fn080792ec(Sdae0 *, Itdae0 *) __asm__("FUN_080792ec");
extern Sdae0 fn0807923c(Sdae0 *, int) __asm__("FUN_0807923c");
extern int fn0860d8b0(const Sdae0 &, void *) __asm__("FUN_0860d8b0");

extern "C" int FUN_0860dae0(char *self)
{
    unsigned short i = 0;
    register int *lp0 __asm__("r1") = (int *)(self + 0x610);
    int *lp = lp0;
    if (i < *lp0) {
        do {
            Sdae0 *s = fn0806c590(lp, i);
            if (fn08077918(s, 0) == '[') {
                Itdae0 it = fn0806a134(s, Sdae0(s0860dae0));
                if (it != fn0806a164(s)) {
                    Sdae0 sub = fn080792ec(s, &it);
                    if (fn0860d8b0(fn0807923c(&sub, *(int *)(sub.p + 12) - 1), lp)) {
                        return 1;
                    }
                }
            }
            i++;
            lp = (int *)(self + 0x610);
            __asm__("" : "+r"(lp));
        } while (i < *lp);
    }
    return 0;
}

extern "C" int FUN_0860dbf8(char *self)
{
    unsigned short i = 0;
    register int *lp0 __asm__("r1") = (int *)(self + 0x610);
    int *lp = lp0;
    if (i < *lp0) {
        do {
            Sdae0 *s = fn0806c590(lp, i);
            if (fn08077918(s, 0) == '[') {
                Itdae0 it = fn0806a134(s, Sdae0(s0860dae0));
                if (it != fn0806a164(s)) {
                    Sdae0 sub = fn080792ec(s, &it);
                    int ok = fn0860d8b0(fn0807923c(&sub, *(int *)(sub.p + 12) - 1), lp) ^ 1;
                    __asm__("" : "+r"(ok));
                    if (ok) {
                        return 1;
                    }
                }
            }
            i++;
            lp = (int *)(self + 0x610);
            __asm__("" : "+r"(lp));
            int n = *lp;
            __asm__("" : "+r"(n) : : "memory");
            if (i >= n)
                break;
        } while (1);
    }
    return 0;
}

extern const CHBTraceInfo ti08439034 __asm__("d_09cdc23c");
extern const char s08439034[] __asm__("s_09518610");

struct E9034 {
    unsigned short a;
    unsigned short b;
    int *p;
};
struct F9034 {
    int pad;
    void *m_4;
};
extern E9034 *fn084381c0(void *, int) __asm__("FUN_084381c0");
extern int fn08438ff0(void *, unsigned short *) __asm__("FUN_08438ff0");
extern F9034 *fn08438174(void *, int) __asm__("FUN_08438174");
extern int fn0843d9de(void *) __asm__("FUN_0843d9de");

extern "C" int FUN_08439034(char *self, int arg)
{
    register int i __asm__("r13") = 0;
    CHBTrace t(&ti08439034);
    register int z __asm__("r0") = 0;
    __asm__("" : "+r"(z));
    register char *s2 __asm__("r2") = self;
    __asm__("" : "+r"(s2));
    register int *lp0 __asm__("r1") = (int *)(s2 + 0x188);
    int found = z;
    int *lp = lp0;
    if (z < *lp0) {
        do {
            unsigned short *pa = &fn084381c0(lp, i)->a;
            void *l2 = self + 0x16c;
            int idx1 = fn08438ff0(l2, pa);
            int idx2 = fn08438ff0(l2, &fn084381c0(lp, i)->b);
            int c2 = idx2 != -1;
            int c1 = idx1 != -1;
            if ((c2 & c1) != 0) {
                void *p2 = fn08438174(l2, idx2)->m_4;
                void *p1 = fn08438174(l2, idx1)->m_4;
                int q1 = p1 != 0;
                int q2 = p2 != 0;
                if ((q1 & q2) != 0) {
                    if (arg == fn0843d9de(p1) || arg == fn0843d9de(p2)) {
                        if (!*fn084381c0(lp, i)->p) {
                            unsigned short a = fn084381c0(lp, i)->a;
                            unsigned short b = fn084381c0(lp, i)->b;
                            int c = *fn084381c0(lp, i)->p;
                            t.info(s08439034, a, b, c);
                            found = 1;
                        }
                    }
                }
            }
            i++;
            lp = (int *)(self + 0x188);
            __asm__("" : "+r"(lp));
            if (i >= *lp)
                break;
        } while (!found);
    }
    return found;
}
