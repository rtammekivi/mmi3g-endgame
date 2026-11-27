/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct N3230 {
    char pad0[0x4b4];
    char clcc[0x500 - 0x4b4];
    char clip[4];
};

void FUN_081a2578(void *c, char **p, int *status, int (*conv)(), void **clip, int a, int b) __asm__("FUN_081a2578");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void N3230_UrcClip(struct N3230 *h, char **line, int *status) __asm__("FUN_08175504");

void N3230_UrcClip(struct N3230 *h, char **line, int *status)
{
    void *clip = 0;

    FUN_081a2578(h->clip, line, status, 0, &clip, 0, 0);
    if (clip != 0)
        FUN_081a240c(h->clcc);
    else
        *status = 2;
}
