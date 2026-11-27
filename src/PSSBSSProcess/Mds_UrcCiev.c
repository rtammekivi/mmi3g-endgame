/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0x658];
    char ind[4];
};

int GPhoneInd_ParseCIEV(void *s, char **p, int *status) __asm__("FUN_08167898");

void Mds_UrcCiev(struct Mds *h, char **line, int *status) __asm__("FUN_0817aa58");

void Mds_UrcCiev(struct Mds *h, char **line, int *status)
{
    GPhoneInd_ParseCIEV(h->ind, line, status);
}
