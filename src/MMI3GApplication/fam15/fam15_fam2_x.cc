/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:           _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct C08d62b14 { int x; };
int cmpf08d62b14(C08d62b14 *, char *, int *) __asm__("FUN_080da468");
int f08d62b14(char *base, int n, int *key, C08d62b14 *cmp) __asm__("FUN_08d62b14");
int f08d62b14(char *base, int n, int *key, C08d62b14 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08d62b14(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08d62c64 { int x; };
int cmpf08d62c64(C08d62c64 *, char *, int *) __asm__("FUN_08d62c24");
int f08d62c64(char *base, int n, int *key, C08d62c64 *cmp) __asm__("FUN_08d62c64");
int f08d62c64(char *base, int n, int *key, C08d62c64 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08d62c64(cmp, b + (lo + half) * 20, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08da1dfc { int x; };
int cmpf08da1dfc(C08da1dfc *, char *, int *) __asm__("FUN_08da1d00");
int f08da1dfc(char *base, int n, int *key, C08da1dfc *cmp) __asm__("FUN_08da1dfc");
int f08da1dfc(char *base, int n, int *key, C08da1dfc *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08da1dfc(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08de1fac { int x; };
int cmpf08de1fac(C08de1fac *, char *, int *) __asm__("FUN_08de1ba0");
int f08de1fac(char *base, int n, int *key, C08de1fac *cmp) __asm__("FUN_08de1fac");
int f08de1fac(char *base, int n, int *key, C08de1fac *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08de1fac(cmp, b + (lo + half) * 52, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08de3488 { int x; };
int cmpf08de3488(C08de3488 *, char *, int *) __asm__("FUN_08de346c");
int f08de3488(char *base, int n, int *key, C08de3488 *cmp) __asm__("FUN_08de3488");
int f08de3488(char *base, int n, int *key, C08de3488 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08de3488(cmp, b + (lo + half) * 24, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08e5f710 { int x; };
int cmpf08e5f710(C08e5f710 *, char *, int *) __asm__("FUN_08e5ed94");
int f08e5f710(char *base, int n, int *key, C08e5f710 *cmp) __asm__("FUN_08e5f710");
int f08e5f710(char *base, int n, int *key, C08e5f710 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08e5f710(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08f5baec { int x; };
int cmpf08f5baec(C08f5baec *, char *, int *) __asm__("FUN_08f5baac");
int f08f5baec(char *base, int n, int *key, C08f5baec *cmp) __asm__("FUN_08f5baec");
int f08f5baec(char *base, int n, int *key, C08f5baec *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08f5baec(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08fd7934 { int x; };
int cmpf08fd7934(C08fd7934 *, char *, int *) __asm__("FUN_08fd7920");
int f08fd7934(char *base, int n, int *key, C08fd7934 *cmp) __asm__("FUN_08fd7934");
int f08fd7934(char *base, int n, int *key, C08fd7934 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08fd7934(cmp, b + (lo + half) * 20, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C09301414 { int x; };
int cmpf09301414(C09301414 *, char *, int *) __asm__("FUN_092f45e0");
int f09301414(char *base, int n, int *key, C09301414 *cmp) __asm__("FUN_09301414");
int f09301414(char *base, int n, int *key, C09301414 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf09301414(cmp, b + (lo + half) * 24, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C093a7e08 { int x; };
int cmpf093a7e08(C093a7e08 *, char *, int *) __asm__("FUN_093a7df4");
int f093a7e08(char *base, int n, int *key, C093a7e08 *cmp) __asm__("FUN_093a7e08");
int f093a7e08(char *base, int n, int *key, C093a7e08 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf093a7e08(cmp, b + (lo + half) * 24, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}
