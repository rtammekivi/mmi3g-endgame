/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove */
/* asmtree-syms: memset=0x08045954 */
typedef unsigned int size_t;
extern "C" void *memset(void *s, int c, size_t n);

extern const unsigned short fz_sig8_frame[63] __asm__("d_0837907c");
extern const unsigned short fz_last8_frame[63] __asm__("d_08379178");
extern const unsigned short fz_sig8_field[63] __asm__("d_083790fa");
extern const unsigned short fz_last8_field[63] __asm__("d_083791f6");

struct fz_xparser {
    int fz_resid_luma_8x8(short *c, int blk, int frame) __asm__("FUN_081d6dc0");
};

int fz_decision(fz_xparser *p, int ctx) __asm__("FUN_081d99c0");
int fz_sign(fz_xparser *p) __asm__("FUN_081d9f40");
int fz_bypass(fz_xparser *p) __asm__("FUN_081db320");

int fz_xparser::fz_resid_luma_8x8(short *c, int blk, int frame)
{
    int i = 0;
    memset(c, 0, 128);
    if (frame) {
        do {
            if (fz_decision(this, fz_sig8_frame[i])) {
                if (fz_decision(this, fz_last8_frame[i]))
                    break;
                c[i] = 1;
            }
        } while (++i <= 62);
    } else {
        do {
            if (fz_decision(this, fz_sig8_field[i])) {
                if (fz_decision(this, fz_last8_field[i]))
                    break;
                c[i] = 1;
            }
        } while (++i <= 62);
    }
    int eq1 = 1, gt1 = 5;
    for (;;) {
        int lev;
        if ((!fz_decision(this, 426 + eq1))) {
            lev = 0;
            eq1 += eq1 > 0 && eq1 < 4;
        } else {
            int k = 12;
            do {
                int d = fz_decision(this, 426 + gt1);
                lev = 13 - k;
                if (!d)
                    goto have;
            } while (--k >= 0);
            __asm__ volatile ("" : : "r" (k));
            {
                int n = 0;
                while (fz_bypass(this))
                    n++;
                lev = 1;
                while (n--)
                    lev = lev * 2 | fz_bypass(this);
                lev += 13;
            }
        have:
            eq1 = 0;
            gt1 += gt1 <= 8;
        }
        register int s __asm__("r9") = -fz_sign(this);
        c[i] = (lev ^ s) + s + 1;
        do {
            if (--i < 0)
                return 1;
        } while (!c[i]);
    }
}
