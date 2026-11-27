/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneInd {
    char pad00[0x50];
    char tab[0x124 - 0x50];
};

void GPhoneIndTab_SetValues(void *t, const void *in) __asm__("FUN_081a1b04");

void GPhoneInd_SetValues(struct GPhoneInd *ind, const void *in) __asm__("FUN_081677c0");

void GPhoneInd_SetValues(struct GPhoneInd *ind, const void *in)
{
    GPhoneIndTab_SetValues(ind->tab, in);
}
