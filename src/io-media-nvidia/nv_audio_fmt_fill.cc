/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fp_afmt {
    int type;
    int one;
    int pad8;
    int chans;
    int rate;
    int bits;
    int pad24[8];
    int two;
    int one2;
};

int fp_codec(void *s) __asm__("FUN_0812c820");
int fp_bits(void *s) __asm__("FUN_0812c8a0");
int fp_rate(void *s) __asm__("FUN_0812c8e0");
int fp_chans(void *s) __asm__("FUN_0812c900");

int fp_afmt_fill(void *self, void *s, fp_afmt *f) __asm__("FUN_0818bfc0");
int fp_afmt_fill(void *self, void *s, fp_afmt *f)
{
    int type;
    switch (fp_codec(s)) {
    case 0:
        type = 28;
        break;
    case 1:
    case 7:
        type = 0;
        break;
    case 2:
    case 3:
        type = 29;
        break;
    case 4:
        type = 31;
        break;
    case 5:
    default:
        type = 0;
        break;
    case 6:
        type = 30;
        break;
    }
    f->type = type;
    f->one = 1;
    f->two = 2;
    f->one2 = 1;
    f->chans = fp_chans(s) + 1;
    switch (fp_codec(s)) {
    case 4:
        switch (fp_rate(s)) {
        case 0:
            f->rate = 48000;
            break;
        case 1:
            f->rate = 96000;
            break;
        default:
            return 0;
        }
        switch (fp_bits(s)) {
        case 0:
            f->bits = 16;
            break;
        case 1:
            f->bits = 20;
            break;
        case 2:
            f->bits = 24;
            break;
        default:
            return 0;
        }
        return 1;
    case 1:
    case 5:
    default:
        return 0;
    case 0:
    case 2:
    case 3:
    case 6:
    case 7:
        f->rate = 48000;
        f->bits = 16;
        return 1;
    }
}
