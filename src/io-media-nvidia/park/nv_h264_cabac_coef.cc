/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-if-conversion */
struct fz_kparser;

int fz_decision(fz_kparser *p, int ctx) __asm__("FUN_081d99c0");
int fz_sign(fz_kparser *p) __asm__("FUN_081d9f40");
int fz_bypass(fz_kparser *p) __asm__("FUN_081db320");

void fz_resid_block(fz_kparser *p, short *c, int max, int sig, int lvl) __asm__("FUN_081d6fc0");

void fz_resid_block(fz_kparser *p, short *c, int max, int sig, int lvl)
{
    int i = 0;
    do {
        if (fz_decision(p, sig + i)) {
            if (fz_decision(p, sig + i + 61))
                break;
            c[i] = 1;
        }
    } while (++i < max);
    int eq1 = 1, gt1 = 5;
    for (;;) {
        int lev;
        { int z_; __asm__ volatile ("" : "=z" (z_)); }
        if (!fz_decision(p, lvl + eq1)) {
            if (eq1 > 0 && eq1 < 4)
                eq1++;
            lev = 0;
        } else {
            int k = 12;
            do {
                lev = 13 - k;
                __asm__ volatile ("" : : "r" (k));
                if (!fz_decision(p, lvl + gt1))
                    goto have;
            } while (--k >= 0);
            {
                int n = 0;
                while (fz_bypass(p))
                    n++;
                lev = 1;
                while (n--)
                    lev = lev * 2 + fz_bypass(p);
                lev += 13;
            }
        have:
            if (gt1 <= 8)
                gt1++;
            eq1 = 0;
            __asm__ ("" : "+m" (eq1));
        }
        int s = -fz_sign(p);
        __asm__ ("" : "+m" (s));
        c[i] = (lev ^ s) + s + 1;
        do {
            if (--i < 0)
                return;
        } while (!c[i]);
    }
}
