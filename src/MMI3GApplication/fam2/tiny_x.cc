/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:         _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct C08545048 { int x; };
int cmpf08545048(C08545048 *, char *, int *) __asm__("FUN_08545028");
int f08545048(char *base, int n, int *key, C08545048 *cmp) __asm__("FUN_08545048");
int f08545048(char *base, int n, int *key, C08545048 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08545048(cmp, b + (lo + half) * 44, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08548cf0 { int x; };
int cmpf08548cf0(C08548cf0 *, char *, int *) __asm__("FUN_08548cd8");
int f08548cf0(char *base, int n, int *key, C08548cf0 *cmp) __asm__("FUN_08548cf0");
int f08548cf0(char *base, int n, int *key, C08548cf0 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08548cf0(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C085d7c14 { int x; };
int cmpf085d7c14(C085d7c14 *, char *, int *) __asm__("FUN_085d7bf8");
int f085d7c14(char *base, int n, int *key, C085d7c14 *cmp) __asm__("FUN_085d7c14");
int f085d7c14(char *base, int n, int *key, C085d7c14 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf085d7c14(cmp, b + (lo + half) * 28, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C085d7ca8 { int x; };
int cmpf085d7ca8(C085d7ca8 *, char *, int *) __asm__("FUN_085d7c8c");
int f085d7ca8(char *base, int n, int *key, C085d7ca8 *cmp) __asm__("FUN_085d7ca8");
int f085d7ca8(char *base, int n, int *key, C085d7ca8 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf085d7ca8(cmp, b + (lo + half) * 60, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C085e8200 { int x; };
int cmpf085e8200(C085e8200 *, char *, int *) __asm__("FUN_085e81e4");
int f085e8200(char *base, int n, int *key, C085e8200 *cmp) __asm__("FUN_085e8200");
int f085e8200(char *base, int n, int *key, C085e8200 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf085e8200(cmp, b + (lo + half) * 24, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C085e8294 { int x; };
int cmpf085e8294(C085e8294 *, char *, int *) __asm__("FUN_085e8278");
int f085e8294(char *base, int n, int *key, C085e8294 *cmp) __asm__("FUN_085e8294");
int f085e8294(char *base, int n, int *key, C085e8294 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf085e8294(cmp, b + (lo + half) * 72, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C085e8328 { int x; };
int cmpf085e8328(C085e8328 *, char *, int *) __asm__("FUN_085e830c");
int f085e8328(char *base, int n, int *key, C085e8328 *cmp) __asm__("FUN_085e8328");
int f085e8328(char *base, int n, int *key, C085e8328 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf085e8328(cmp, b + (lo + half) * 24, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C085ee4e0 { int x; };
int cmpf085ee4e0(C085ee4e0 *, char *, int *) __asm__("FUN_085ee4c4");
int f085ee4e0(char *base, int n, int *key, C085ee4e0 *cmp) __asm__("FUN_085ee4e0");
int f085ee4e0(char *base, int n, int *key, C085ee4e0 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf085ee4e0(cmp, b + (lo + half) * 44, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}
