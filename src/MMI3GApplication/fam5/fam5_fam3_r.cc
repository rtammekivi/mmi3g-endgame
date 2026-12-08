/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct C08744f48 { int x; };
int cmpf08744f48(C08744f48 *, char *, int *) __asm__("FUN_08744f28");
int f08744f48(char *base, int n, int *key, C08744f48 *cmp) __asm__("FUN_08744f48");
int f08744f48(char *base, int n, int *key, C08744f48 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08744f48(cmp, b + (lo + half) * 20, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0874b488 { int x; };
int cmpf0874b488(C0874b488 *, char *, int *) __asm__("FUN_0874b45c");
int f0874b488(char *base, int n, int *key, C0874b488 *cmp) __asm__("FUN_0874b488");
int f0874b488(char *base, int n, int *key, C0874b488 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0874b488(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}
