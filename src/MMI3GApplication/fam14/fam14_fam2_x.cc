/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:                   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct C08064420 { int x; };
int cmpf08064420(C08064420 *, char *, int *) __asm__("FUN_0806435c");
int f08064420(char *base, int n, int *key, C08064420 *cmp) __asm__("FUN_08064420");
int f08064420(char *base, int n, int *key, C08064420 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08064420(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0806f1dc { int x; };
int cmpf0806f1dc(C0806f1dc *, char *, int *) __asm__("FUN_0806f1c0");
int f0806f1dc(char *base, int n, int *key, C0806f1dc *cmp) __asm__("FUN_0806f1dc");
int f0806f1dc(char *base, int n, int *key, C0806f1dc *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0806f1dc(cmp, b + (lo + half) * 20, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C080701d0 { int x; };
int cmpf080701d0(C080701d0 *, char *, int *) __asm__("FUN_08070130");
int f080701d0(char *base, int n, int *key, C080701d0 *cmp) __asm__("FUN_080701d0");
int f080701d0(char *base, int n, int *key, C080701d0 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf080701d0(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C080827d8 { int x; };
int cmpf080827d8(C080827d8 *, char *, int *) __asm__("FUN_080827bc");
int f080827d8(char *base, int n, int *key, C080827d8 *cmp) __asm__("FUN_080827d8");
int f080827d8(char *base, int n, int *key, C080827d8 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf080827d8(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08093790 { int x; };
int cmpf08093790(C08093790 *, char *, int *) __asm__("FUN_08093490");
int f08093790(char *base, int n, int *key, C08093790 *cmp) __asm__("FUN_08093790");
int f08093790(char *base, int n, int *key, C08093790 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08093790(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C080a5190 { int x; };
int cmpf080a5190(C080a5190 *, char *, int *) __asm__("FUN_080a5164");
int f080a5190(char *base, int n, int *key, C080a5190 *cmp) __asm__("FUN_080a5190");
int f080a5190(char *base, int n, int *key, C080a5190 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf080a5190(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C080a5234 { int x; };
int cmpf080a5234(C080a5234 *, char *, int *) __asm__("FUN_080a5208");
int f080a5234(char *base, int n, int *key, C080a5234 *cmp) __asm__("FUN_080a5234");
int f080a5234(char *base, int n, int *key, C080a5234 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf080a5234(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C080ac6b8 { int x; };
int cmpf080ac6b8(C080ac6b8 *, char *, int *) __asm__("FUN_080ac68c");
int f080ac6b8(char *base, int n, int *key, C080ac6b8 *cmp) __asm__("FUN_080ac6b8");
int f080ac6b8(char *base, int n, int *key, C080ac6b8 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf080ac6b8(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C081551a8 { int x; };
int cmpf081551a8(C081551a8 *, char *, int *) __asm__("FUN_0815518c");
int f081551a8(char *base, int n, int *key, C081551a8 *cmp) __asm__("FUN_081551a8");
int f081551a8(char *base, int n, int *key, C081551a8 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf081551a8(cmp, b + (lo + half) * 28, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C081c41d4 { int x; };
int cmpf081c41d4(C081c41d4 *, char *, int *) __asm__("FUN_081c41b4");
int f081c41d4(char *base, int n, int *key, C081c41d4 *cmp) __asm__("FUN_081c41d4");
int f081c41d4(char *base, int n, int *key, C081c41d4 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf081c41d4(cmp, b + (lo + half) * 24, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C081c9270 { int x; };
int cmpf081c9270(C081c9270 *, char *, int *) __asm__("FUN_081c924e");
int f081c9270(char *base, int n, int *key, C081c9270 *cmp) __asm__("FUN_081c9270");
int f081c9270(char *base, int n, int *key, C081c9270 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf081c9270(cmp, b + (lo + half) * 28, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0830d558 { int x; };
int cmpf0830d558(C0830d558 *, char *, int *) __asm__("FUN_0830d544");
int f0830d558(char *base, int n, int *key, C0830d558 *cmp) __asm__("FUN_0830d558");
int f0830d558(char *base, int n, int *key, C0830d558 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0830d558(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0830d814 { int x; };
int cmpf0830d814(C0830d814 *, char *, int *) __asm__("FUN_0830d7f8");
int f0830d814(char *base, int n, int *key, C0830d814 *cmp) __asm__("FUN_0830d814");
int f0830d814(char *base, int n, int *key, C0830d814 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0830d814(cmp, b + (lo + half) * 20, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0830d8a8 { int x; };
int cmpf0830d8a8(C0830d8a8 *, char *, int *) __asm__("FUN_0830d88c");
int f0830d8a8(char *base, int n, int *key, C0830d8a8 *cmp) __asm__("FUN_0830d8a8");
int f0830d8a8(char *base, int n, int *key, C0830d8a8 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0830d8a8(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08349a70 { int x; };
int cmpf08349a70(C08349a70 *, char *, int *) __asm__("FUN_08349a54");
int f08349a70(char *base, int n, int *key, C08349a70 *cmp) __asm__("FUN_08349a70");
int f08349a70(char *base, int n, int *key, C08349a70 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08349a70(cmp, b + (lo + half) * 20, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0834c0c4 { int x; };
int cmpf0834c0c4(C0834c0c4 *, char *, int *) __asm__("FUN_0834c0b0");
int f0834c0c4(char *base, int n, int *key, C0834c0c4 *cmp) __asm__("FUN_0834c0c4");
int f0834c0c4(char *base, int n, int *key, C0834c0c4 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0834c0c4(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0834c29c { int x; };
int cmpf0834c29c(C0834c29c *, char *, int *) __asm__("FUN_0834c280");
int f0834c29c(char *base, int n, int *key, C0834c29c *cmp) __asm__("FUN_0834c29c");
int f0834c29c(char *base, int n, int *key, C0834c29c *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0834c29c(cmp, b + (lo + half) * 84, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C083d1d90 { int x; };
int cmpf083d1d90(C083d1d90 *, char *, int *) __asm__("FUN_083d1d74");
int f083d1d90(char *base, int n, int *key, C083d1d90 *cmp) __asm__("FUN_083d1d90");
int f083d1d90(char *base, int n, int *key, C083d1d90 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf083d1d90(cmp, b + (lo + half) * 24, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}
