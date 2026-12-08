/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void cp(void *dst, const void *src) __asm__("FUN_080641d0");
void init0907a9d0(char *self, char a, const void *b, const void *c, const void *d, const void *e, const void *f, const void *g,
                  const void *h) __asm__("FUN_0907a9d0");

void init0907a9d0(char *self, char a, const void *b, const void *c, const void *d, const void *e, const void *f, const void *g,
                  const void *h)
{
    self[0] = a;
    cp(self + 4, b);
    cp(self + 8, c);
    cp(self + 12, d);
    cp(self + 16, e);
    cp(self + 20, f);
    cp(self + 24, g);
    cp(self + 28, h);
}
