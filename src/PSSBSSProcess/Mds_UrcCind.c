/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0x658];
    char ind[4];
};

int GPhoneInd_ParseCIND(void *s, char **p, int *status) __asm__("FUN_0816798c");

void Mds_UrcCind(struct Mds *h, char **line, int *status) __asm__("FUN_0817aa74");

void Mds_UrcCind(struct Mds *h, char **line, int *status)
{
    GPhoneInd_ParseCIND(h->ind, line, status);
}
