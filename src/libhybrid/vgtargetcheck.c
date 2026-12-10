extern int vgiTargetStep(void *o, int slot, int a, int b, int c, int d) __asm__("FUN_0003fe5c");

typedef struct VGITargetCheck {
    char pad00[0x134];
    int index;
    int unk138;
    int mode;
} VGITargetCheck;

int vgiTargetCheckStep(VGITargetCheck *o, int a, int b, int c, int d)
{
    if (o == 0 || o->mode != 1)
        return 3;
    return vgiTargetStep(o, ((int *)o)[o->index + 3], a, b, c, d);
}
