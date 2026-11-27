/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneInd {
    char pad00[0x50];
    char tab[0x124 - 0x50];
};

int GPhoneIndTab_GetValue(void *t, unsigned int n, int a) __asm__("FUN_081a1c46");

int GPhoneInd_GetValue(struct GPhoneInd *ind, unsigned int n) __asm__("FUN_08167ae4");

int GPhoneInd_GetValue(struct GPhoneInd *ind, unsigned int n)
{
    return GPhoneIndTab_GetValue(ind->tab, n, 0);
}
