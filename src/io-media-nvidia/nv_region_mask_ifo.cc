/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c */
extern "C" {
int fprintf(void *f, const char *fmt, ...);
}

#define NV_STDERR ((void *)0x08380678)

struct gl_Dev;

unsigned char gl_dev_on(gl_Dev *d) __asm__("FUN_08207400");

struct rm_Ctl {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual gl_Dev *dev();
};

struct rm_Regs {
    void set_region(int v) __asm__("FUN_08260fa0");
};

struct rm_Player {
    virtual void v0();
    virtual void v1();
    virtual rm_Ctl *ctl();
    char pad[100];
    unsigned char region;
    char pad2[35];
    rm_Regs regs;
    int SetRegionMaskIfo(unsigned char mask) __asm__("FUN_08205f20");
};

extern const char s_drive_region[] __asm__("s_082bb908");
extern const char s_disc_region[] __asm__("s_082bb8ec");
extern const char s_set_region_mask[] __asm__("s_082bb8d8");

int rm_Player::SetRegionMaskIfo(unsigned char mask)
{
    unsigned n = gl_dev_on(ctl()->dev());

    if (n) {
        if (!mask)
            mask = ~(1 << (n - 1));
        else if (mask >> (n - 1) & 1) {
            fprintf(NV_STDERR, s_drive_region, s_set_region_mask);
            return 0x8000003e;
        }
    }
    unsigned r = region;
    unsigned i = 0;
    if (r) {
        if (__builtin_expect(mask >> (r - 1) & 1, 0)) {
            fprintf(NV_STDERR, s_disc_region, s_set_region_mask);
            return 0x8000003e;
        }
        regs.set_region(r);
    } else {
        for (; i <= 7; i++)
            if ((mask >> i & 1) == 0) {
                regs.set_region(1 << i);
                return 0;
            }
        regs.set_region(1);
    }
    return 0;
}
