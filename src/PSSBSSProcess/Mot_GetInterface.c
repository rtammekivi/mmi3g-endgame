/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneDrvIf {
    unsigned int size;
    void *create;
    void *destroy;
    void *ops;
};

int FUN_081925c4() __asm__("FUN_081925c4");
int FUN_08192a08() __asm__("FUN_08192a08");
int FUN_08192be0() __asm__("FUN_08192be0");

void Mot_GetInterface(struct GPhoneDrvIf *ifc) __asm__("FUN_08190720");

void Mot_GetInterface(struct GPhoneDrvIf *ifc)
{
    ifc->size = 0xa0c;
    ifc->create = FUN_081925c4;
    ifc->destroy = FUN_08192a08;
    ifc->ops = FUN_08192be0;
}
