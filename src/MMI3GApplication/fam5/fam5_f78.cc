/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:        _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct C0873b0ac { int x; };
int cmpf0873b0ac(C0873b0ac *, char *, int *) __asm__("FUN_0873b08a");
int f0873b0ac(char *base, int n, int *key, C0873b0ac *cmp) __asm__("FUN_0873b0ac");
int f0873b0ac(char *base, int n, int *key, C0873b0ac *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0873b0ac(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0873df40 { int x; };
int cmpf0873df40(C0873df40 *, char *, int *) __asm__("FUN_0873df20");
int f0873df40(char *base, int n, int *key, C0873df40 *cmp) __asm__("FUN_0873df40");
int f0873df40(char *base, int n, int *key, C0873df40 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0873df40(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0873dfd0 { int x; };
int cmpf0873dfd0(C0873dfd0 *, char *, int *) __asm__("FUN_0873dfb4");
int f0873dfd0(char *base, int n, int *key, C0873dfd0 *cmp) __asm__("FUN_0873dfd0");
int f0873dfd0(char *base, int n, int *key, C0873dfd0 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0873dfd0(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08744e2c { int x; };
int cmpf08744e2c(C08744e2c *, char *, int *) __asm__("FUN_08744e0c");
int f08744e2c(char *base, int n, int *key, C08744e2c *cmp) __asm__("FUN_08744e2c");
int f08744e2c(char *base, int n, int *key, C08744e2c *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08744e2c(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08744eb4 { int x; };
int cmpf08744eb4(C08744eb4 *, char *, int *) __asm__("FUN_08744ea0");
int f08744eb4(char *base, int n, int *key, C08744eb4 *cmp) __asm__("FUN_08744eb4");
int f08744eb4(char *base, int n, int *key, C08744eb4 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08744eb4(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0874a7ec { int x; };
int cmpf0874a7ec(C0874a7ec *, char *, int *) __asm__("FUN_0874a7cc");
int f0874a7ec(char *base, int n, int *key, C0874a7ec *cmp) __asm__("FUN_0874a7ec");
int f0874a7ec(char *base, int n, int *key, C0874a7ec *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0874a7ec(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0874bcb8 { int x; };
int cmpf0874bcb8(C0874bcb8 *, char *, int *) __asm__("FUN_0874bc98");
int f0874bcb8(char *base, int n, int *key, C0874bcb8 *cmp) __asm__("FUN_0874bcb8");
int f0874bcb8(char *base, int n, int *key, C0874bcb8 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0874bcb8(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}
