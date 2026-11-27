/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_cfg {
    int x0;
    int x4;
    int x8;
};

void nv_vip_set(void *dev, int a, int b) __asm__("FUN_0809fa60");

int nv_capture_set(void *self, struct nv_cfg *p) __asm__("FUN_0809d220");
int nv_capture_nop(void *self, struct nv_cfg *p);
int nv_capture_flag(void *self, struct nv_cfg *p);

#define F(s, o) (*(int *)((char *)(s) + (o)))

int nv_capture_set(void *self, struct nv_cfg *p)
{
    nv_vip_set((void *)F(self, 0x210), p->x4, p->x8);
    return 0;
}

int nv_capture_nop(void *self, struct nv_cfg *p)
{
    return 0;
}

int nv_capture_flag(void *self, struct nv_cfg *p)
{
    F(self, 0x4f4) = p->x4 != p->x8;
    return 0;
}
