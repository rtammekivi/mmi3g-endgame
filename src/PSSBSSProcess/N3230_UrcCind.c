/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct N3230 {
    char pad0[0x390];
    char ind[4];
};

int GPhoneInd_ParseCIND(void *s, char **p, int *status) __asm__("FUN_0816798c");

void N3230_UrcCind(struct N3230 *h, char **line, int *status) __asm__("FUN_0817520c");

void N3230_UrcCind(struct N3230 *h, char **line, int *status)
{
    GPhoneInd_ParseCIND(h->ind, line, status);
}
