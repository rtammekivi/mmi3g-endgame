/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct C08612a20 { int x; };
int cmpf08612a20(C08612a20 *, char *, int *) __asm__("FUN_08612a0c");
int f08612a20(char *base, int n, int *key, C08612a20 *cmp) __asm__("FUN_08612a20");
int f08612a20(char *base, int n, int *key, C08612a20 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08612a20(cmp, b + (lo + half) * 20, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08612b98 { int x; };
int cmpf08612b98(C08612b98 *, char *, int *) __asm__("FUN_08612b84");
int f08612b98(char *base, int n, int *key, C08612b98 *cmp) __asm__("FUN_08612b98");
int f08612b98(char *base, int n, int *key, C08612b98 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08612b98(cmp, b + (lo + half) * 20, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865e7f0 { int x; };
int cmpf0865e7f0(C0865e7f0 *, char *, int *) __asm__("FUN_0865e7d4");
int f0865e7f0(char *base, int n, int *key, C0865e7f0 *cmp) __asm__("FUN_0865e7f0");
int f0865e7f0(char *base, int n, int *key, C0865e7f0 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865e7f0(cmp, b + (lo + half) * 24, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865f0f4 { int x; };
int cmpf0865f0f4(C0865f0f4 *, char *, int *) __asm__("FUN_0865f0d8");
int f0865f0f4(char *base, int n, int *key, C0865f0f4 *cmp) __asm__("FUN_0865f0f4");
int f0865f0f4(char *base, int n, int *key, C0865f0f4 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865f0f4(cmp, b + (lo + half) * 60, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}
