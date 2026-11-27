/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GsmSia {
    char pad0[0x408];
    char ind[4];
};

int GPhoneInd_ParseCIEV(void *s, char **p, int *status) __asm__("FUN_08167898");

void GsmSia_UrcCiev(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817ec04");

void GsmSia_UrcCiev(struct GsmSia *h, char **line, int *status)
{
    GPhoneInd_ParseCIEV(h->ind, line, status);
}
