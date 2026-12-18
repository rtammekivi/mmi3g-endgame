/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:                        _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct C08052dd0 { int x; };
int cmpf08052dd0(C08052dd0 *, char *, int *) __asm__("FUN_08052cf8");
int f08052dd0(char *base, int n, int *key, C08052dd0 *cmp) __asm__("FUN_08052dd0");
int f08052dd0(char *base, int n, int *key, C08052dd0 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08052dd0(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08060b3c { int x; };
int cmpf08060b3c(C08060b3c *, char *, int *) __asm__("FUN_08060afc");
int f08060b3c(char *base, int n, int *key, C08060b3c *cmp) __asm__("FUN_08060b3c");
int f08060b3c(char *base, int n, int *key, C08060b3c *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08060b3c(cmp, b + (lo + half) * 16, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08064b14 { int x; };
int cmpf08064b14(C08064b14 *, char *, int *) __asm__("FUN_08064af4");
int f08064b14(char *base, int n, int *key, C08064b14 *cmp) __asm__("FUN_08064b14");
int f08064b14(char *base, int n, int *key, C08064b14 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08064b14(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08066324 { int x; };
int cmpf08066324(C08066324 *, char *, int *) __asm__("FUN_08066058");
int f08066324(char *base, int n, int *key, C08066324 *cmp) __asm__("FUN_08066324");
int f08066324(char *base, int n, int *key, C08066324 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08066324(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08066980 { int x; };
int cmpf08066980(C08066980 *, char *, int *) __asm__("FUN_08066960");
int f08066980(char *base, int n, int *key, C08066980 *cmp) __asm__("FUN_08066980");
int f08066980(char *base, int n, int *key, C08066980 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08066980(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0806743c { int x; };
int cmpf0806743c(C0806743c *, char *, int *) __asm__("FUN_0806741c");
int f0806743c(char *base, int n, int *key, C0806743c *cmp) __asm__("FUN_0806743c");
int f0806743c(char *base, int n, int *key, C0806743c *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0806743c(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08068964 { int x; };
int cmpf08068964(C08068964 *, char *, int *) __asm__("FUN_08068944");
int f08068964(char *base, int n, int *key, C08068964 *cmp) __asm__("FUN_08068964");
int f08068964(char *base, int n, int *key, C08068964 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08068964(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C080740d0 { int x; };
int cmpf080740d0(C080740d0 *, char *, int *) __asm__("FUN_080740bc");
int f080740d0(char *base, int n, int *key, C080740d0 *cmp) __asm__("FUN_080740d0");
int f080740d0(char *base, int n, int *key, C080740d0 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf080740d0(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08074158 { int x; };
int cmpf08074158(C08074158 *, char *, int *) __asm__("FUN_08074144");
int f08074158(char *base, int n, int *key, C08074158 *cmp) __asm__("FUN_08074158");
int f08074158(char *base, int n, int *key, C08074158 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08074158(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C080741e8 { int x; };
int cmpf080741e8(C080741e8 *, char *, int *) __asm__("FUN_080741cc");
int f080741e8(char *base, int n, int *key, C080741e8 *cmp) __asm__("FUN_080741e8");
int f080741e8(char *base, int n, int *key, C080741e8 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf080741e8(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08076ebc { int x; };
int cmpf08076ebc(C08076ebc *, char *, int *) __asm__("FUN_08076e0c");
int f08076ebc(char *base, int n, int *key, C08076ebc *cmp) __asm__("FUN_08076ebc");
int f08076ebc(char *base, int n, int *key, C08076ebc *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08076ebc(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0807cd7c { int x; };
int cmpf0807cd7c(C0807cd7c *, char *, int *) __asm__("FUN_0807cb98");
int f0807cd7c(char *base, int n, int *key, C0807cd7c *cmp) __asm__("FUN_0807cd7c");
int f0807cd7c(char *base, int n, int *key, C0807cd7c *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0807cd7c(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0808dc50 { int x; };
int cmpf0808dc50(C0808dc50 *, char *, int *) __asm__("FUN_0808dc30");
int f0808dc50(char *base, int n, int *key, C0808dc50 *cmp) __asm__("FUN_0808dc50");
int f0808dc50(char *base, int n, int *key, C0808dc50 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0808dc50(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0808f95c { int x; };
int cmpf0808f95c(C0808f95c *, char *, int *) __asm__("FUN_0808f93c");
int f0808f95c(char *base, int n, int *key, C0808f95c *cmp) __asm__("FUN_0808f95c");
int f0808f95c(char *base, int n, int *key, C0808f95c *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0808f95c(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0808f9f0 { int x; };
int cmpf0808f9f0(C0808f9f0 *, char *, int *) __asm__("FUN_0808f9d0");
int f0808f9f0(char *base, int n, int *key, C0808f9f0 *cmp) __asm__("FUN_0808f9f0");
int f0808f9f0(char *base, int n, int *key, C0808f9f0 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0808f9f0(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0808fd48 { int x; };
int cmpf0808fd48(C0808fd48 *, char *, int *) __asm__("FUN_0808fd28");
int f0808fd48(char *base, int n, int *key, C0808fd48 *cmp) __asm__("FUN_0808fd48");
int f0808fd48(char *base, int n, int *key, C0808fd48 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0808fd48(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08096ff0 { int x; };
int cmpf08096ff0(C08096ff0 *, char *, int *) __asm__("FUN_08096fd0");
int f08096ff0(char *base, int n, int *key, C08096ff0 *cmp) __asm__("FUN_08096ff0");
int f08096ff0(char *base, int n, int *key, C08096ff0 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08096ff0(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08099718 { int x; };
int cmpf08099718(C08099718 *, char *, int *) __asm__("FUN_080996fc");
int f08099718(char *base, int n, int *key, C08099718 *cmp) __asm__("FUN_08099718");
int f08099718(char *base, int n, int *key, C08099718 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08099718(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08184c68 { int x; };
int cmpf08184c68(C08184c68 *, char *, int *) __asm__("FUN_08184c48");
int f08184c68(char *base, int n, int *key, C08184c68 *cmp) __asm__("FUN_08184c68");
int f08184c68(char *base, int n, int *key, C08184c68 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08184c68(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08184cfc { int x; };
int cmpf08184cfc(C08184cfc *, char *, int *) __asm__("FUN_08184cdc");
int f08184cfc(char *base, int n, int *key, C08184cfc *cmp) __asm__("FUN_08184cfc");
int f08184cfc(char *base, int n, int *key, C08184cfc *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08184cfc(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C081abd58 { int x; };
int cmpf081abd58(C081abd58 *, char *, int *) __asm__("FUN_081abd38");
int f081abd58(char *base, int n, int *key, C081abd58 *cmp) __asm__("FUN_081abd58");
int f081abd58(char *base, int n, int *key, C081abd58 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf081abd58(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C081c9120 { int x; };
int cmpf081c9120(C081c9120 *, char *, int *) __asm__("FUN_081c90fe");
int f081c9120(char *base, int n, int *key, C081c9120 *cmp) __asm__("FUN_081c9120");
int f081c9120(char *base, int n, int *key, C081c9120 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf081c9120(cmp, b + (lo + half) * 32, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0830d944 { int x; };
int cmpf0830d944(C0830d944 *, char *, int *) __asm__("FUN_0830d930");
int f0830d944(char *base, int n, int *key, C0830d944 *cmp) __asm__("FUN_0830d944");
int f0830d944(char *base, int n, int *key, C0830d944 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0830d944(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}
