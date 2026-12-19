/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int lt08cf757c(const char *, const char *) __asm__("FUN_08cf64ac");
int f08cf757c(const char *b, int n, const char *key) __asm__("FUN_08cf757c");
int f08cf757c(const char *b, int n, const char *key)
{
    int lo = 0;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        const char *mid = b + (lo + half) * 12;
        if (!lt08cf757c(mid, key) && lt08cf757c(key, mid)) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}


int lt08cf7680(const char *, const char *) __asm__("FUN_08cf63b8");
int f08cf7680(const char *b, int n, const char *key) __asm__("FUN_08cf7680");
int f08cf7680(const char *b, int n, const char *key)
{
    int lo = 0;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        const char *mid = b + (lo + half) * 20;
        if (!lt08cf7680(mid, key) && lt08cf7680(key, mid)) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}


int lt08d1218c(const char *, const char *) __asm__("FUN_08d12080");
int f08d1218c(const char *b, int n, const char *key) __asm__("FUN_08d1218c");
int f08d1218c(const char *b, int n, const char *key)
{
    int lo = 0;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        const char *mid = b + (lo + half) * 28;
        if (!lt08d1218c(mid, key) && lt08d1218c(key, mid)) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}
