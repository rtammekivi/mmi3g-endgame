/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

int cmp0898ad90(int, char *, int) __asm__("FUN_0898ad74");

int f0898ad90(char *base, int n, int key, int ctx) __asm__("FUN_0898ad90");
int f0898ad90(char *base, int n, int key, int ctx)
{
    int lo = 0;
    while (n > 0) {
        int half = n / 2;
        if (cmp0898ad90(ctx, base + (lo + half) * 8, key) > 0) {
            half++;
            n -= half;
            lo += half;
            half = n;
        }
        n = half;
    }
    return lo;
}

void init0898b1d0(int *, char *) __asm__("FUN_0898b1c0");
char *at0898b1d0(char *, int) __asm__("FUN_08989988");

int f0898b1d0(char *self, int key) __asm__("FUN_0898b1d0");
int f0898b1d0(char *self, int key)
{
    int x;
    init0898b1d0(&x, self + 24);
    int n = *(int *)self;
    char *p = 0;
    if (n > 0)
        p = at0898b1d0(self, 0);
    return f0898ad90(p, n, key, (int)&x);
}
