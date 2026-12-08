/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int c0870cb60(const char *, const char *) __asm__("FUN_085cc240");
int f0870cb60(const char *a, const char *b, int n) __asm__("FUN_0870cb60");
int f0870cb60(const char *a, const char *b, int n)
{
    int r = a == b;
    if (!r) {
        int x = a != 0, y = b != 0;
        if (x & y) {
            if (n >= 0) {
                r = 1;
                if (n-- > 0) {
                    do {
                        r &= -(c0870cb60(a + n * 52, b + n * 52) != 0);
                    } while (n-- > 0 && r);
                }
            }
        }
    }
    return r;
}

int c0870cc04(const char *, const char *) __asm__("FUN_09078180");
int f0870cc04(const char *a, const char *b, int n) __asm__("FUN_0870cc04");
int f0870cc04(const char *a, const char *b, int n)
{
    int r = a == b;
    if (!r) {
        int x = a != 0, y = b != 0;
        if (x & y) {
            if (n >= 0) {
                r = 1;
                if (n-- > 0) {
                    do {
                        r &= -(c0870cc04(a + n * 20, b + n * 20) != 0);
                    } while (n-- > 0 && r);
                }
            }
        }
    }
    return r;
}

int c0870cca8(const char *, const char *) __asm__("FUN_09078324");
int f0870cca8(const char *a, const char *b, int n) __asm__("FUN_0870cca8");
int f0870cca8(const char *a, const char *b, int n)
{
    int r = a == b;
    if (!r) {
        int x = a != 0, y = b != 0;
        if (x & y) {
            if (n >= 0) {
                r = 1;
                if (n-- > 0) {
                    do {
                        r &= -(c0870cca8(a + n * 124, b + n * 124) != 0);
                    } while (n-- > 0 && r);
                }
            }
        }
    }
    return r;
}

int c0870cd4c(const char *, const char *) __asm__("FUN_085ccb20");
int f0870cd4c(const char *a, const char *b, int n) __asm__("FUN_0870cd4c");
int f0870cd4c(const char *a, const char *b, int n)
{
    int r = a == b;
    if (!r) {
        int x = a != 0, y = b != 0;
        if (x & y) {
            if (n >= 0) {
                r = 1;
                if (n-- > 0) {
                    do {
                        r &= -(c0870cd4c(a + n * 72, b + n * 72) != 0);
                    } while (n-- > 0 && r);
                }
            }
        }
    }
    return r;
}

int c0870ce94(const char *, const char *) __asm__("FUN_09077ea4");
int f0870ce94(const char *a, const char *b, int n) __asm__("FUN_0870ce94");
int f0870ce94(const char *a, const char *b, int n)
{
    int r = a == b;
    if (!r) {
        int x = a != 0, y = b != 0;
        if (x & y) {
            if (n >= 0) {
                r = 1;
                if (n-- > 0) {
                    do {
                        r &= -(c0870ce94(a + n * 24, b + n * 24) != 0);
                    } while (n-- > 0 && r);
                }
            }
        }
    }
    return r;
}

int c0870cf38(const char *, const char *) __asm__("FUN_085ce7f4");
int f0870cf38(const char *a, const char *b, int n) __asm__("FUN_0870cf38");
int f0870cf38(const char *a, const char *b, int n)
{
    int r = a == b;
    if (!r) {
        int x = a != 0, y = b != 0;
        if (x & y) {
            if (n >= 0) {
                r = 1;
                if (n-- > 0) {
                    do {
                        r &= -(c0870cf38(a + n * 44, b + n * 44) != 0);
                    } while (n-- > 0 && r);
                }
            }
        }
    }
    return r;
}
