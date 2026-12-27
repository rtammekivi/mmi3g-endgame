/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fz_xparser {
    void fz_resid_block(short *c, int max, int sig, int lvl) __asm__("FUN_081d6fc0");
};

int fz_decision(fz_xparser *p, int ctx) __asm__("FUN_081d99c0");
int fz_sign(fz_xparser *p) __asm__("FUN_081d9f40");
int fz_bypass(fz_xparser *p) __asm__("FUN_081db320");

void fz_xparser::fz_resid_block(short *c, int max, int sig, int lvl)
{
    int i = 0;
    do {
        if (fz_decision(this, sig + i)) {
            if (fz_decision(this, sig + i + 61))
                break;
            c[i] = 1;
        }
    } while (++i < max);
    int eq1 = 1, gt1 = 5;
    for (;;) {
        int lev;
        if (!fz_decision(this, lvl + eq1)) {
            lev = 0;
            eq1 += eq1 > 0 && eq1 < 4;
        } else {
            int k = 12;
            do {
                int d = fz_decision(this, lvl + gt1);
                lev = 13 - k;
                if (!d)
                    goto have;
            } while (--k >= 0);
            k = 0;
            while (fz_bypass(this))
                k++;
            lev = 1;
            while (k--)
                lev = lev * 2 + fz_bypass(this);
            lev += 13;
        have:
            eq1 = 0;
            gt1 += gt1 <= 8;
        }
        int s = -fz_sign(this);
        c[i] = (lev ^ s) + s + 1;
        do {
            if (--i < 0)
                return;
        } while (!c[i]);
    }
}
