/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fpscr_values=0x0837a6b4 */
struct NvSrcFmt {
    char pad0[20];
    unsigned rate;
    char pad24[16];
    unsigned pos;
    unsigned skip;
    unsigned step0;
    volatile unsigned step;
};

struct NvSrcD {
    void *vt;
    char pad4[68];
    volatile float speed;
    char pad4c[0x70];
    NvSrcFmt fmt;
};

int nv_src_d_set_speed(NvSrcD *s, float speed) __asm__("FUN_080e5160");
int nv_src_d_set_speed(NvSrcD *s, float speed)
{
    s->speed = speed;
    if (speed == 1.0) {
        s->fmt.skip = 0;
        s->fmt.pos = 0;
        s->fmt.step = 1;
        s->fmt.step0 = 1;
        return 0;
    }
    if (speed == 0.0) {
        s->fmt.skip = 0;
        s->fmt.pos = 0;
        s->fmt.step = 0;
        s->fmt.step0 = 0;
        return 0;
    }
    s->fmt.step = s->fmt.rate * 150 / 1024000;
    float sp = s->speed;
    if (sp > 0.0)
        s->fmt.skip = s->fmt.step * ((unsigned)(sp + 0.99) - 1);
    else if (sp < 0.0)
        s->fmt.skip = s->fmt.step * ((unsigned)(-sp + 0.99) + 1);
    s->fmt.pos = s->fmt.skip;
    s->fmt.step0 = s->fmt.step;
    return 0;
}
