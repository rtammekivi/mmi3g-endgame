/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct N3230 {
    char pad0[0x390];
    char ind[4];
};

int GPhoneInd_ParseCIEV(void *s, char **p, int *status) __asm__("FUN_08167898");

void N3230_UrcCiev(struct N3230 *h, char **line, int *status) __asm__("FUN_081751f0");

void N3230_UrcCiev(struct N3230 *h, char **line, int *status)
{
    GPhoneInd_ParseCIEV(h->ind, line, status);
}
