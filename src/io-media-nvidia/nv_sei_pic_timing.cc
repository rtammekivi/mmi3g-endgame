/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hf_bits;
unsigned int hf_bs_un(hf_bits *b, unsigned char n) __asm__("FUN_081dafa0");

extern const int hf_num_clock_ts[] __asm__("d_082bfa70");

struct CImplSeiVui {
    int vptr;
    int f4;
    hf_bits *bs;
};

#define I(o) (*(int *)((char *)t + (o)))
#define B(o) (*(unsigned char *)((char *)t + (o)))

extern "C" void hf_sei1(CImplSeiVui *t, int size) __asm__("FUN_08257140");

extern "C" void hf_sei1(CImplSeiVui *t, int size)
{
    I(0x6d4) = (I(0xda8) == 1 || I(0xdd8) == 1) ? 1 : 0;
    if (I(0x6d4)) {
        I(0x6d0) = hf_bs_un(t->bs, B(0xd84) + 1);
        I(0x734) = hf_bs_un(t->bs, B(0xd84) + 1);
    }
    if (!I(0xacc))
        return;
    I(0xac8) = hf_bs_un(t->bs, 4);
    I(0xa70) = hf_num_clock_ts[I(0xac8)];
    for (int i = 0; i < I(0xa70); i++) {
        if ((I(0xa8 + i * 4) = hf_bs_un(t->bs, 1)) != 0) {
        I(0x6d8) = hf_bs_un(t->bs, 2);
        I(0xa38) = hf_bs_un(t->bs, 1);
        I(0x6cc) = hf_bs_un(t->bs, 5);
        I(0x774) = hf_bs_un(t->bs, 1);
        I(0x72c) = hf_bs_un(t->bs, 1);
        I(0xb8) = hf_bs_un(t->bs, 1);
        I(0xa2c) = hf_bs_un(t->bs, 8);
        if (I(0x774)) {
            I(0xb00) = hf_bs_un(t->bs, 6);
            I(0xa24) = hf_bs_un(t->bs, 6);
            I(0x77c) = hf_bs_un(t->bs, 5);
        } else if ((I(0xafc) = hf_bs_un(t->bs, 1)) != 0) {
            I(0xb00) = hf_bs_un(t->bs, 6);
            if ((I(0xa20) = hf_bs_un(t->bs, 1)) != 0) {
                I(0xa24) = hf_bs_un(t->bs, 6);
                if ((I(0x778) = hf_bs_un(t->bs, 1)) != 0)
                    I(0x77c) = hf_bs_un(t->bs, 5);
            }
        }
        int len;
        if (I(0xdd8))
            len = I(0xbb8);
        else {
            len = 24;
            if (I(0xda8))
                len = I(0xdc8);
        }
        if (I(0xbb8) > 0)
            I(0xbb4) = hf_bs_un(t->bs, len);
        }
    }
}
