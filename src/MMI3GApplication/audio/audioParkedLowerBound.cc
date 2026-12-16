/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct C08438ec0 { int x; };
int cmp08438ec0(C08438ec0 *, char *, int *) __asm__("FUN_08438ea0");
int f08438ec0(char *base, int n, int *key, C08438ec0 *cmp) __asm__("FUN_08438ec0");
int f08438ec0(char *base, int n, int *key, C08438ec0 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmp08438ec0(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C084396b4 { int x; };
int cmp084396b4(C084396b4 *, char *, int *) __asm__("FUN_084396a0");
int f084396b4(char *base, int n, int *key, C084396b4 *cmp) __asm__("FUN_084396b4");
int f084396b4(char *base, int n, int *key, C084396b4 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmp084396b4(cmp, b + (lo + half) * 12, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0843989c { int x; };
int cmp0843989c(C0843989c *, char *, int *) __asm__("FUN_08439888");
int f0843989c(char *base, int n, int *key, C0843989c *cmp) __asm__("FUN_0843989c");
int f0843989c(char *base, int n, int *key, C0843989c *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmp0843989c(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0843fb60 { int x; };
int cmp0843fb60(C0843fb60 *, char *, int *) __asm__("FUN_0843fb44");
int f0843fb60(char *base, int n, int *key, C0843fb60 *cmp) __asm__("FUN_0843fb60");
int f0843fb60(char *base, int n, int *key, C0843fb60 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmp0843fb60(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}

struct C0843fbf0 { int x; };
int cmp0843fbf0(C0843fbf0 *, char *, int *) __asm__("FUN_0843fbd4");
int f0843fbf0(char *base, int n, int *key, C0843fbf0 *cmp) __asm__("FUN_0843fbf0");
int f0843fbf0(char *base, int n, int *key, C0843fbf0 *cmp)
{
    int lo = 0;
    char *const &b = base;
    while (n > 0) {
        int half = n / 2;
        int m = half;
        if (cmp0843fbf0(cmp, b + (lo + half) * 8, key) > 0) {
            m = half + 1;
            n -= m;
            lo += m;
            m = n;
        }
        n = m;
    }
    return lo;
}
