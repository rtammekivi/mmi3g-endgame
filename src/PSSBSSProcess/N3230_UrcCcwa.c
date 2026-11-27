/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct N3230 {
    char pad0[0x4b4];
    char clcc[0x65c - 0x4b4];
    char ccwa[4];
};

void FUN_081a28c0(void *c, char **p, int *status, int (*conv)(), void **ccwa, int a, int b) __asm__("FUN_081a28c0");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void N3230_UrcCcwa(struct N3230 *h, char **line, int *status) __asm__("FUN_08175178");

void N3230_UrcCcwa(struct N3230 *h, char **line, int *status)
{
    void *ccwa = 0;

    FUN_081a28c0(h->ccwa, line, status, 0, &ccwa, 0, 0);
    if (ccwa != 0)
        FUN_081a240c(h->clcc);
    else
        *status = 2;
}
