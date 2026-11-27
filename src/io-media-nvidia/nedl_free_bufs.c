/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
void nedl_free_bufs(void *self) __asm__("FUN_0809bf80");
void nedl_unmap_a(void *p, int a, int b, int c, int d, int e) __asm__("FUN_0814a980");
void nedl_unmap_b(void *p, int a, unsigned int color) __asm__("FUN_081482e0");

static __inline__ unsigned int nv_color(unsigned int a, unsigned int y, unsigned int u, unsigned int v)
{
    return (a << 24) | (y << 16) | (u << 8) | v;
}

#define F(s, o) (*(int *)((char *)(s) + (o)))

void nedl_free_bufs(void *self)
{
    unsigned int i;
    for (i = 0; i < 4; i++)
        if (F(self, 0x28c + i * 4))
            nedl_unmap_a((void *)F(self, 0x28c + i * 4), 0, 0, 0, 0, 0);
    for (i = 0; i < 5; i++)
        if (F(self, 0x2a4 + i * 4))
            nedl_unmap_b((void *)F(self, 0x2a4 + i * 4), 0, nv_color(0xff, 0x10, 0x80, 0x80));
}
