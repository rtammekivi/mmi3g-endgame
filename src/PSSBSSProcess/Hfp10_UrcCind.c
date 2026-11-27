/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp10 {
    char pad0[0x418];
    char ind[4];
};

int GPhoneInd_ParseCIND(void *s, char **p, int *status) __asm__("FUN_0816798c");

void Hfp10_UrcCind(struct Hfp10 *h, char **line, int *status) __asm__("FUN_08172724");

void Hfp10_UrcCind(struct Hfp10 *h, char **line, int *status)
{
    GPhoneInd_ParseCIND(h->ind, line, status);
}
