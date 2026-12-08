/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
int c08771a9c(void *o, void *a, const int *b) __asm__("FUN_08771a80");

int f08771a9c(char *arr, int n, const int *key, void *cmp) __asm__("FUN_08771a9c");
int f08771a9c(char *arr, int n, const int *key, void *cmp)
{
    int lo = 0;
    while (n > 0) {
        int h = n / 2;
        int v = h;
        if (c08771a9c(cmp, arr + (lo + h) * 20, key) > 0) {
            v++;
            n -= v;
            lo += v;
            v = n;
        }
        n = v;
    }
    return lo;
}
