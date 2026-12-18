/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:                         _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct C08c5a088 { int x; };
int cmpf08c5a088(C08c5a088 *, char *, int *) __asm__("FUN_08c5a068");
int f08c5a088(char *base, int n, int *key, C08c5a088 *cmp) __asm__("FUN_08c5a088");
int f08c5a088(char *base, int n, int *key, C08c5a088 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08c5a088(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08c6425c { int x; };
int cmpf08c6425c(C08c6425c *, char *, int *) __asm__("FUN_08c6423c");
int f08c6425c(char *base, int n, int *key, C08c6425c *cmp) __asm__("FUN_08c6425c");
int f08c6425c(char *base, int n, int *key, C08c6425c *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08c6425c(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08c65ab4 { int x; };
int cmpf08c65ab4(C08c65ab4 *, char *, int *) __asm__("FUN_08c65a94");
int f08c65ab4(char *base, int n, int *key, C08c65ab4 *cmp) __asm__("FUN_08c65ab4");
int f08c65ab4(char *base, int n, int *key, C08c65ab4 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08c65ab4(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08c69b14 { int x; };
int cmpf08c69b14(C08c69b14 *, char *, int *) __asm__("FUN_08c6983c");
int f08c69b14(char *base, int n, int *key, C08c69b14 *cmp) __asm__("FUN_08c69b14");
int f08c69b14(char *base, int n, int *key, C08c69b14 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08c69b14(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08c6ae8c { int x; };
int cmpf08c6ae8c(C08c6ae8c *, char *, int *) __asm__("FUN_08c6abc4");
int f08c6ae8c(char *base, int n, int *key, C08c6ae8c *cmp) __asm__("FUN_08c6ae8c");
int f08c6ae8c(char *base, int n, int *key, C08c6ae8c *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08c6ae8c(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08c6c92c { int x; };
int cmpf08c6c92c(C08c6c92c *, char *, int *) __asm__("FUN_08c6c90c");
int f08c6c92c(char *base, int n, int *key, C08c6c92c *cmp) __asm__("FUN_08c6c92c");
int f08c6c92c(char *base, int n, int *key, C08c6c92c *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08c6c92c(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08c7e174 { int x; };
int cmpf08c7e174(C08c7e174 *, char *, int *) __asm__("FUN_08c7e154");
int f08c7e174(char *base, int n, int *key, C08c7e174 *cmp) __asm__("FUN_08c7e174");
int f08c7e174(char *base, int n, int *key, C08c7e174 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08c7e174(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08c7eafc { int x; };
int cmpf08c7eafc(C08c7eafc *, char *, int *) __asm__("FUN_08c7eac4");
int f08c7eafc(char *base, int n, int *key, C08c7eafc *cmp) __asm__("FUN_08c7eafc");
int f08c7eafc(char *base, int n, int *key, C08c7eafc *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08c7eafc(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08c7fb4c { int x; };
int cmpf08c7fb4c(C08c7fb4c *, char *, int *) __asm__("FUN_08c7fb2c");
int f08c7fb4c(char *base, int n, int *key, C08c7fb4c *cmp) __asm__("FUN_08c7fb4c");
int f08c7fb4c(char *base, int n, int *key, C08c7fb4c *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08c7fb4c(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08c81764 { int x; };
int cmpf08c81764(C08c81764 *, char *, int *) __asm__("FUN_08c81744");
int f08c81764(char *base, int n, int *key, C08c81764 *cmp) __asm__("FUN_08c81764");
int f08c81764(char *base, int n, int *key, C08c81764 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08c81764(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08c82ae4 { int x; };
int cmpf08c82ae4(C08c82ae4 *, char *, int *) __asm__("FUN_08c82ac4");
int f08c82ae4(char *base, int n, int *key, C08c82ae4 *cmp) __asm__("FUN_08c82ae4");
int f08c82ae4(char *base, int n, int *key, C08c82ae4 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08c82ae4(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08d5bd58 { int x; };
int cmpf08d5bd58(C08d5bd58 *, char *, int *) __asm__("FUN_08d5bd3c");
int f08d5bd58(char *base, int n, int *key, C08d5bd58 *cmp) __asm__("FUN_08d5bd58");
int f08d5bd58(char *base, int n, int *key, C08d5bd58 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08d5bd58(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08e6c680 { int x; };
int cmpf08e6c680(C08e6c680 *, char *, int *) __asm__("FUN_08e6c2c4");
int f08e6c680(char *base, int n, int *key, C08e6c680 *cmp) __asm__("FUN_08e6c680");
int f08e6c680(char *base, int n, int *key, C08e6c680 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08e6c680(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08f606ec { int x; };
int cmpf08f606ec(C08f606ec *, char *, int *) __asm__("FUN_08f606d8");
int f08f606ec(char *base, int n, int *key, C08f606ec *cmp) __asm__("FUN_08f606ec");
int f08f606ec(char *base, int n, int *key, C08f606ec *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08f606ec(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08f7ae20 { int x; };
int cmpf08f7ae20(C08f7ae20 *, char *, int *) __asm__("FUN_08f7ae04");
int f08f7ae20(char *base, int n, int *key, C08f7ae20 *cmp) __asm__("FUN_08f7ae20");
int f08f7ae20(char *base, int n, int *key, C08f7ae20 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08f7ae20(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08fd786c { int x; };
int cmpf08fd786c(C08fd786c *, char *, int *) __asm__("FUN_08fd7850");
int f08fd786c(char *base, int n, int *key, C08fd786c *cmp) __asm__("FUN_08fd786c");
int f08fd786c(char *base, int n, int *key, C08fd786c *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08fd786c(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08fda820 { int x; };
int cmpf08fda820(C08fda820 *, char *, int *) __asm__("FUN_08fda80c");
int f08fda820(char *base, int n, int *key, C08fda820 *cmp) __asm__("FUN_08fda820");
int f08fda820(char *base, int n, int *key, C08fda820 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08fda820(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C090376ac { int x; };
int cmpf090376ac(C090376ac *, char *, int *) __asm__("FUN_09037690");
int f090376ac(char *base, int n, int *key, C090376ac *cmp) __asm__("FUN_090376ac");
int f090376ac(char *base, int n, int *key, C090376ac *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf090376ac(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C09038d98 { int x; };
int cmpf09038d98(C09038d98 *, char *, int *) __asm__("FUN_09038d78");
int f09038d98(char *base, int n, int *key, C09038d98 *cmp) __asm__("FUN_09038d98");
int f09038d98(char *base, int n, int *key, C09038d98 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf09038d98(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0904796c { int x; };
int cmpf0904796c(C0904796c *, char *, int *) __asm__("FUN_0904794c");
int f0904796c(char *base, int n, int *key, C0904796c *cmp) __asm__("FUN_0904796c");
int f0904796c(char *base, int n, int *key, C0904796c *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0904796c(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C090479fc { int x; };
int cmpf090479fc(C090479fc *, char *, int *) __asm__("FUN_090479e0");
int f090479fc(char *base, int n, int *key, C090479fc *cmp) __asm__("FUN_090479fc");
int f090479fc(char *base, int n, int *key, C090479fc *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf090479fc(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0904b218 { int x; };
int cmpf0904b218(C0904b218 *, char *, int *) __asm__("FUN_0904b1fc");
int f0904b218(char *base, int n, int *key, C0904b218 *cmp) __asm__("FUN_0904b218");
int f0904b218(char *base, int n, int *key, C0904b218 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0904b218(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C093a64a8 { int x; };
int cmpf093a64a8(C093a64a8 *, char *, int *) __asm__("FUN_093a6488");
int f093a64a8(char *base, int n, int *key, C093a64a8 *cmp) __asm__("FUN_093a64a8");
int f093a64a8(char *base, int n, int *key, C093a64a8 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf093a64a8(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C093b4570 { int x; };
int cmpf093b4570(C093b4570 *, char *, int *) __asm__("FUN_093b4554");
int f093b4570(char *base, int n, int *key, C093b4570 *cmp) __asm__("FUN_093b4570");
int f093b4570(char *base, int n, int *key, C093b4570 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf093b4570(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}
