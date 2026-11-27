/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GsmSia {
    char pad0[0x408];
    char ind[4];
};

int GPhoneInd_ParseCIND(void *s, char **p, int *status) __asm__("FUN_0816798c");

void GsmSia_UrcCind(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817ec20");

void GsmSia_UrcCind(struct GsmSia *h, char **line, int *status)
{
    GPhoneInd_ParseCIND(h->ind, line, status);
}
