/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp10 {
    char pad0[0x418];
    char ind[4];
};

int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void Hfp10_UrcCiev(struct Hfp10 *h, char **line, int *status) __asm__("FUN_08172708");

void Hfp10_UrcCiev(struct Hfp10 *h, char **line, int *status)
{
    GPhoneInd_AtStart(h->ind);
}
