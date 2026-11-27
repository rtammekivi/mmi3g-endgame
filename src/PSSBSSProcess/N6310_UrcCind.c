/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct N6310 {
    char pad0[0x384];
    char ind[4];
};

int GPhoneInd_ParseCIND(void *s, char **p, int *status) __asm__("FUN_0816798c");

void N6310_UrcCind(struct N6310 *h, char **line, int *status) __asm__("FUN_08177824");

void N6310_UrcCind(struct N6310 *h, char **line, int *status)
{
    GPhoneInd_ParseCIND(h->ind, line, status);
}
