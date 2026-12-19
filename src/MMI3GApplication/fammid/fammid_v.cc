/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int f08335f20(const int *a, const int *b, int n) __asm__("FUN_08335f20");
int f08335f20(const int *a, const int *b, int n)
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

int f0844ba48(const int *a, const int *b, int n) __asm__("FUN_0844ba48");
int f0844ba48(const int *a, const int *b, int n)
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

int f0846c5e0(const int *a, const int *b, int n) __asm__("FUN_0846c5e0");
int f0846c5e0(const int *a, const int *b, int n)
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
