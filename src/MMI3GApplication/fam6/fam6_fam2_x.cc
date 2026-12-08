/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct C087d7ed8 { int x; };
int cmpf087d7ed8(C087d7ed8 *, char *, int *) __asm__("FUN_087d7ebc");
int f087d7ed8(char *base, int n, int *key, C087d7ed8 *cmp) __asm__("FUN_087d7ed8");
int f087d7ed8(char *base, int n, int *key, C087d7ed8 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf087d7ed8(cmp, b + (lo + half) * 20, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C087d94c0 { int x; };
int cmpf087d94c0(C087d94c0 *, char *, int *) __asm__("FUN_087d94a4");
int f087d94c0(char *base, int n, int *key, C087d94c0 *cmp) __asm__("FUN_087d94c0");
int f087d94c0(char *base, int n, int *key, C087d94c0 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf087d94c0(cmp, b + (lo + half) * 20, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08963fc8 { int x; };
int cmpf08963fc8(C08963fc8 *, char *, int *) __asm__("FUN_08961cd4");
int f08963fc8(char *base, int n, int *key, C08963fc8 *cmp) __asm__("FUN_08963fc8");
int f08963fc8(char *base, int n, int *key, C08963fc8 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08963fc8(cmp, b + (lo + half) * 36, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}
