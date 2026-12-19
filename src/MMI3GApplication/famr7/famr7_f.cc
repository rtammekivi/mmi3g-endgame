/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int equalArray08f7c50c(const int *a, const int *b, int n) __asm__("FUN_08f7c50c");
int equalArray08f7c50c(const int *a, const int *b, int n)
{
    int ok = a == b;
    if (!ok) {
        int c = (a != 0) & (b != 0);
        if (c) {
            if (n >= 0) {
                ok = 1;
                if (n-- > 0) {
                    do {
                        ok &= -(a[n] == b[n]);
                    } while (n-- > 0 && ok);
                }
            }
        }
    }
    return ok;
}

int equalArray08f7c58c(const int *a, const int *b, int n) __asm__("FUN_08f7c58c");
int equalArray08f7c58c(const int *a, const int *b, int n)
{
    int ok = a == b;
    if (!ok) {
        int c = (a != 0) & (b != 0);
        if (c) {
            if (n >= 0) {
                ok = 1;
                if (n-- > 0) {
                    do {
                        ok &= -(a[n] == b[n]);
                    } while (n-- > 0 && ok);
                }
            }
        }
    }
    return ok;
}

int equalArray08f7c60c(const int *a, const int *b, int n) __asm__("FUN_08f7c60c");
int equalArray08f7c60c(const int *a, const int *b, int n)
{
    int ok = a == b;
    if (!ok) {
        int c = (a != 0) & (b != 0);
        if (c) {
            if (n >= 0) {
                ok = 1;
                if (n-- > 0) {
                    do {
                        ok &= -(a[n] == b[n]);
                    } while (n-- > 0 && ok);
                }
            }
        }
    }
    return ok;
}

int equalArray08f7c68c(const int *a, const int *b, int n) __asm__("FUN_08f7c68c");
int equalArray08f7c68c(const int *a, const int *b, int n)
{
    int ok = a == b;
    if (!ok) {
        int c = (a != 0) & (b != 0);
        if (c) {
            if (n >= 0) {
                ok = 1;
                if (n-- > 0) {
                    do {
                        ok &= -(a[n] == b[n]);
                    } while (n-- > 0 && ok);
                }
            }
        }
    }
    return ok;
}

int equalArray08f7c70c(const int *a, const int *b, int n) __asm__("FUN_08f7c70c");
int equalArray08f7c70c(const int *a, const int *b, int n)
{
    int ok = a == b;
    if (!ok) {
        int c = (a != 0) & (b != 0);
        if (c) {
            if (n >= 0) {
                ok = 1;
                if (n-- > 0) {
                    do {
                        ok &= -(a[n] == b[n]);
                    } while (n-- > 0 && ok);
                }
            }
        }
    }
    return ok;
}
