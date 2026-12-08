/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct C0868af90 { int x; };
int cmpf0868af90(C0868af90 *, char *, int *) __asm__("FUN_0868af7c");
int f0868af90(char *base, int n, int *key, C0868af90 *cmp) __asm__("FUN_0868af90");
int f0868af90(char *base, int n, int *key, C0868af90 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0868af90(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C086a1d2c { int x; };
int cmpf086a1d2c(C086a1d2c *, char *, int *) __asm__("FUN_086a1d10");
int f086a1d2c(char *base, int n, int *key, C086a1d2c *cmp) __asm__("FUN_086a1d2c");
int f086a1d2c(char *base, int n, int *key, C086a1d2c *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf086a1d2c(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C086bd160 { int x; };
int cmpf086bd160(C086bd160 *, char *, int *) __asm__("FUN_086bd14c");
int f086bd160(char *base, int n, int *key, C086bd160 *cmp) __asm__("FUN_086bd160");
int f086bd160(char *base, int n, int *key, C086bd160 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf086bd160(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C086ccb04 { int x; };
int cmpf086ccb04(C086ccb04 *, char *, int *) __asm__("FUN_086ccae8");
int f086ccb04(char *base, int n, int *key, C086ccb04 *cmp) __asm__("FUN_086ccb04");
int f086ccb04(char *base, int n, int *key, C086ccb04 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf086ccb04(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C086ec6e8 { int x; };
int cmpf086ec6e8(C086ec6e8 *, char *, int *) __asm__("FUN_086ec6d4");
int f086ec6e8(char *base, int n, int *key, C086ec6e8 *cmp) __asm__("FUN_086ec6e8");
int f086ec6e8(char *base, int n, int *key, C086ec6e8 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf086ec6e8(cmp, b + (lo + half) * 16, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C086f4518 { int x; };
int cmpf086f4518(C086f4518 *, char *, int *) __asm__("FUN_086f44fc");
int f086f4518(char *base, int n, int *key, C086f4518 *cmp) __asm__("FUN_086f4518");
int f086f4518(char *base, int n, int *key, C086f4518 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf086f4518(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}
