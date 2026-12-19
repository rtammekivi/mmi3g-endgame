/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int lt092fc010(const char *, const char *) __asm__("FUN_09352460");
int f092fc010(const char *b, int n, const char *key) __asm__("FUN_092fc010");
int f092fc010(const char *b, int n, const char *key)
{
    int lo = 0;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        const char *mid = b + (lo + half) * 12;
        if (!lt092fc010(mid, key) && lt092fc010(key, mid)) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

int lt0934cfe4(const char *, const char *) __asm__("FUN_093498e8");
int f0934cfe4(const char *b, int n, const char *key) __asm__("FUN_0934cfe4");
int f0934cfe4(const char *b, int n, const char *key)
{
    int lo = 0;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        const char *mid = b + (lo + half) * 28;
        if (!lt0934cfe4(mid, key) && lt0934cfe4(key, mid)) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

int lt0934d068(const char *, const char *) __asm__("FUN_093498e8");
int f0934d068(const char *b, int n, const char *key) __asm__("FUN_0934d068");
int f0934d068(const char *b, int n, const char *key)
{
    int lo = 0;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        const char *mid = b + (lo + half) * 40;
        if (!lt0934d068(mid, key) && lt0934d068(key, mid)) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

int lt0934d940(const char *, const char *) __asm__("FUN_093498cc");
int f0934d940(const char *b, int n, const char *key) __asm__("FUN_0934d940");
int f0934d940(const char *b, int n, const char *key)
{
    int lo = 0;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        const char *mid = b + (lo + half) * 12;
        if (!lt0934d940(mid, key) && lt0934d940(key, mid)) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

int lt09364258(const char *, const char *) __asm__("FUN_09362760");
int f09364258(const char *b, int n, const char *key) __asm__("FUN_09364258");
int f09364258(const char *b, int n, const char *key)
{
    int lo = 0;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        const char *mid = b + (lo + half) * 12;
        if (!lt09364258(mid, key) && lt09364258(key, mid)) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

int lt0936cfec(const char *, const char *) __asm__("FUN_0936af50");
int f0936cfec(const char *b, int n, const char *key) __asm__("FUN_0936cfec");
int f0936cfec(const char *b, int n, const char *key)
{
    int lo = 0;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        const char *mid = b + (lo + half) * 56;
        if (!lt0936cfec(mid, key) && lt0936cfec(key, mid)) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}
