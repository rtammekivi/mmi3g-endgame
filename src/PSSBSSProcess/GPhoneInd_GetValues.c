/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneInd {
    char pad00[0x50];
    char tab[0x124 - 0x50];
};

void GPhoneIndTab_GetValues(void *t, void *out) __asm__("FUN_081a1a90");

void GPhoneInd_GetValues(struct GPhoneInd *ind, void *out) __asm__("FUN_081677a8");

void GPhoneInd_GetValues(struct GPhoneInd *ind, void *out)
{
    GPhoneIndTab_GetValues(ind->tab, out);
}
