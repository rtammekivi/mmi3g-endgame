/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvHmsf {
    unsigned char h, m, s, f;
    void Set(unsigned char h, unsigned char m, unsigned char s, unsigned char f) __asm__("FUN_08112e80");
};

struct gj_Fmt;

int gj_cfg_set_fmt(char *p, const gj_Fmt *f) __asm__("FUN_08205b60");
void gj_sub_reset(char *s) __asm__("FUN_08260800");
void gj_sub_sync(char *s, const gj_Fmt *f) __asm__("FUN_082608a0");

int gj_cfg_init(char *p, const gj_Fmt *f) __asm__("FUN_082059a0");
int gj_cfg_init(char *p, const gj_Fmt *f)
{
    int r = gj_cfg_set_fmt(p, f);
    if (r)
        return r;
    gj_sub_reset(p + 0x8c);
    gj_sub_sync(p + 0x8c, f);
    int *s = (int *)(p + 0x1bc);
    s[6] = 0x10000;
    s[4] = 0;
    s[7] = 0;
    s[9] = 0;
    s[10] = 0;
    s[11] = 0;
    s[12] = 0;
    s[13] = 0;
    s[14] = 0;
    ((NvHmsf *)(p + 0x1f8))->Set(0, 0, 0, 0);
    int *t = (int *)(p + 0x1fc);
    *(int *)(p + 0x1fc) = 1;
    ((NvHmsf *)(p + 0x200))->Set(0, 0, 0, 0);
    ((NvHmsf *)(p + 0x204))->Set(0, 0, 0, 0);
    ((NvHmsf *)(p + 0x208))->Set(0, 0, 0, 0);
    t[4] = 0;
    t[5] = 0;
    t[6] = 1;
    t[7] = 0;
    t[8] = 1;
    t[9] = 0;
    t[10] = 0;
    t[11] = 0;
    t[12] = 0;
    t[13] = 0;
    p[0x234] = 0;
    return 0;
}
