/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp {
    char pad0[0x380];
    char ind[4];
};

int GPhoneInd_ParseCIND(void *s, char **p, int *status) __asm__("FUN_0816798c");

void Hfp_UrcCind(struct Hfp *h, char **line, int *status) __asm__("FUN_08170814");

void Hfp_UrcCind(struct Hfp *h, char **line, int *status)
{
    GPhoneInd_ParseCIND(h->ind, line, status);
}
