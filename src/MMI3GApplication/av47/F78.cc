/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:                                _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct C08543880 { int x; };
int cmpf08543880(C08543880 *, char *, int *) __asm__("FUN_08543860");
int f08543880(char *base, int n, int *key, C08543880 *cmp) __asm__("FUN_08543880");
int f08543880(char *base, int n, int *key, C08543880 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08543880(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08545828 { int x; };
int cmpf08545828(C08545828 *, char *, int *) __asm__("FUN_08545806");
int f08545828(char *base, int n, int *key, C08545828 *cmp) __asm__("FUN_08545828");
int f08545828(char *base, int n, int *key, C08545828 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08545828(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08548c54 { int x; };
int cmpf08548c54(C08548c54 *, char *, int *) __asm__("FUN_08548c38");
int f08548c54(char *base, int n, int *key, C08548c54 *cmp) __asm__("FUN_08548c54");
int f08548c54(char *base, int n, int *key, C08548c54 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08548c54(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C085ca184 { int x; };
int cmpf085ca184(C085ca184 *, char *, int *) __asm__("FUN_085ca170");
int f085ca184(char *base, int n, int *key, C085ca184 *cmp) __asm__("FUN_085ca184");
int f085ca184(char *base, int n, int *key, C085ca184 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf085ca184(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C08613d78 { int x; };
int cmpf08613d78(C08613d78 *, char *, int *) __asm__("FUN_08613d64");
int f08613d78(char *base, int n, int *key, C08613d78 *cmp) __asm__("FUN_08613d78");
int f08613d78(char *base, int n, int *key, C08613d78 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf08613d78(cmp, b + (lo + half) * 16, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0861e998 { int x; };
int cmpf0861e998(C0861e998 *, char *, int *) __asm__("FUN_0861e984");
int f0861e998(char *base, int n, int *key, C0861e998 *cmp) __asm__("FUN_0861e998");
int f0861e998(char *base, int n, int *key, C0861e998 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0861e998(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0861f708 { int x; };
int cmpf0861f708(C0861f708 *, char *, int *) __asm__("FUN_0861f6f4");
int f0861f708(char *base, int n, int *key, C0861f708 *cmp) __asm__("FUN_0861f708");
int f0861f708(char *base, int n, int *key, C0861f708 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0861f708(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0864ed10 { int x; };
int cmpf0864ed10(C0864ed10 *, char *, int *) __asm__("FUN_0864ecfc");
int f0864ed10(char *base, int n, int *key, C0864ed10 *cmp) __asm__("FUN_0864ed10");
int f0864ed10(char *base, int n, int *key, C0864ed10 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0864ed10(cmp, b + (lo + half) * 16, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865e884 { int x; };
int cmpf0865e884(C0865e884 *, char *, int *) __asm__("FUN_0865e868");
int f0865e884(char *base, int n, int *key, C0865e884 *cmp) __asm__("FUN_0865e884");
int f0865e884(char *base, int n, int *key, C0865e884 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865e884(cmp, b + (lo + half) * 16, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865e914 { int x; };
int cmpf0865e914(C0865e914 *, char *, int *) __asm__("FUN_0865e8f8");
int f0865e914(char *base, int n, int *key, C0865e914 *cmp) __asm__("FUN_0865e914");
int f0865e914(char *base, int n, int *key, C0865e914 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865e914(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865e9a4 { int x; };
int cmpf0865e9a4(C0865e9a4 *, char *, int *) __asm__("FUN_0865e988");
int f0865e9a4(char *base, int n, int *key, C0865e9a4 *cmp) __asm__("FUN_0865e9a4");
int f0865e9a4(char *base, int n, int *key, C0865e9a4 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865e9a4(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865ea34 { int x; };
int cmpf0865ea34(C0865ea34 *, char *, int *) __asm__("FUN_0865ea18");
int f0865ea34(char *base, int n, int *key, C0865ea34 *cmp) __asm__("FUN_0865ea34");
int f0865ea34(char *base, int n, int *key, C0865ea34 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865ea34(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865eac4 { int x; };
int cmpf0865eac4(C0865eac4 *, char *, int *) __asm__("FUN_0865eaa8");
int f0865eac4(char *base, int n, int *key, C0865eac4 *cmp) __asm__("FUN_0865eac4");
int f0865eac4(char *base, int n, int *key, C0865eac4 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865eac4(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865eb54 { int x; };
int cmpf0865eb54(C0865eb54 *, char *, int *) __asm__("FUN_0865eb38");
int f0865eb54(char *base, int n, int *key, C0865eb54 *cmp) __asm__("FUN_0865eb54");
int f0865eb54(char *base, int n, int *key, C0865eb54 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865eb54(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865ebe4 { int x; };
int cmpf0865ebe4(C0865ebe4 *, char *, int *) __asm__("FUN_0865ebc8");
int f0865ebe4(char *base, int n, int *key, C0865ebe4 *cmp) __asm__("FUN_0865ebe4");
int f0865ebe4(char *base, int n, int *key, C0865ebe4 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865ebe4(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865ec74 { int x; };
int cmpf0865ec74(C0865ec74 *, char *, int *) __asm__("FUN_0865ec58");
int f0865ec74(char *base, int n, int *key, C0865ec74 *cmp) __asm__("FUN_0865ec74");
int f0865ec74(char *base, int n, int *key, C0865ec74 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865ec74(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865ed04 { int x; };
int cmpf0865ed04(C0865ed04 *, char *, int *) __asm__("FUN_0865ece8");
int f0865ed04(char *base, int n, int *key, C0865ed04 *cmp) __asm__("FUN_0865ed04");
int f0865ed04(char *base, int n, int *key, C0865ed04 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865ed04(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865ed94 { int x; };
int cmpf0865ed94(C0865ed94 *, char *, int *) __asm__("FUN_0865ed78");
int f0865ed94(char *base, int n, int *key, C0865ed94 *cmp) __asm__("FUN_0865ed94");
int f0865ed94(char *base, int n, int *key, C0865ed94 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865ed94(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865ee24 { int x; };
int cmpf0865ee24(C0865ee24 *, char *, int *) __asm__("FUN_0865ee08");
int f0865ee24(char *base, int n, int *key, C0865ee24 *cmp) __asm__("FUN_0865ee24");
int f0865ee24(char *base, int n, int *key, C0865ee24 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865ee24(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865eeb4 { int x; };
int cmpf0865eeb4(C0865eeb4 *, char *, int *) __asm__("FUN_0865ee98");
int f0865eeb4(char *base, int n, int *key, C0865eeb4 *cmp) __asm__("FUN_0865eeb4");
int f0865eeb4(char *base, int n, int *key, C0865eeb4 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865eeb4(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865ef44 { int x; };
int cmpf0865ef44(C0865ef44 *, char *, int *) __asm__("FUN_0865ef28");
int f0865ef44(char *base, int n, int *key, C0865ef44 *cmp) __asm__("FUN_0865ef44");
int f0865ef44(char *base, int n, int *key, C0865ef44 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865ef44(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865efd4 { int x; };
int cmpf0865efd4(C0865efd4 *, char *, int *) __asm__("FUN_0865efb8");
int f0865efd4(char *base, int n, int *key, C0865efd4 *cmp) __asm__("FUN_0865efd4");
int f0865efd4(char *base, int n, int *key, C0865efd4 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865efd4(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865f064 { int x; };
int cmpf0865f064(C0865f064 *, char *, int *) __asm__("FUN_0865f048");
int f0865f064(char *base, int n, int *key, C0865f064 *cmp) __asm__("FUN_0865f064");
int f0865f064(char *base, int n, int *key, C0865f064 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865f064(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0865f188 { int x; };
int cmpf0865f188(C0865f188 *, char *, int *) __asm__("FUN_0865f16c");
int f0865f188(char *base, int n, int *key, C0865f188 *cmp) __asm__("FUN_0865f188");
int f0865f188(char *base, int n, int *key, C0865f188 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0865f188(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0866e03c { int x; };
int cmpf0866e03c(C0866e03c *, char *, int *) __asm__("FUN_0866e020");
int f0866e03c(char *base, int n, int *key, C0866e03c *cmp) __asm__("FUN_0866e03c");
int f0866e03c(char *base, int n, int *key, C0866e03c *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmpf0866e03c(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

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
