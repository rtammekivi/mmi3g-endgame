/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneInd {
    char pad00[0x50];
    char tab[0x124 - 0x50];
};

int GPhoneIndTab_IsKnown(void *t, unsigned int n) __asm__("FUN_081a1b54");

int GPhoneInd_IsKnown(struct GPhoneInd *ind, unsigned int n) __asm__("FUN_08167afc");

int GPhoneInd_IsKnown(struct GPhoneInd *ind, unsigned int n)
{
    return GPhoneIndTab_IsKnown(ind->tab, n);
}
