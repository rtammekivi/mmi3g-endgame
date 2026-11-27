/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
typedef unsigned int size_t;
extern "C" void *memset(void *s, int c, size_t n);

struct fz_xparser {
    int fz_resid_luma_dc(short *c, int intra) __asm__("FUN_081d6b00");
    int fz_resid_luma_ac(short *c, int blk, int field) __asm__("FUN_081d6b80");
    int fz_resid_luma_4x4(short *c, int blk, int field) __asm__("FUN_081d6c00");
    int fz_resid_chroma_dc(short *c, int comp, int field) __asm__("FUN_081d6ca0");
    int fz_resid_chroma_ac(short *c, int blk, int comp, int field) __asm__("FUN_081d6d20");
};

int fz_cbf_luma_dc(fz_xparser *p) __asm__("FUN_081d9f60");
int fz_cbf(fz_xparser *p, int cat, int blk) __asm__("FUN_081da200");
int fz_cbf_chroma_dc(fz_xparser *p, int comp) __asm__("FUN_081da580");
int fz_cbf_chroma_ac(fz_xparser *p, int blk, int comp) __asm__("FUN_081da840");
void fz_resid_block(fz_xparser *p, short *c, int max, int sig, int last) __asm__("FUN_081d6fc0");


int fz_xparser::fz_resid_luma_dc(short *c, int intra)
{
    if (fz_cbf_luma_dc(this)) {
        memset(c, 0, 32);
        fz_resid_block(this, c, 15, intra ? 105 : 277, 227);
        return 1;
    }
    return 0;
}

int fz_xparser::fz_resid_luma_ac(short *c, int blk, int field)
{
    if (fz_cbf(this, 1, blk)) {
        memset(c, 0, 30);
        fz_resid_block(this, c, 14, field ? 120 : 292, 237);
        return 1;
    }
    return 0;
}

int fz_xparser::fz_resid_luma_4x4(short *c, int blk, int field)
{
    if (fz_cbf(this, 2, blk)) {
        memset(c, 0, 32);
        fz_resid_block(this, c, 15, field ? 134 : 306, 247);
        return 1;
    }
    return 0;
}

int fz_xparser::fz_resid_chroma_dc(short *c, int comp, int field)
{
    if (fz_cbf_chroma_dc(this, comp)) {
        c[0] = 0;
        c[1] = 0;
        c[2] = 0;
        c[3] = 0;
        fz_resid_block(this, c, 3, field ? 149 : 321, 257);
        return 1;
    }
    return 0;
}

int fz_xparser::fz_resid_chroma_ac(short *c, int blk, int comp, int field)
{
    if (fz_cbf_chroma_ac(this, blk, comp)) {
        memset(c, 0, 30);
        fz_resid_block(this, c, 14, field ? 152 : 324, 266);
        return 1;
    }
    return 0;
}
