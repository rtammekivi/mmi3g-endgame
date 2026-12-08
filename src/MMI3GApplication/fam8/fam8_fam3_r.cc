/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct C0868aea0 { int x; };
int cmpf0868aea0(C0868aea0 *, char *, int *) __asm__("FUN_0868ae8c");
int f0868aea0(char *base, int n, int *key, C0868aea0 *cmp) __asm__("FUN_0868aea0");
int f0868aea0(char *base, int n, int *key, C0868aea0 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0868aea0(cmp, b + (lo + half) * 20, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C086f2e84 { int x; };
int cmpf086f2e84(C086f2e84 *, char *, int *) __asm__("FUN_086f2e68");
int f086f2e84(char *base, int n, int *key, C086f2e84 *cmp) __asm__("FUN_086f2e84");
int f086f2e84(char *base, int n, int *key, C086f2e84 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf086f2e84(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C086fde8c { int x; };
int cmpf086fde8c(C086fde8c *, char *, int *) __asm__("FUN_086fde70");
int f086fde8c(char *base, int n, int *key, C086fde8c *cmp) __asm__("FUN_086fde8c");
int f086fde8c(char *base, int n, int *key, C086fde8c *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf086fde8c(cmp, b + (lo + half) * 24, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}
