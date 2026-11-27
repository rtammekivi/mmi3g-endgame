/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp {
    char pad0[0x380];
    char ind[4];
};

int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void Hfp_UrcCiev(struct Hfp *h, char **line, int *status) __asm__("FUN_081707f8");

void Hfp_UrcCiev(struct Hfp *h, char **line, int *status)
{
    GPhoneInd_AtStart(h->ind);
}
