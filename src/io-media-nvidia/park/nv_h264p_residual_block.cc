/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fr_bits {
    unsigned char *buf;
    unsigned int len;
    unsigned int pos;
};

struct fr_vlc {
    unsigned char val;
    unsigned char len;
};

struct fr_ctx {
    char pad0[108];
    fr_vlc run[7][8];
    char pad[0xdc - 108 - sizeof(fr_vlc[7][8])];
    fr_vlc tz[15][512];
    fr_vlc tzc[3][8];
};

struct fr_parser {
    char pad0[68];
    fr_ctx ctx;
    char pad1[0x7e0c - 68 - sizeof(fr_ctx)];
    fr_bits bits;
};

int fr_token(fr_parser *p, int type, int blk, int comp) __asm__("FUN_081d6100");
unsigned int fr_and3(void *b, unsigned int x) __asm__("FUN_081db200");
unsigned int fr_shr2(void *b, unsigned int x) __asm__("FUN_081db220");
unsigned int fr_u1(fr_bits *b) __asm__("FUN_081dada0");
unsigned int fr_u1a(fr_bits *b) __asm__("FUN_081dad20");
unsigned int fr_un(fr_bits *b, unsigned char n) __asm__("FUN_081dafa0");
void fr_skip(fr_bits *b, int n) __asm__("FUN_081dab00");
unsigned int fr_peek3(fr_bits *b) __asm__("FUN_081dab20");
unsigned int fr_peek9(fr_bits *b) __asm__("FUN_081dac20");

int fr_residual_block(fr_parser *p, short *coef, int max, int type, int blk, int comp) __asm__("FUN_081d2ee0");

int fr_residual_block(fr_parser *p, short *coef, int max, int type, int blk, int comp)
{
    __asm__ ("" : "+r" (p));
    int level[16];
    int run[16];
    int i, zeros;
    for (i = 0; i < max; i++)
        coef[i] = 0;
    int token = fr_token(p, type, blk, comp);
    int total = fr_shr2(&p->bits, token);
    int last = total - 1;
    int t1s = fr_and3(&p->bits, token);
    if (total > 0) {
        int sl = total > 10 && t1s < 3;
        for (i = 0; i < total; i++) {
            if (i < t1s) {
                level[i] = 1 - 2 * fr_u1(&p->bits);
            } else {
                int prefix = -1;
                do
                    prefix++;
                while (!fr_u1(&p->bits));
                int code = (prefix < 15 ? prefix : 15) << sl;
                int size;
                if (prefix == 14 && sl == 0)
                    size = 4;
                else if (prefix > 14)
                    size = prefix - 3;
                else
                    size = sl;
                if (sl > 0 || prefix > 13)
                    code += fr_un(&p->bits, size);
                if (prefix > 14 && sl == 0)
                    code += 15;
                if (prefix > 15)
                    code += (1 << (prefix - 3)) - 4096;
                if (i == t1s && t1s < 3)
                    code += 2;
                if (__builtin_expect(code & 1, 0))
                    level[i] = (-code - 1) >> 1;
                else
                    level[i] = (code + 2) >> 1;
                if (__builtin_expect(sl == 0, 0))
                    sl = 1;
                int a = level[i] < 0 ? -level[i] : level[i];
                if (a > 3 << (sl - 1) && sl < 6)
                    sl++;
            }
        }
        zeros = 0;
        if (total < max) {
            fr_vlc *v;
            if (type == 3)
                v = &p->ctx.tzc[last][fr_peek3(&p->bits)];
            else
                v = &p->ctx.tz[last][fr_peek9(&p->bits)];
            zeros = v->val;
            fr_skip(&p->bits, v->len);
        }
        for (i = 0; i < last; i++) {
            if (zeros > 0) {
                int k = zeros - 1 > 6 ? 6 : zeros - 1;
                fr_vlc *v = &p->ctx.run[k][fr_peek3(&p->bits)];
                run[i] = v->val;
                if (__builtin_expect(v->len, 0))
                    fr_skip(&p->bits, v->len);
                else {
                    fr_skip(&p->bits, 3);
                    run[i] = 7;
                    while (!fr_u1a(&p->bits))
                        run[i]++;
                }
            } else
                run[i] = 0;
            zeros -= run[i];
        }
        { __typeof__(run[last]) *pbv0_ = &(run[last]); *pbv0_ = zeros; }
        int n = -1;
        for (i = last; i >= 0; i--) {
            n += run[i] + 1;
            coef[n] = level[i];
        }
    }
    return total > 0;
}
