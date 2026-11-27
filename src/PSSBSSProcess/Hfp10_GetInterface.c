/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneDrvIf {
    unsigned int size;
    void *create;
    void *destroy;
    void *ops;
};

int FUN_081736d4() __asm__("FUN_081736d4");
int FUN_08173ae0() __asm__("FUN_08173ae0");
int FUN_08173cc8() __asm__("FUN_08173cc8");

void Hfp10_GetInterface(struct GPhoneDrvIf *ifc) __asm__("FUN_0817154c");

void Hfp10_GetInterface(struct GPhoneDrvIf *ifc)
{
    ifc->size = 0xb24;
    ifc->create = FUN_081736d4;
    ifc->destroy = FUN_08173ae0;
    ifc->ops = FUN_08173cc8;
}
