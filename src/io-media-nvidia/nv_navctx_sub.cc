/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gi_sub {
    int x0;
};

struct gi_rec {
    int x0;
    int x4;
    int x8;
    int x12;
};

struct gi_ctx {
    char pad0[0x15328];
    gi_sub sub;
    char pad1532c[0x1573c - 0x1532c];
    gi_rec rec;

    gi_sub *get_sub() __asm__("FUN_081fede0");
    int init_rec() __asm__("FUN_081fee00");
};

int gi_sub_open(gi_sub *s) __asm__("FUN_0824b9a0");

gi_sub *gi_ctx::get_sub()
{
    return &sub;
}

int gi_ctx::init_rec()
{
    gi_rec *r = &rec;
    r->x12 = gi_sub_open(&sub);
    return 0;
}
