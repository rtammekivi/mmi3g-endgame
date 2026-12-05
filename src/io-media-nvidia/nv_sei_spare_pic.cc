/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 _Znaj=0x08044fdc */
struct hf_bits;
unsigned int hf_bs_un(hf_bits *b, unsigned char n) __asm__("FUN_081dafa0");
unsigned int hf_bs_ue(hf_bits *b) __asm__("FUN_081db060");

struct CImplSeiVui {
    int vptr;
    int f4;
    hf_bits *bs;
};

#define I(o) (*(int *)((char *)t + (o)))
#define L(o) (*(long *)((char *)t + (o)))
#define IA(o) ((int *)((char *)t + (o)))
#define IPA(o) ((int **)((char *)t + (o)))
#define LPA(o) ((long **)((char *)t + (o)))

extern "C" void hf_sei8(CImplSeiVui *t, int size) __asm__("FUN_08257660");

extern "C" void hf_sei8(CImplSeiVui *t, int size)
{
    int i, j;
    I(0xbb0) = hf_bs_ue(t->bs);
    if ((L(0xb94) = hf_bs_un(t->bs, 1)) != 0)
        I(0xbac) = hf_bs_un(t->bs, 1);
    I(0xa68) = hf_bs_ue(t->bs);
    if (IPA(0x4c)[0])
        delete IPA(0x4c)[0];
    if (LPA(0xc)[0])
        delete LPA(0xc)[0];
    IPA(0x4c)[0] = new int[L(0xde8) * (I(0xa68) + 1)];
    LPA(0xc)[0] = new long[L(0xde8) * (I(0xa68) + 1)];
    for (i = 0; i < I(0xa68) + 1; i++) {
        IPA(0x4c)[i] = IPA(0x4c)[0] + L(0xde8) * i;
        LPA(0xc)[i] = LPA(0xc)[0] + i * L(0xde8);
        IA(0x6ec)[i] = hf_bs_ue(t->bs);
        if (L(0xb94))
            IA(0xb54)[i] = hf_bs_un(t->bs, 1);
        if ((IA(0xb14)[i] = hf_bs_ue(t->bs)) == 1) {
            for (j = 0; j < L(0xde8); j++)
                LPA(0xc)[i][j] = hf_bs_un(t->bs, 1);
        } else if (IA(0xb14)[i] == 2) {
            L(0xa1c) = 0;
            for (j = 0; L(0xa1c) < I(0xde8); j++) {
                IPA(0x4c)[i][j] = hf_bs_ue(t->bs);
                L(0xa1c) = I(0xa1c) + IPA(0x4c)[i][j] + 1;
            }
        }
    }
}
