/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotClip;

struct Mot {
    char pad0[0x4b4];
    char clcc[0x500 - 0x4b4];
    char clip[4];
};

void FUN_081a2578(void *c, char **p, int *status, int (*conv)(), struct MotClip **clip, int a, int b) __asm__("FUN_081a2578");
int FUN_08046bc4() __asm__("FUN_08046bc4");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void Mot_UrcClip(struct Mot *d, char **p, int *status) __asm__("FUN_08191d74");

void Mot_UrcClip(struct Mot *d, char **p, int *status)
{
    struct MotClip *clip = 0;

    FUN_081a2578(d->clip, p, status, FUN_08046bc4, &clip, 0, 0);
    if (clip != 0)
        FUN_081a240c(d->clcc);
    else
        *status = 2;
}
